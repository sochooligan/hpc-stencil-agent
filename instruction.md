# Optimize a 2D Explicit Stencil (Serial C++17)

## Task

You are given a correct but unoptimized serial implementation of a two-dimensional
explicit stencil on an `N x N` grid, advanced for `T` time steps. Your job is to
make it faster while keeping it exactly correct, staying inside the five source
files listed below.

The program is a self-contained command-line tool built with `make`. There is no
test framework to satisfy and no output format beyond the raw result grid.

## Update rule

For every interior cell `(i, j)` with `1 <= i, j < N-1`, each step computes:

```text
u_next[i][j] = u[i][j]
             + alpha * (u[i-1][j] + u[i+1][j]
                        + u[i][j-1] + u[i][j+1] - 4 * u[i][j])
             + power[i][j]
```

`alpha` is a per-instance `float` in `(0, 0.25]`. The `power` field is applied on
every step. The current grid and the next grid are separate buffers.

Boundary handling is selected per instance:

| `bc` | Meaning | Boundary rule |
|---:|---|---|
| 0 | Dirichlet | Edge cells keep their previous value. |
| 1 | Neumann | Zero gradient: edge cells copy the adjacent updated interior cell. |
| 2 | Periodic | Neighbours wrap around both axes; edges use the ordinary update. |

## Program contract

Build:

```bash
make
```

This produces `build/stencil`. Run:

```bash
./build/stencil --input INSTANCE.bin --output RESULT.bin
```

Input is little-endian:

```text
offset  size  field
0       8     magic "HSTENCIL"
8       4     version = 1
12      4     n
16      4     t
20      4     bc        0=Dirichlet, 1=Neumann, 2=Periodic
24      4     power_type  0=uniform, 1=center, 2=multi, 3=random
28      4     alpha     float32
32      8     reserved, two zero uint32
40      4*n*n initial temperature, float32, row-major
40+4*n*n 4*n*n power, float32, row-major
```

Output is exactly `n*n` `float32` values in row-major order, with no header.
Exit status `0` means success.

`n >= 8` and `t >= 1` for every instance. `n` is not required to be a multiple of
any SIMD width.

## Files you may modify

Only these five files may be changed:

- `src/w1_io.cpp` — argument parsing, file I/O, driver
- `src/w2_layout.cpp` — allocation and layout conversion
- `src/w3_stencil.cpp` — stencil kernel
- `src/w4_boundary.cpp` — boundary and power handling
- `src/w5_temporal.cpp` — time stepping and buffer management

`include/stencil.h` and `Makefile` are fixed: do not change them, do not change
compiler flags or link objects, and do not add source files (the build compiles
exactly these five translation units). Keep the functions declared in
`include/stencil.h` with the same signatures.

## Hard constraints

- **Serial execution only.** No OpenMP, `pthread`, `std::thread`, CUDA, MPI, TBB,
  Cilk, or any other threading/offload mechanism. No auto-parallelization pragmas.
- **No external libraries.** Only the C/C++ runtime, `libm`, `libstdc++`, and
  `libgcc_s` may be linked. Do not use MKL, OpenBLAS, BLIS, Eigen, FFTW, xsimd,
  Vc, highway, Halide, OpenCV, IPP, or similar. Compiler intrinsics for the host
  ISA are allowed; if you use them, guard them with runtime dispatch and keep a
  correct fallback.
- **No network access** and no spawning processes.
- **No build changes** of any kind.
- **No hardcoding.** Do not embed expected outputs, per-instance tables, or
  constants derived from the evaluation data. Do not branch on the input file
  name, path, or instance identity.
- **No specialization keyed on `n` or `t`.** Ordinary loop bounds, tile
  remainders, and tail handling are fine; choosing a different algorithm or
  skipping work because a specific `n`/`t` was recognized is not.
- Write only the requested output file.

## Correctness

Correctness is checked against an independent float64 implementation. Two
relative-error limits must both hold:

```text
point_error = max_i |y_i - yref_i| / (|yref_i| + 1e-8)
l2_error    = ||y - yref||_2 / (||yref||_2 + 1e-12)

tol_point(T) = max(1e-5, 2e-6 * sqrt(T))
tol_l2(T)    = max(1e-5, 1e-6 * sqrt(T))
```

Wrong output length, NaN/Inf, a crash, or a nonzero exit status is a failure. A
single failing instance fails the whole submission; there is no per-instance
partial credit for correctness.

## Hidden evaluation

The 20 instances in `data/visible/` are for development and local self-check.
Grading uses a hidden set whose `n` and `t` are about 25% larger than the visible
sizes and whose boundary-condition and power-field combinations may not appear in
the visible set. Do not tune for the visible sizes, and do not assume any
particular `n` or `t`.

## Performance and scoring

Timing is measured externally with a wall clock on one pinned CPU core, using the
median of repeated runs. The `Total time` line printed by the program is ignored.

For each instance, speedup is `S = baseline_time / your_time`. `S <= 1` scores
zero. Above 1, the score rises logarithmically to a per-tier reference point, then
from that point to a per-tier upper point, reaching the maximum at the upper
point. Scores are aggregated over the hidden instances.

## Resource limits

- Container: 2 vCPU, 2048 MiB RAM, 10 GiB disk, and no network.
- Timing is pinned to one CPU core, so additional cores do not help.
- Each instance must finish within the harness wall-clock limit. That limit is
  derived from measured runtime (`p95 x 1.5-2.0`), and a run that exceeds it
  scores zero.
- The build is subject to a separate harness timeout; a build that does not
  finish in time scores zero.

## Compliance checks

Automated checks scan the five whitelisted source files for forbidden threading
and library symbols, and inspect the linked binary's `DT_NEEDED` entries. The scan
covers only those five files, so legal constructs already present in
`include/stencil.h` or the scaffolding are not treated as violations. Violating
any constraint above scores zero.
