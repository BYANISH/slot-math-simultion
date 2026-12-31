// Neon Comet: a 5-reel, 3-row, 5-line slot with exact math and simulation.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

constexpr int SYMBOLS = 8, REELS = 5, STOPS = 32, LINES = 5, WILD = 0;

// Order: WILD, COMET, PLANET, MOON, A, K, Q (index 7 is unused: J)
constexpr int COUNTS[SYMBOLS] = {2, 3, 4, 5, 5, 6, 7, 0};
// Pays for 3, 4, 5 of a kind, as multiples of the line bet
constexpr int PAYS[SYMBOLS][3] = {
    {40, 200, 1000}, {25, 100, 400}, {15, 50, 200}, {10, 30, 100},
    {6, 18, 75},     {4, 14, 50},    {3, 10, 40},   {0, 0, 0}};
// Row (0 = top) used on each reel
constexpr int PAYLINES[LINES][REELS] = {
    {1, 1, 1, 1, 1}, {0, 0, 0, 0, 0}, {2, 2, 2, 2, 2},
    {0, 1, 2, 1, 0}, {2, 1, 0, 1, 2}};

using Line = std::array<int, REELS>;
using Strips = std::array<std::vector<int>, REELS>;

// Best pay on one line. Wilds substitute for every symbol.
int linePay(const Line& line) {
    int best = 0;
    for (int target = 0; target < SYMBOLS; ++target) {
        int run = 0;
        while (run < REELS && (line[run] == target || line[run] == WILD)) ++run;
        if (run >= 3) best = std::max(best, PAYS[target][run - 3]);
    }
    return best;
}

// Shuffled with our own loop so every compiler builds the same reels.
Strips makeReels() {
    Strips reels;
    for (int r = 0; r < REELS; ++r) {
        for (int s = 0; s < SYMBOLS; ++s)
            reels[r].insert(reels[r].end(), COUNTS[s], s);
        std::mt19937 rng(r);
        for (int i = STOPS - 1; i > 0; --i)
            std::swap(reels[r][i], reels[r][rng() % (i + 1)]);
    }
    return reels;
}

// RTP and hit rate of one line, from every weighted symbol combination.
std::pair<double, double> exactLineStats() {
    double rtp = 0, hit = 0;
    for (int code = 0; code < 32768; ++code) {  // 8^5
        Line line;
        double prob = 1;
        for (int r = 0, c = code; r < REELS; ++r, c /= SYMBOLS) {
            line[r] = c % SYMBOLS;
            prob *= static_cast<double>(COUNTS[line[r]]) / STOPS;
        }
        const int pay = linePay(line);
        rtp += prob * pay;
        if (pay > 0) hit += prob;
    }
    return {rtp, hit};
}

int main(int argc, char* argv[]) {
    const long long spins = argc > 1 ? std::atoll(argv[1]) : 1000000;
    const auto seed = argc > 2 ? std::strtoul(argv[2], nullptr, 10) : 1UL;
    if (spins <= 0) {
        std::cerr << "Usage: slot [spins] [seed]\n";
        return 1;
    }

    const Strips reels = makeReels();
    std::mt19937 rng(static_cast<std::uint32_t>(seed));
    double sum = 0, squares = 0, top = 0;
    long long hits = 0;

    for (long long n = 0; n < spins; ++n) {
        int stop[REELS];
        for (int& s : stop) s = rng() % STOPS;  // unbiased: 32 divides 2^32
        int total = 0;
        for (const auto& payline : PAYLINES) {
            Line line;
            for (int r = 0; r < REELS; ++r)
                line[r] = reels[r][(stop[r] + payline[r]) % STOPS];
            total += linePay(line);
        }
        const double win = static_cast<double>(total) / LINES;
        sum += win;
        squares += win * win;
        hits += total > 0;
        top = std::max(top, win);
    }

    const auto [rtp, lineHit] = exactLineStats();
    const double mean = sum / spins;
    const double sd = std::sqrt(std::max(squares / spins - mean * mean, 0.0));

    std::cout << std::fixed << std::setprecision(4)
              << "Exact RTP:           " << rtp * 100 << "%\n"
              << "Exact line hit rate: " << lineHit * 100 << "%\n\n"
              << "Simulated spins:     " << spins << "\n"
              << "Simulated RTP:       " << mean * 100 << "% (95% CI +/- "
              << 196 * sd / std::sqrt(static_cast<double>(spins)) << "%)\n"
              << "Spin hit frequency:  " << hits * 100.0 / spins << "%\n"
              << "Standard deviation:  " << sd << " x total bet\n"
              << "Largest win seen:    " << top << " x total bet\n";
}
