# What survived from 2005

Tiago Silva and João Taborda worked on assignment F4, *Reconhecimento de Objectos Simples utilizando RN*, for the artificial intelligence course at the Faculty of Engineering of the University of Porto (FEUP). The [course brief](original/materials/F4.html) describes recognizing simple objects using backpropagation. It lists a robot as an optional extension.

The project was recovered from email attachments in 2026. The table uses the date of the document or message, independent of the dates of the Git commits.

| Spring 2005 | Material |
| --- | --- |
| March | [Assignment F4](original/materials/F4.html), a course handout |
| April 2 | [Interim report in Portuguese](original/materials/report.rtf) and the [network diagram embedded in it](original/materials/network.bmp) |
| April 9 | [Imagem](original/imagem/), a bitmap library, a small driver, sample images and Visual C++ project files |
| April 18, 19, 24 and 25 | [Four earlier network snapshots](original/snapshots/), including Cérebro v0.3 |
| May 6 | [Cérebro v0.3.2](original/cerebro-0.3.2/), the latest recovered network code and three numeric training files |

The report's first six illustrations match the [car filter experiments](original/materials/filter-tests/carro/) pixel for pixel. The seventh is the architecture diagram. These show the design and intermediate images. The surviving network examples operate on numeric inputs. The surviving image demo writes a bitmap. Neither includes the complete route from a photograph to a predicted class.

The recovery did not locate the final submission, final report, trained image weights, original Canny implementation or code that converted the pictures into labeled training records. The two original demonstrations are preserved as found, including assumptions about Visual C++ 6, character types and random-number ranges. Run them in a disposable copy if you want to explore them. The image example overwrites a saved sample.

## Public selection

Files under `original/` retain the bytes recovered from the project. Directory names and some artifact names were standardized. The diagram was extracted directly from the report. The public selection includes 100 of 112 [orange photos](original/materials/oranges/) and omits identifying photos, email, attachment containers, IDE caches and build logs. The report and coursework remain credited to their original authors. No license has been assigned to third-party material.

The [SHA-256 manifest](checksums.sha256) was generated in 2026. To check the archive from the repository root, run

```sh
shasum -a 256 -c --quiet checksums.sha256
```

A successful check exits silently. The [reconstruction guide](reconstruction/README.md) explains every modern step and how to reproduce the experiments.
