use std::time::Instant;

const SAMPLES: usize = 1_000_000;
const WARMUPS: usize = 2;
const ROUNDS: usize = 9;

#[inline(always)]
fn soft_clip(x: f64) -> f64 {
    if x > 1.0 { 1.0 } else if x < -1.0 { -1.0 } else { x * (1.5 - 0.5 * x * x) }
}

fn make_input() -> Vec<f64> {
    let mut xs = Vec::with_capacity(SAMPLES);
    let mut state: u64 = 0x1234_5678_9abc_def0;
    for _ in 0..SAMPLES {
        state = state.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        let raw = (state >> 40) as f64;
        xs.push((raw / 8388607.5) - 1.0);
    }
    xs
}

#[inline(never)]
fn process(xs: &[f64]) -> f64 {
    let mut sum = 0.0_f64;
    for &x in xs { sum += soft_clip(x); }
    std::hint::black_box(sum)
}

fn main() {
    let samples = make_input();
    for _ in 0..WARMUPS { std::hint::black_box(process(&samples)); }
    println!("language,round,elapsed_ns,ns_per_sample,checksum");
    for round in 0..ROUNDS {
        let start = Instant::now();
        let checksum = process(&samples);
        let elapsed = start.elapsed().as_nanos();
        println!("rust,{round},{elapsed},{:.9},{:.17}", elapsed as f64 / SAMPLES as f64, checksum);
    }
}

// Trigger a fresh three-language GitHub Actions comparison run.
