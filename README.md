<p align="center">
  <img src="logo.png" width="280" alt="Cérebro logo" />
  <br />
  <!-- repo-tagline:start -->
  <strong>🎓 Cérebro, a college neural network in C++ from 2005 🧠</strong>
  <!-- repo-tagline:end -->
</p>

<p align="center">
  <a href="https://github.com/tsilva/college-cerebro/blob/main/pyproject.toml"><img src="https://img.shields.io/badge/Python-3.11%E2%80%933.12-blue" alt="Python 3.11–3.12" /></a>
</p>

**Tiago Silva and João Taborda · Artificial Intelligence · FEUP, University of Porto · Spring 2005**

In 2005, João and I built a neural network from scratch for our college artificial intelligence class. Our assignment was to recognize simple objects in photographs. One of our test subjects was an orange, photographed around the house 112 times.

In 2026, I recovered the C++ source, an interim report and sample images from old email attachments. The final submission was missing. With help from Codex, I used the report to reconstruct the path from an image to a prediction, keeping the surviving code intact.

## Follow a photo through the network

![Four examples from the 2026 reconstruction. The network recognizes the airplane and car it trained on. It calls both unseen photos, an orange and a second airplane, orange.](reconstruction/pipeline.png)

Compare the two airplanes. Both outlines survive edge detection, but the network calls the second one an orange. It only saw one airplane during training. Each bar shows an independent sigmoid score, so the three values can add up to more than one.

[Reproduce the figure and inspect the stages](reconstruction/README.md#reproduce-the-figure)

## What came from which year?

| [2005 · Recovered](original/) | [2026 · Reconstructed](reconstruction/) |
| --- | --- |
| [Neurons, layers and backpropagation](original/cerebro-0.3.2/) written in C++ | [C++ bridge](reconstruction/bridge.cpp) that wires the layers together using the report’s design and initializes their weights |
| [Bitmap library and histogram equalization](original/imagem/) | [Image pipeline](reconstruction/engine.py) that uses OpenCV for decoding, edge detection and resizing |
| [Interim report](original/materials/report.rtf), [network diagram](original/materials/network.bmp), [filter experiments](original/materials/filter-tests/) and 100 of the original orange photos | [Training and prediction commands](reconstruction/recognize.py), inferred labels, data splits and [synthetic shape tests](reconstruction/control.py) |

**The original C++ still does the learning.** The reconstruction calls the recovered [training function](original/cerebro-0.3.2/RedeNeuronal.cpp) and [weight updates](original/cerebro-0.3.2/Neuronio.cpp) directly. All 200 files under `original/` match their recovered bytes. The [archive inventory](PROVENANCE.md) covers the earlier versions, missing pieces and checksums.

## Try the reconstruction

From the repository root, with `uv`, Python 3.11 and `clang++` available, run the balanced shape experiment. It builds the C++ code in a temporary directory and trains a fresh network on circles, squares and triangles.

```sh
uv run --locked --python 3.11 reconstruction/recognize.py control
```

Look for the before-and-after scores on 120 unseen shapes. On Apple silicon with Apple Clang 21, the score went from **44/120 to 95/120** after ten epochs.

## What happened with the photographs?

The 2026 model learned all 82 training images, but it predicted **orange for every held-out photograph**. That scored 20/21 because the test set contained 20 oranges, one airplane and no independent car scene. The result illustrates how a high accuracy score can hide a classifier that fails to distinguish objects.

These measurements describe the reconstruction. The original trained weights and final report have not been recovered.

[Train on the photographs, verify saved weights or use your own dataset](reconstruction/README.md)

## The 2005 design

The [diagram from the report](original/materials/network.bmp) shows how an 80 × 60 edge map feeds 4,800 inputs, three hidden layers of 1,200, 300 and 75 neurons, and three outputs. The reconstruction follows those dimensions. The last surviving C++ demo calculates different layer sizes and reads numeric examples.
