# ENERGUN Blood vs C++ DSP Benchmark

A small, reproducible microbenchmark comparing the same cubic soft-clipper implementation in Blood and C++.

## What it measures

- 1,000,000 deterministic mono samples per pass
- Two warm-up passes and nine measured rounds
- Median nanoseconds per sample
- Checksum equivalence between implementations
- Executable size and peak resident memory

The benchmark runs on a GitHub-hosted Linux x86-64 runner. Results are useful for an initial language/runtime comparison, not a claim about real-time performance on an MPC or other embedded target.

## Run

Push a change to `main` or open the Actions tab and run **Blood DSP benchmark** manually.

## Implementation

- Blood 0.0.28
- C++20 / Clang -O3
- Same cubic transfer function and deterministic input generator

See the Actions run summary and the uploaded `energun-blood-softclip-results` artifact for measurements.
