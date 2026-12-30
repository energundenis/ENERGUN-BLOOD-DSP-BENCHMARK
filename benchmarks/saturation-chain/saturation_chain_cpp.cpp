#include <chrono>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace {
constexpr std::uint64_t kSamples = 262'144;
constexpr unsigned kWarmups = 2;
constexpr unsigned kRounds = 9;

inline double sat(double x) noexcept {
    if (x > 1.0) return 1.0;
    if (x < -1.0) return -1.0;
    return x * (1.5 - 0.5 * x * x);
}

inline double chain(double x) noexcept {
    const double a = sat(x * 1.35);
    const double b = sat(a * 1.20);
    return sat(b * 1.10);
}

std::vector<double> make_input() {
    std::vector<double> xs;
    xs.reserve(kSamples);
    std::uint64_t state = 0x123456789abcdef0ULL;
    for (std::uint64_t i = 0; i < kSamples; ++i) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        const double raw = static_cast<double>(state >> 40U);
        xs.push_back((raw / 8388607.5) - 1.0);
    }
    return xs;
}

double process(const std::vector<double>& xs, unsigned factor) noexcept {
    double sum = 0.0;
    double previous = 0.0;
    for (double x : xs) {
        double local = 0.0;
        for (unsigned substep = 0; substep < factor; ++substep) {
            const double t = static_cast<double>(substep + 1U) / static_cast<double>(factor);
            const double interpolated = previous + (x - previous) * t;
            local += chain(interpolated);
        }
        sum += local / static_cast<double>(factor);
        previous = x;
    }
    return sum;
}
} // namespace

int main() {
    const auto samples = make_input();
    std::puts("language,factor,round,elapsed_ns,ns_per_sample,checksum");
    for (unsigned factor : {4U, 8U}) {
        for (unsigned i = 0; i < kWarmups; ++i) {
            volatile double warm = process(samples, factor);
            (void)warm;
        }
        for (unsigned round = 0; round < kRounds; ++round) {
            const auto start = std::chrono::steady_clock::now();
            const double checksum = process(samples, factor);
            const auto stop = std::chrono::steady_clock::now();
            const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count();
            volatile double sink = checksum;
            (void)sink;
            std::printf("cpp,%u,%u,%lld,%.9f,%.17g\n",
                        factor, round, static_cast<long long>(elapsed),
                        static_cast<double>(elapsed) / static_cast<double>(kSamples), checksum);
        }
    }
    return 0;
}
