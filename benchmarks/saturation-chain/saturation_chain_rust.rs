use std::time::Instant;

const SAMPLES: usize = 262_144;
const WARMUPS: usize = 2;
const ROUNDS: usize = 9;

#[inline(always)]
fn sat(x: f64) -> f64 {
    if x > 1.0 { 1.0 } else if x < -1.0 { -1.0 } else { x * (1.5 - 0.5 * x * x) }
}

#[inline(always)]
fn chain(x: f64) -> f64 {
    let a = sat(x * 1.35);
    let b = sat(a * 1.20);
    sat(b * 1.10)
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
fn process(xs: &[f64], factor: usize) -> f64 {
    let mut sum = 0.0_f64;
    let mut previous = 0.0_f64;
    for &x in xs {
        let mut local = 0.0_f64;
        for substep in 0..factor {
            let t = (substep + 1) as f64 / factor as f64;
            let interpolated = previous + (x - previous) * t;
            local += chain(interpolated);
        }
        sum += local / factor as f64;
        previous = x;
    }
    std::hint::black_box(sum)
}

fn main() {
    let samples = make_input();
    println!("language,factor,round,elapsed_ns,ns_per_sample,checksum");
    for factor in [4usize, 8usize] {
        for _ in 0..WARMUPS { std::hint::black_box(process(&samples, factor)); }
        for round in 0..ROUNDS {
            let start = Instant::now();
            let checksum = process(&samples, factor);
            let elapsed = start.elapsed().as_nanos();
            println!("rust,{factor},{round},{elapsed},{:.9},{:.17}", elapsed as f64 / SAMPLES as f64, checksum);
        }
    }
}

// Trigger a fresh three-language GitHub Actions comparison run.

// Re-run after workflow measurement-order fix.

// Trigger rerun with corrected artifact metadata ordering.
