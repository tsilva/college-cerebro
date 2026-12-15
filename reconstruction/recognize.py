#!/usr/bin/env python3
"""2026 reconstruction of the FEUP object-recognition pipeline."""
import argparse
import hashlib
import json
from pathlib import Path
import sys
import tempfile

sys.dont_write_bytecode = True
import numpy as np
from engine import HERE, ROOT, SEED, LABELS, SHAPE, Network, build, preprocess, recovered

OUT = HERE / 'results'
MODEL = 'weights.npy'
EPOCHS = 10


def dataset(dll, records):
    x = np.stack([preprocess(dll, path) for path, _ in records])
    y = np.array([label for _, label in records], dtype=np.int64)
    return x, y


def unique(x, holdout):
    hashes = lambda rows: {hashlib.sha256(row.tobytes()).digest() for row in rows}
    if hashes(x) & hashes(holdout):
        raise ValueError('Identical input found in both splits')


def scores(net, x):
    return np.stack([net.predict(row) for row in x])


def metrics(pred, labels):
    matrix = np.zeros((3, 3), dtype=int)
    np.add.at(matrix, (labels, pred.argmax(1)), 1)
    return dict(correct=int(matrix.trace()), count=len(labels),
                mse=float(np.mean((np.eye(3)[labels] - pred) ** 2)),
                confusion=matrix.tolist())


def fit(net, x, y, epochs=EPOCHS):
    """Fixed schedule. A balanced pass visits each example of the largest class once."""
    rng = np.random.default_rng(SEED)
    by_label = [np.flatnonzero(y == k) for k in range(3)]
    if not all(map(len, by_label)):
        raise ValueError('Each class needs at least one training example')
    count = max(map(len, by_label))
    history = []
    for epoch in range(epochs + 1):
        if epoch:
            indices = np.concatenate([np.resize(group, count) for group in by_label])
            for i in rng.permutation(indices):
                net.train(x[i], int(y[i]))
        entry = metrics(scores(net, x), y)
        history.append(dict(epoch=epoch, **entry))
        print(f"Epoch {epoch:2d}   train MSE {entry['mse']:.6f}   correct {entry['correct']}/{len(y)}", flush=True)
    return history


def save_treino(path, x, y):
    """Cérebro text format. Labels are one-hot in LABELS order."""
    with path.open('w', encoding='ascii') as f:
        f.write('4800 3\n')
        np.savetxt(f, np.column_stack((x, np.eye(3)[y])), fmt='%.9g')


def write_json(path, data):
    path.write_text(json.dumps(data, indent=2, allow_nan=False) + '\n', encoding='utf-8')


def inputs(folder):
    if folder is None:
        return ROOT, OUT, LABELS, recovered()
    root = folder.expanduser().resolve()
    labels = sorted(p.name for p in (root / 'train').iterdir()
                    if p.is_dir() and not p.name.startswith('.'))
    if len(labels) != 3:
        raise ValueError('Provide three class directories under train/')
    splits = []
    for split in ('train', 'test'):
        records = []
        for i, label in enumerate(labels):
            paths = sorted(p for p in (root / split / label).iterdir()
                           if p.is_file() and p.suffix.lower() in {'.jpg', '.jpeg', '.bmp', '.png'})
            if not paths:
                raise ValueError(f'No images in {split}/{label}')
            records.extend((p, i) for p in paths)
        splits.append(records)
    return root, root / 'reconstruction-results', labels, splits


def train(dll, folder):
    root, out, labels, (train_files, test_files) = inputs(folder)
    x, y = dataset(dll, train_files)
    test_x, test_y = dataset(dll, test_files)
    unique(x, test_x)
    with Network(dll) as net:
        history = fit(net, x, y)
        if history[-1]['mse'] >= history[0]['mse']:
            raise RuntimeError('No verified improvement on the training set')
        expected = scores(net, test_x)
        params = net.weights()
    # Do a genuine disk round-trip and compare predictions before publication.
    with tempfile.TemporaryDirectory(dir=root if folder else HERE) as tmp:
        tmp = Path(tmp)
        np.save(tmp / MODEL, params, allow_pickle=False)
        with Network(dll) as fresh:
            fresh.load(np.load(tmp / MODEL, allow_pickle=False))
            actual = scores(fresh, test_x)
            np.testing.assert_array_equal(expected, actual)
        test = metrics(actual, test_y)
        majority = int(np.bincount(y).argmax())
        baseline = int((test_y == majority).sum())
        print(f"Held out {test['correct']}/{len(test_y)}. Always-{labels[majority]} baseline {baseline}/{len(test_y)}.")
        print('Rows = true, columns = predicted', labels, '\n', np.array(test['confusion']))
        save_treino(tmp / 'train.treino', x, y)
        save_treino(tmp / 'test.treino', test_x, test_y)
        write_json(tmp / 'training.json', {
            'origin': '2026 reconstruction using archived FEUP inputs' if not folder else '2026 reconstruction on custom images',
            'shape': SHAPE, 'labels': labels, 'seed': SEED, 'epoch_history': history,
            'holdout': test, 'majority_baseline_correct': baseline,
            'reload_exact': True, 'training_paths': [str(p.relative_to(root)) for p, _ in train_files],
            'testing': [dict(file=str(p.relative_to(root)), actual=labels[label],
                             predicted=labels[row.argmax()], scores=row.tolist())
                        for (p, label), row in zip(test_files, actual)]
        })
        out.mkdir(exist_ok=True)
        for f in tmp.iterdir():
            f.replace(out / f.name)


