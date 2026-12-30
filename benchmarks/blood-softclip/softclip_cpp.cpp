#include <chrono>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace {
constexpr std::uint64_t kSamples = 1'000'000;
constexpr unsigned kWarmups = 2;
constexpr unsigned kRounds = 9;

inline double soft_clip(double x) noexcept {
    if (x > 1.0) return 1.0;
    if (x < -1.0) return -1.0;
    return x * (1.5 - 0.5 * x * x);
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

double process(const std::vector<double>& xs) noexcept {
    double sum = 0.0;
    for (double x : xs) sum += soft_clip(x);
    return sum;
}
} // namespace

int main() {
    const auto samples = make_input();
    for (unsigned i = 0; i < kWarmups; ++i) {
        volatile double warm = process(samples);
        (void)warm;
    }

    std::puts("language,round,elapsed_ns,ns_per_sample,checksum");
    for (unsigned round = 0; round < kRounds; ++round) {
        const auto start = std::chrono::steady_clock::now();
        const double checksum = process(samples);
        const auto stop = std::chrono::steady_clock::now();
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count();
        volatile double sink = checksum;
        (void)sink;
        std::printf("cpp,%u,%lld,%.9f,%.17g\n",
                    round,
                    static_cast<long long>(elapsed),
                    static_cast<double>(elapsed) / static_cast<double>(kSamples),
                    checksum);
    }
    return 0;
}
