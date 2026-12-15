# Running the 2026 reconstruction

Every source file here was written during the 2026 recovery. The [2005 files](../original/) stay in their original encoding and retain their Windows line endings. Run the commands below from the repository root with `uv`, Python 3.11 and `clang++` available. The tested host was an Apple silicon Mac with Apple Clang 21. The Python dependencies are pinned in [uv.lock](../uv.lock).

## Follow one image through the system

1. [engine.py](engine.py) decodes a photo with OpenCV and resizes it to 320 × 240. [bridge.cpp](bridge.cpp) passes its RGB channels to the original `Imagem::equalizadorHistograma` implementation. The [build script](build.sh) compiles with unsigned characters so the color channels can represent 0 through 255.
2. The new code averages RGB, estimates a threshold by iterating over two group means, then applies Canny edge detection and a final binary threshold. The [interim report](../original/materials/report.rtf) describes these stages. The exact final implementation was lost. This version uses OpenCV for Canny and area resampling, includes guards for empty groups and rejects images with no detectable edges.
3. Each 80 × 60 edge map becomes a row of 4,800 values, scaled to an L2 norm of 12. The normalization was added during reconstruction to help sparse edges and textured scenes train at comparable scales.
4. The bridge constructs the layers in the [2005 diagram](../original/materials/network.bmp). It replaces the draft constructor's layer sizes and Windows-specific random number scale with seeded, fan-scaled initialization. The original C++ classes still calculate activations, gradients and weight updates. See [RedeNeuronal::treinar](../original/cerebro-0.3.2/RedeNeuronal.cpp) and [Neuronio::ajustarPesos](../original/cerebro-0.3.2/Neuronio.cpp).
5. [recognize.py](recognize.py) picks the highest of three sigmoid scores. The scores are uncalibrated. Every prediction chooses one label for the whole image. There is no camera interface, object localization or unknown class.

## Reproduce the figure

The [pipeline figure](pipeline.png) shows four examples from the 2026 photo model. From the repository root, train once and then render the figure. The optional `render` dependency is only needed for the second command.

```sh
uv run --locked --python 3.11 reconstruction/recognize.py train
uv run --locked --group render --python 3.11 reconstruction/pipeline.py
```

The [renderer](pipeline.py) takes the intermediate arrays directly from [the preprocessing function](engine.py). The input column shows the RGB image after resizing. The next columns show equalized grayscale, the binary mask, Canny edges and the 80 × 60 map before normalization. The renderer verifies that the second threshold leaves these binary edges unchanged. The network receives the flattened, normalized map and returns three scores.

The training examples are [aviao.bmp](../original/imagem/aviao.bmp) and [carro.bmp](../original/imagem/carro.bmp). The held-out examples are [HPIM1011.jpg](../original/materials/oranges/HPIM1011.jpg) and [aviao2.bmp](../original/imagem/aviao2.bmp). Their scores are checked against the saved test run. The four rows illustrate the steps. See the [complete photo results](../README.md#what-happened-with-the-photographs) for the full split.

## Train, reload and predict

```sh
uv run --locked --python 3.11 reconstruction/recognize.py train
uv run --locked --python 3.11 reconstruction/recognize.py verify
uv run --locked --python 3.11 reconstruction/recognize.py predict original/imagem/aviao.bmp original/imagem/carro.bmp original/imagem/aviao2.bmp
```

The first two images are training examples. The second airplane is held out. Labels and their order were inferred from the surviving material. The first 80 public orange photos by filename are training examples. The remaining 20 are held out. Filtered copies of the reference images are excluded. The code checks for identical processed inputs across splits.

Training uses seed 2005, ten epochs and one-hot targets. Each epoch oversamples the smaller classes to balance the number of updates. Repeating one car scene 80 times still gives the network only one view to learn from. Check the confusion matrix alongside accuracy. Rows are true classes and columns are predicted classes.

The build runs in a temporary directory. Each training run replaces the generated files in the ignored `reconstruction/results/` directory.

| Output | Contents |
| --- | --- |
| `weights.npy` | Reconstructed weights and biases stored as 32-bit floats |
| `train.treino`, `test.treino` | 4,800 inputs and three targets per row in the old numeric format |
| `training.json` | Sample paths, per-epoch error, predictions, confusion matrix and constant-label baseline |

The trainer reloads weights into a fresh network and checks that every held-out score matches. The separate `verify` command regenerates features and checks both splits against the saved data. Use the new driver for the generated files. The original demonstration has a short line buffer and writes temporary files.

## Isolate learning from the photo imbalance

```sh
uv run --locked --python 3.11 reconstruction/recognize.py control
```

[control.py](control.py) generates circles, squares and triangles with varying positions, sizes and intensities. Training and test sets use different random seeds and contain 80 and 40 unique inputs per class respectively. This experiment starts with a fresh network and writes only `control.json`. It leaves the photo model alone. The normalization choice followed experiments with simpler shapes. The reported control uses a fresh test seed.

## Train on another collection

Prepare a separate dataset with `train/` and `test/` directories. Give each the same three class subdirectories, each containing JPEG, BMP or PNG files. Their sorted names define the output order. Keep different versions of the same scene in a single split and use independent scenes for testing.

```sh
uv run --locked --python 3.11 reconstruction/recognize.py --data /path/to/dataset train
uv run --locked --python 3.11 reconstruction/recognize.py --data /path/to/dataset verify
uv run --locked --python 3.11 reconstruction/recognize.py --data /path/to/dataset predict /path/to/photo.jpg
```

Custom results go into `reconstruction-results/` under the supplied dataset.
