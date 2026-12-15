"""Render a README figure from the reconstructed classifier's actual intermediate arrays."""
import base64
import json
from html import escape

import cv2 as cv
import numpy as np
import resvg_py

from engine import HERE, LABELS, ROOT, Network, build, preprocess, recovered

RESULTS = HERE / 'results'
FIGURE = HERE / 'pipeline.png'
EXAMPLES = ('aviao.bmp', 'carro.bmp', 'HPIM1011.jpg', 'aviao2.bmp')


def examples():
    # Resolve class and split from the same manifest the trainer uses.
    info = json.loads((RESULTS / 'training.json').read_text())
    if info['labels'] != list(LABELS):
        raise ValueError('Run the default photo training command first')
    test_scores = {r['file']: r['scores'] for r in info['testing']}
    rows = {}
    with build() as dll, Network(dll) as net:
        net.load(np.load(RESULTS / 'weights.npy', allow_pickle=False))
        for split, files in zip(('Training', 'Held out'), recovered()):
            for path, label in files:
                if path.name not in EXAMPLES:
                    continue
                trace = {}
                vector = preprocess(dll, path, trace=trace)
                scores = net.predict(vector)
                name = str(path.relative_to(ROOT))
                if split == 'Held out':
                    np.testing.assert_allclose(scores, test_scores[name], atol=1e-5)
                elif name not in info['training_paths']:
                    raise ValueError(f'Unexpected training input {name}')
                # The second threshold preserves the already-binary Canny result.
                np.testing.assert_array_equal(trace['edges'], trace['binary'])
                rows[path.name] = (split, label, trace, scores)
                print(path.name, split, 'threshold', trace['threshold'],
                      'scores', scores.round(4), '->', LABELS[scores.argmax()])
    return [rows[n] for n in EXAMPLES]


def render(rows):
    # The 2x figure preserves every pixel of the 320 x 240 intermediate maps.
    width, height = 1304, 824
    ink, muted, line = '#112942', '#4d6176', '#d2dce4'
    teal, red = '#006d5c', '#b63628'
    parts = [f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" '
             f'width="{width}" height="{height}" viewBox="0 0 {width} {height}">']

    def rect(x, y, w, h, color, radius=0):
        parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{radius}" fill="{color}"/>')

    def text(x, y, content, size, color=ink, bold=False, align='start'):
        parts.append(f'<text x="{x}" y="{y}" text-anchor="{align}" fill="{color}" '
                     f'font-family="Helvetica Neue,Arial,DejaVu Sans,sans-serif" font-size="{size}" '
                     f'font-weight="{700 if bold else 400}">{escape(str(content))}</text>')

    def frame(x, y, array):
        if array.ndim == 3:
            array = cv.cvtColor(array, cv.COLOR_RGB2BGR)
        ok, png = cv.imencode('.png', array)
        if not ok:
            raise RuntimeError('Could not encode intermediate array')
        uri = base64.b64encode(png).decode('ascii')
        parts.append(f'<image x="{x}" y="{y}" width="160" height="120" image-rendering="optimizeSpeed" '
                     f'xlink:href="data:image/png;base64,{uri}"/>')

    rect(0, 0, width, height, '#f7f9fb')
    rect(0, 0, width, 78, ink)
    text(28, 50, 'From photo to prediction', 33, '#ffffff', True)
    text(width-28, 47, 'CÉREBRO    /    2026 RECONSTRUCTION', 17, '#9de3d5', True, 'end')
    cols = ('Input photo', 'Equalized', 'Binary mask', 'Canny edges', '80 × 60 map')
    keys = ('rgb', 'gray', 'mask', 'edges', 'reduced')
    text(26, 116, 'Object', 18, ink, True)
    for i, heading in enumerate(cols):
        x = 138 + 178*i
        text(x+80, 116, heading, 18, ink, True, 'middle')
        parts.append(f'<path d="M{x+165},105 l5,5 -5,5" stroke="#7990a3" fill="none" stroke-width="2"/>')
    text(1036, 116, 'Network output', 18, ink, True)
    for k, (split, label, stages, scores) in enumerate(rows):
        y = 145 + 152*k
        top = int(scores.argmax())
        accent = teal if label == top else red
        rect(24, y-15, width-48, 1, line)
        text(26, y+54, LABELS[label].capitalize(), 20, ink, True)
        text(26, y+79, split, 16, muted)
        for i, key in enumerate(keys):
            frame(138 + 178*i, y, stages[key])
        text(1036, y+20, LABELS[top].capitalize(), 22, accent, True)
        text(1277, y+19, 'Correct' if top == label else 'Incorrect', 16, accent, True, 'end')
        for j, score in enumerate(scores):
            active = j == top
            color = accent if active else muted
            base = y + 51 + 29*j
            text(1036, base, LABELS[j].capitalize(), 16, color, active)
            rect(1115, base-10, 102, 8, '#dbe3eb', 3)
            rect(1115, base-10, float(score)*102, 8, color, 2)
            text(1277, base, f'{score:.3f}', 16, color, active, 'end')
    rect(0, 748, width, 76, '#e6edf3')
    text(28, 793, '4,800 inputs  →  1,200  →  300  →  75  →  3 outputs', 20, ink, True)
    text(1276, 792, 'The highest sigmoid score determines the label.', 18, muted, False, 'end')
    parts.append('</svg>')
    return resvg_py.svg_to_bytes(svg_string=''.join(parts), zoom=2)


if __name__ == '__main__':
    FIGURE.write_bytes(render(examples()))
