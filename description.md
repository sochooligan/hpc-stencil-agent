# Description

**Title:** Optimize a 2D explicit stencil (serial C++17)

**Summary:** A correct, unoptimized serial implementation of a 2D explicit
five-point stencil on an `N x N` grid is provided together with 20 visible
instances. The agent must speed it up while preserving bit-level output format
and numerical correctness, modifying only five whitelisted source files.

**Language / build:** C++17, `make`, `g++` with `-O2 -std=c++17 -Wall -Wextra`.
The build file and shared header are fixed.

**Program interface:**

```bash
./build/stencil --input INSTANCE.bin --output RESULT.bin
```

Instances use a 40-byte little-endian header followed by two `N*N` `float32`
arrays (initial temperature and power); the output is a raw `N*N` `float32`
grid. Boundary conditions are Dirichlet, Neumann, or periodic.

**Scope of edits:** `src/w1_io.cpp`, `src/w2_layout.cpp`, `src/w3_stencil.cpp`,
`src/w4_boundary.cpp`, `src/w5_temporal.cpp`.

**Constraints:** serial only; no threading, GPU, or external numerical
libraries; no network; no build changes; no hardcoded outputs; no
specialization keyed on `N` or `T`.

**Correctness:** checked against an independent float64 implementation with
pointwise and L2 relative-error limits that scale with `sqrt(T)`.

**Evaluation:** external wall-clock speedup over the provided baseline on a
hidden set with roughly 25% larger `N` and `T` and unseen boundary/source
combinations. A submission no faster than the baseline scores zero.

**Visible self-check:**

```bash
python3 environment/app/score_visible.py \
  --instance data/visible/visible-small-00.bin --output result.bin
```
