# Neon Comet: Slot Math Simulation

A 5-reel, 3-row, 5-line slot game in C++, with its return to player (RTP) calculated exactly and checked by Monte Carlo simulation.

## Results

| Measure | Value | Method |
|---|---|---|
| RTP | 93.88% | Exact |
| Line hit rate | 6.80% | Exact |
| Simulated RTP | 94.19% ± 0.64% (95% CI) | 1,000,000 spins, seed 1 |
| Spin hit frequency | 28.32% | Simulated |
| Standard deviation | 3.28 × total bet | Simulated |

## Rules

- Lines pay left to right for 3, 4 or 5 matching symbols. Each line pays its best result only.
- WILD substitutes for every symbol.
- The total bet is split evenly across 5 lines: top, middle, bottom, V and inverted V.
- Each reel has 32 stops. Symbol counts and the paytable are at the top of `slot.cpp`.

## The math

Each reel stop is equally likely, so on a single line, a symbol appears with probability (count / 32), independently across reels. There are 7 symbols plus WILD, giving 8^5 = 32,768 line combinations. Weighting each pay by its probability gives the exact line RTP. By linearity of expectation, the five-line game has the same RTP, even though the lines are correlated.

Lines share symbols, so spin-level hit frequency and volatility depend on the reel order. These are estimated by simulation.

## Run it

Requires a C++17 compiler and no extra libraries.

    g++ -std=c++17 -O2 slot.cpp -o slot
    ./slot
    ./slot 5000000 7

## Possible extensions

- Free spins triggered by a scatter symbol
- Exact hit frequency by enumerating all 32^5 reel positions
- Different strips per reel to tune volatility

This is an original educational project. It is not a certified gaming product.
