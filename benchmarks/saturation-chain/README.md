# Three-Stage Saturation Chain Benchmark

Compares Blood and C++ on the same stateful audio-processing workload.

## Signal path
- Three serial cubic saturators with drive values 1.35, 1.20 and 1.10.
- Linear interpolation between the previous and current input sample.
- 4x and 8x internal substeps per input sample.
- Box decimation (average of the processed substeps).
- Previous-input state is carried across the buffer.

The saturator is: `sat(x) = clamp(x * (1.5 - 0.5*x*x), -1, 1)`.

Each run processes 262,144 deterministic mono samples. Both languages use the same generator, processing order, initial state and checksum. The workflow performs two warm-ups and nine measured rounds for each oversampling factor.

**Important:** this is a controlled compute benchmark, not a production-quality oversampling design. Linear interpolation plus box decimation is deliberately simple; it is not a substitute for a band-limited polyphase oversampling filter. Results do not establish real-time performance on MPC hardware.
