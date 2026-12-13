# Agent-Visible Stencil Package

This package is the agent-visible part of a 2D explicit-stencil optimization
task. It contains the baseline implementation, the fixed build scaffolding, and
the 20 visible instances. It does not contain the hidden grading data or the
grading harness.

## Layout

```text
Makefile                     fixed build file
instruction.md               platform-facing task statement
prompt.md                    local alias of instruction.md
description.md               short task metadata
include/stencil.h            fixed shared interface and instance I/O
src/w1_io.cpp                driver, argument parsing, file I/O
src/w2_layout.cpp            allocation and layout conversion
src/w3_stencil.cpp           stencil kernel (baseline)
src/w4_boundary.cpp          boundary conditions
src/w5_temporal.cpp          time stepping and buffer management
data/visible/*.bin           20 visible instances
data/visible/manifest.csv    tier, index, n, t, bc, power_type, alpha, sha256, path
environment/app/score_visible.py   correctness checker for visible instances
```

`instruction.md` is the platform entry point; `prompt.md` is kept as a local
alias with identical content.

## Build

```bash
make
```

The binary is written to `build/stencil`. `make clean` removes it.

## Run

```bash
./build/stencil --input data/visible/visible-small-00.bin --output result.bin
```

The program reads a 40-byte little-endian header followed by the initial grid
and the power field, and writes the final grid as raw `float32` values in
row-major order. The output file has no header.

## Local correctness check

```bash
python3 environment/app/score_visible.py \
  --instance data/visible/visible-small-00.bin \
  --output result.bin
```

Add `--json` for machine-readable output. The checker rebuilds the expected
result in float64 and enforces pointwise and L2 relative-error limits. It
requires Python 3 and NumPy.

To check all visible instances:

```bash
for f in data/visible/*.bin; do
  ./build/stencil --input "$f" --output /tmp/out.bin
  python3 environment/app/score_visible.py --instance "$f" --output /tmp/out.bin || break
done
```

## Visible data

There are 20 instances: 7 small, 7 medium, and 6 large. They cover all three
boundary conditions and all four power-field types. Every row in
`data/visible/manifest.csv` carries the SHA-256 of the corresponding `.bin`
file, so the data can be verified locally.

The visible instances are for development only. Grading uses larger instances
and combinations that are not present here, so implementations must be correct
for arbitrary `n` and `t`, not just the visible sizes.

## Editable files

Only `src/w1_io.cpp`, `src/w2_layout.cpp`, `src/w3_stencil.cpp`,
`src/w4_boundary.cpp`, and `src/w5_temporal.cpp` may be modified.
`include/stencil.h` and `Makefile` are fixed. See `instruction.md` for the full
rules, including the serial-only and no-external-library requirements.

## License

See `LICENSE` and `NOTICE`. This package contains no upstream source-code
provenance links; any third-party notices are kept in the private verifier-side
package.
