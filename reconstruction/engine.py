"""Reconstructed in 2026. Image pipeline and bindings for the 2005 C++ sources."""
from pathlib import Path
import contextlib
import ctypes as ct
import os
import subprocess
import tempfile

import cv2 as cv
import numpy as np

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
LABELS = ('airplane', 'car', 'orange')
SHAPE = (4800, 1200, 300, 75, 3)
SEED = 2005
cv.setNumThreads(1)


@contextlib.contextmanager
def build():
    with tempfile.TemporaryDirectory(prefix='cerebro-') as tmp:
        subprocess.run(['sh', 'build.sh', tmp], cwd=HERE, check=True)
        yield bindings(Path(tmp) / 'bridge.so')


def bindings(path):
    dll = ct.CDLL(str(path))
    ptr, integer = ct.c_void_p, ct.c_int
    for name, result, *args in [
        ('create_net', ptr, ct.c_uint), ('free_net', None, ptr),
        ('equalize_rgb', None, ptr, integer, integer, ptr),
        ('train_one', None, ptr, ptr, integer), ('predict_one', None, ptr, ptr, ptr),
        ('parameters', ct.c_size_t, ptr, ptr, integer)
    ]:
        fn = getattr(dll, name)
        fn.restype = result
        fn.argtypes = args
    return dll


@contextlib.contextmanager
def quiet_histogram():
    # The original equalizer logs one line per image. Keep the CLI readable.
    flush = ct.CDLL(None).fflush
    flush.argtypes = [ct.c_void_p]
    flush(None)
    saved = os.dup(1)
    try:
        with open(os.devnull, 'wb') as sink:
            os.dup2(sink.fileno(), 1)
            yield
    finally:
        flush(None)
        os.dup2(saved, 1)
        os.close(saved)


def preprocess(dll, path, *, trace=None):
    bgr = cv.imread(str(path), cv.IMREAD_COLOR)
    if bgr is None:
        raise ValueError(f'Cannot decode {path}')
    return features(dll, bgr, trace=trace)


def features(dll, bgr, *, trace=None):
    """Optionally expose the exact intermediate arrays used for this prediction."""
    rgb = cv.resize(cv.cvtColor(bgr, cv.COLOR_BGR2RGB), (320, 240), interpolation=cv.INTER_AREA)
    gray = np.empty((240, 320), np.uint8)
    with quiet_histogram():
        dll.equalize_rgb(rgb.ctypes.data, 320, 240, gray.ctypes.data)
    # Automatic intermeans threshold, with empty-class and iteration guards.
    # Both class means use their own count, unlike the surviving draft.
    threshold = (int(gray.min()) + int(gray.max()) + 1) // 2
    for _ in range(64):
        left = gray < threshold
        if not left.any() or left.all():
            break
        new = int((gray[left].mean() + gray[~left].mean()) / 2)
        if threshold == new:
            break
        threshold = new
    mask = (gray >= threshold).astype(np.uint8) * 255
    edges = cv.Canny(mask, 50, 150)
    _, binary = cv.threshold(edges, 0, 255, cv.THRESH_BINARY | cv.THRESH_OTSU)
    reduced = cv.resize(binary, (80, 60), interpolation=cv.INTER_AREA)
    pixels = reduced.reshape(-1).astype(np.float32) / 255
    # Keep sparse edges on the same input scale as textured scenes.
    # This reconstruction choice uses no statistics from other samples.
    norm = np.linalg.norm(pixels)
    if norm == 0:
        raise ValueError('The image has no detectable edges')
    vector = pixels * 12 / norm
    if trace is not None:
        trace.update(rgb=rgb, gray=gray, mask=mask, edges=edges,
                     binary=binary, reduced=reduced, threshold=threshold)
    return vector


class Network:
    def __init__(self, dll):
        self.dll = dll
        self.ptr = dll.create_net(SEED)
        self.count = dll.parameters(self.ptr, None, 0)

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.dll.free_net(self.ptr)
        self.ptr = None

    def weights(self):
        values = np.empty(self.count, np.float32)
        self.dll.parameters(self.ptr, values.ctypes.data, 0)
        return values

    def load(self, values):
        if values.shape != (self.count,) or values.dtype != np.float32 or not np.isfinite(values).all():
            raise ValueError('Invalid weights for the reconstructed network')
        values = np.ascontiguousarray(values)
        self.dll.parameters(self.ptr, values.ctypes.data, 1)

    @staticmethod
    def check(x):
        if x.shape != (4800,) or x.dtype != np.float32 or not x.flags.c_contiguous:
            raise ValueError('Expected 4800 contiguous float32 values')

    def train(self, x, label):
        self.check(x)
        if not 0 <= label < len(LABELS):
            raise ValueError('Unknown label')
        self.dll.train_one(self.ptr, x.ctypes.data, label)

    def predict(self, x):
        self.check(x)
        scores = np.empty(3, np.float32)
        self.dll.predict_one(self.ptr, x.ctypes.data, scores.ctypes.data)
        if not np.isfinite(scores).all():
            raise FloatingPointError('Non-finite network response')
        return scores


def recovered():
    # Inferred classes. Ignore near-duplicates and all preprocessed derivatives.
    oranges = sorted((ROOT / 'original' / 'materials' / 'oranges').glob('*.jpg'))
    if len(oranges) != 100:
        raise ValueError('Expected 100 public orange photos')
    train = [(ROOT / 'original' / 'imagem' / 'aviao.bmp', 0), (ROOT / 'original' / 'imagem' / 'carro.bmp', 1)]
    test = [(ROOT / 'original' / 'imagem' / 'aviao2.bmp', 0)]
    return (train + [(p, 2) for p in oranges[:80]], test + [(p, 2) for p in oranges[80:]])
