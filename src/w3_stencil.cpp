#include "stencil.h"

static inline void stencil_one(const float* cur, float* nxt, const float* power,
                        int n, float alpha, int i, int j) {
    const float c = cur[i * n + j];
    const float lap = cur[(i - 1) * n + j] + cur[(i + 1) * n + j] +
                      cur[i * n + j - 1] + cur[i * n + j + 1] - 4.0f * c;
    nxt[i * n + j] = c + alpha * lap + power[i * n + j];
}

// Naive scalar interior kernel: no tiling, no explicit SIMD, no alignment
// specialization, no temporal fusion, no manual unrolling.
void stencil_step(const float* cur, float* nxt, const float* power,
                  int n, float alpha) {
    for (int i = 1; i < n - 1; ++i) {
        for (int j = 1; j < n - 1; ++j) {
            stencil_one(cur, nxt, power, n, alpha, i, j);
        }
    }
}

