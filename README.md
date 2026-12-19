# Quant Foundations

Stochastic-process tools implemented in Python and C++, built while preparing for quantitative research roles. Background: space-physics PhD (Shandong University) working on extreme-event classification in large time series; this repo collects the probability/modelling side-projects.

## Contents
- **markov/** — Discrete-time Markov chain (Python): transition-matrix validation, state simulation. C++ version estimates a 3-state (down/up/unchanged) transition matrix from S&P 500 daily closes, 1950–2018 — a simple market-regime model, with n-step probabilities and steady state.
- **coinflip/** — Bernoulli trials in Python and C++: empirical frequencies vs theoretical probabilities (law of large numbers).
- **random_walk/** — Random walk (Python) and gambler's-ruin simulation (C++): absorption at 0 / target, empirical winning probability vs theory.
- **notebooks/** — Exploratory quant strategy notes.

## Run
Python: `pip install -r requirements.txt`, then run any module directly, e.g. `python3 markov/markov.py`.

C++ (from repo root):
- `g++ -std=c++17 -O2 -o /tmp/coinflip coinflip/coinflip.cpp && /tmp/coinflip`
- `g++ -std=c++17 -O2 -o /tmp/rw random_walk/cpp/main.cpp random_walk/cpp/random_walk.cpp && /tmp/rw`
- Markov C++ needs S&P 500 daily data at `markov/cpp/data/sp500_1950_2018.csv` (not included; any CSV with close price in the 5th column works):
  `g++ -std=c++17 -O2 -o /tmp/markov markov/cpp/main.cpp markov/cpp/markov.cpp && /tmp/markov`

## Roadmap
Stationary distributions and mixing times; Brownian motion and geometric Brownian motion; option pricing by Monte Carlo; backtesting with transaction costs.