def verify(dll, net, folder):
    _, out, labels, splits = inputs(folder)
    summary = json.loads((out / 'training.json').read_text())
    if list(labels) != summary['labels']:
        raise ValueError('Class folders changed since training')
    for name, records in zip(('train', 'test'), splits):
        x, y = dataset(dll, records)
        data = np.loadtxt(out / (name + '.treino'), dtype=np.float32, skiprows=1, ndmin=2)
        np.testing.assert_array_equal(data[:, :4800], x)
        np.testing.assert_array_equal(data[:, 4800:], np.eye(3)[y])
        pred = scores(net, x)
        expected = summary['epoch_history'][-1] if name == 'train' else summary['holdout']
        check = metrics(pred, y)
        if check['confusion'] != expected['confusion']:
            raise ValueError('Predictions changed since training')
        np.testing.assert_allclose(check['mse'], expected['mse'], rtol=1e-4)
        if name == 'test':
            np.testing.assert_allclose(pred, [row['scores'] for row in summary['testing']], atol=1e-5)
        print(f"Verified {name} set and saved model: {check['correct']}/{len(y)} correct")


def control(dll):
    from control import shapes
    seen = set()
    x, y = shapes(dll, 1905, 80, seen)
    test_x, test_y = shapes(dll, 42117, 40, seen)
    unique(x, test_x)
    with Network(dll) as net:
        before = metrics(scores(net, test_x), test_y)
        history = fit(net, x, y)
        after = metrics(scores(net, test_x), test_y)
    print(f"Synthetic holdout {before['correct']}/120 before, {after['correct']}/120 after")
    print(np.array(after['confusion']))
    OUT.mkdir(exist_ok=True)
    write_json(OUT / 'control.json', {
        'origin': 'Balanced synthetic diagnostic only, generated in 2026',
        'labels': ['circle', 'square', 'triangle'], 'before': before, 'after': after,
        'epoch_history': history, 'train_seed': 1905, 'test_seed': 42117
    })
    if after['correct'] <= max(before['correct'], 40):
        raise RuntimeError('No improvement over the untrained model and constant baseline')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data', type=Path, help='optional dataset with train/ and test/ class folders')
    cmd = parser.add_subparsers(dest='command', required=True)
    cmd.add_parser('train', help='rebuild the 2026 model from recovered images')
    cmd.add_parser('verify', help='recompute the features and check saved predictions')
    cmd.add_parser('control', help='independent, balanced synthetic learning check')
    pred = cmd.add_parser('predict', help='print the highest scoring class and three sigmoid scores')
    pred.add_argument('images', type=Path, nargs='+')
    args = parser.parse_args()
    with build() as dll:
        if args.command == 'train':
            train(dll, args.data)
        elif args.command == 'control':
            if args.data:
                parser.error('control always generates its own test inputs')
            control(dll)
        else:
            out = OUT if args.data is None else args.data.expanduser().resolve() / 'reconstruction-results'
            if not (out / MODEL).is_file() or not (out / 'training.json').is_file():
                parser.error('No saved model. Run train with the same dataset first.')
            labels = json.loads((out / 'training.json').read_text())['labels']
            with Network(dll) as net:
                net.load(np.load(out / MODEL, allow_pickle=False))
                if args.command == 'verify':
                    verify(dll, net, args.data)
                else:
                    for p in args.images:
                        row = net.predict(preprocess(dll, p))
                        print(f'{p.name} -> {labels[row.argmax()]}  ' +
                              '  '.join(f'{name}={v:.4f}' for name, v in zip(labels, row)))


if __name__ == '__main__':
    main()
