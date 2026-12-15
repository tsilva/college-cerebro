// RECONSTRUCTION (2026). New glue for the two unmodified 2005 C++ projects.
// The original main programs are deliberately excluded.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <random>
#include <vector>
#include "Imagem.h"
#include "RedeNeuronal.h"
#include "constantes.h"

namespace {
constexpr int inputs = 80 * 60;
constexpr int outputs = 3;
constexpr int sizes[] = {inputs, 1200, 300, 75, outputs};

// The v0.3.2 constructor derives a different topology. Bootstrap with the
// smallest legal shape, then rebuild its public layer vector before wiring.
struct Classifier {
    RedeNeuronal network{3, 3, BACKPROPAGATION};
    explicit Classifier(unsigned seed) {
        std::mt19937 engine(seed);
        auto &layers = network.camadas;
        layers.clear();
        layers.reserve(5);
        for (int n : sizes) layers.emplace_back(n);
        for (auto &layer : layers) {
            layer.alterarCoeficienteAprendizagem(0.5f);
            for (auto &neuron : layer.neuronios) neuron.bias = 0;
        }
        // Replace the Windows-specific 32767 scale with seeded, fan-scaled
        // weights. Center hidden outputs at initialization via the next bias.
        for (size_t i = 1; i < layers.size(); ++i) {
            auto &src = layers[i-1].neuronios;
            auto &dst = layers[i].neuronios;
            float limit = 2.0f * std::sqrt(6.f / (src.size() + dst.size()));
            for (auto &a : src) {
                a.ligacoes.reserve(dst.size());
                for (auto &b : dst) {
                    float w = (float(engine()) / float(engine.max()) * 2 - 1) * limit;
                    a.ligacoes.emplace_back(&b, w);
                    if (i > 1) b.bias -= 0.5f * w;
                }
            }
        }
    }
};
}

extern "C" {
// Supply decoded RGB samples instead of passing arbitrary file headers to
// the old BMP reader. Compile with -funsigned-char for 0..255 channels.
void equalize_rgb(const unsigned char *rgb, int width, int height, unsigned char *gray) {
    static Imagem image;
    image.largura = width;
    image.altura = height;
    image.numeroBits = 24;
    image.numeroCores = 1 << 24;
    for (int y=0; y<height; ++y)
        for (int x=0; x<width; ++x) {
            const unsigned char *p = rgb + 3 * (y * width + x);
            image.alteraCorPixel(x, y, p[0], p[1], p[2]);
        }
    image.equalizadorHistograma();
    for (int y=0; y<height; ++y)
        for (int x=0; x<width; ++x) {
            Cor c = image.devolveCorPixel(x, y);
            gray[y * width + x] = (int(c.R) + c.G + c.B) / 3;
        }
}

Classifier *create_net(unsigned seed) { return new Classifier(seed); }
void free_net(Classifier *c) { delete c; }

void predict_one(Classifier *c, const float *x, float *scores) {
    auto &net = c->network;
    net.testar(std::vector<float>(x, x + inputs), std::vector<float>(outputs), SILENCIO);
    for (int i=0; i<outputs; ++i) scores[i] = net.camadas.back().neuronios[i].saida;
}

void train_one(Classifier *c, const float *x, int label) {
    std::vector<float> target(outputs);
    target.at(label) = 1;
    c->network.treinar(std::vector<float>(x, x + inputs), target);
}

// Store only scalar parameters, never pointers or executable objects.
size_t parameters(Classifier *c, float *buffer, int load) {
    size_t count = 0;
    auto visit = [&](float &value) {
        if (buffer) {
            if (load) value = buffer[count];
            else buffer[count] = value;
        }
        ++count;
    };
    for (auto &layer : c->network.camadas)
        for (auto &node : layer.neuronios) {
            visit(node.bias);
            for (auto &edge : node.ligacoes) visit(edge.second);
        }
    return count;
}
}
