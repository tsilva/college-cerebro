"""2026 synthetic positive control. Never mixed with recovered images or weights."""
import cv2 as cv
import numpy as np
from engine import features


def shapes(dll, seed, per_class, seen):
    """Balanced, independently sampled silhouettes at varied sizes and locations."""
    rng = np.random.default_rng(seed)
    rows, labels = [], []
    for label in range(3):
        while len(rows) < per_class * (label + 1):
            # All three shapes share the same position, radius and intensity laws.
            x = int(rng.integers(140, 181))
            y = int(rng.integers(100, 141))
            r = int(rng.integers(55, 85))
            img = np.full((240, 320, 3), rng.integers(0, 60), dtype=np.uint8)
            color = (int(rng.integers(150, 256)),) * 3
            if label == 0:
                cv.circle(img, (x, y), r, color, -1)
            elif label == 1:
                cv.rectangle(img, (x-r, y-r), (x+r, y+r), color, -1)
            else:
                points = np.array([[x, y-r], [x+r, y+r], [x-r, y+r]], np.int32)
                cv.fillConvexPoly(img, points, color)
            row = features(dll, img)
            key = row.tobytes()
            if key in seen:
                continue
            seen.add(key)
            rows.append(row)
            labels.append(label)
    return np.stack(rows), np.array(labels)
