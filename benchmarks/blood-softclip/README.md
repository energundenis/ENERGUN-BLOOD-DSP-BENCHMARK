# Soft Clipper Benchmark

The Blood and C++ programs implement the same cubic soft clipper:

`y = x * (1.5 - 0.5 * x * x)` for inputs in [-1, 1], with hard saturation outside that interval.

Each implementation generates the same deterministic one-million-sample input before timing. It performs two warm-up passes and reports nine measured passes with a checksum.

The benchmark workflow verifies checksum equivalence before reporting median runtime, executable size, and peak resident memory.
