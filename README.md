# PDC-A4-23F-0690 — Message-Passing & Parallel Performance Analyzer

**Course:** Parallel & Distributed Computing — Assignment 4 (Chapter 6)
**Roll No:** 23F-0690
**Chosen workload (Q3):** Option 3 — Monte-Carlo estimation of π with *n* samples.
The serial version (T_S) is vectorised NumPy with no process pool. The parallel version uses `multiprocessing.Pool` with *p* workers, each with an independent RNG stream; the per-worker hit counts are reduced in the parent process.

## Machine specs (Google Colab runtime)
| Item | Value |
|---|---|
| CPU | Intel Xeon @ 2.20 GHz |
| Cores / threads | 2 vCPUs (`nproc` = 2) |
| RAM | 12 GB |
| OS | Ubuntu (Google Colab, Linux) |

## Install & run (one command)
```bash
pip install -r requirements.txt && python src/main.py
```
`QUICK=1 python src/main.py` runs a small smoke test. Outputs: `results/raw_timings.csv`, `results/metrics.csv`, `figures/*.png`.

## Repository layout
```
src/      main.py, workload.py, benchmark.py, metrics.py, plot.py
results/  raw_timings.csv, metrics.csv, terminal_output.txt
figures/  all generated plots
mpi/      q1/ and q2/ MPI C programs (Questions 1 and 2) + mpi_outputs.txt
```
MPI programs: `mpicc prog.c -o prog && mpirun -np <p> ./prog` (see `mpi/mpi_outputs.txt` for all outputs).

## Results table (median of 5 runs)
```
          n  p    T_S(s)    T_P(s)  Speedup     Eff   Cost(s)    T_o(s)        f
--------------------------------------------------------------------------------
    1000000  1    0.0250    0.0383    0.652   0.652    0.0383    0.0133      n/a
    1000000  2    0.0250    0.0417    0.599   0.300    0.0834    0.0584   2.3383
    1000000  4    0.0250    0.0557    0.449   0.112    0.2226    0.1976   2.6354
    1000000  8    0.0250    0.0766    0.327   0.041    0.6124    0.5874   3.3575
   10000000  1    0.2331    0.2504    0.931   0.931    0.2504    0.0173      n/a
   10000000  2    0.2331    0.2147    1.085   0.543    0.4295    0.1964   0.8426
   10000000  4    0.2331    0.2241    1.040   0.260    0.8962    0.6631   0.9483
   10000000  8    0.2331    0.2531    0.921   0.115    2.0251    1.7920   1.0983
  100000000  1    2.3951    2.3940    1.000   1.000    2.3940   -0.0010      n/a
  100000000  2    2.3951    1.9911    1.203   0.601    3.9823    1.5872   0.6627
  100000000  4    2.3951    1.8664    1.283   0.321    7.4655    5.0704   0.7057
  100000000  8    2.3951    2.3223    1.031   0.129   18.5786   16.1835   0.9653

Bonus - estimated n needed for E >= 0.6 (overhead model T_o = a_p + b_p*n):
  p= 2: n >= 82,241,933
  p= 4: not attainable (overhead grows at least as fast as useful work on this machine)
  p= 8: not attainable (overhead grows at least as fast as useful work on this machine)
```

## Figures
![Execution time vs p](figures/1_time_vs_p.png)
![Speedup vs p](figures/2_speedup_vs_p.png)
![Efficiency vs p](figures/3_efficiency_vs_p.png)
![Total overhead vs p](figures/4_overhead_vs_p.png)
![Dashboard](figures/5_dashboard.png)

## Analysis
Monte-Carlo π is an embarrassingly parallel workload: samples are independent, so the only communication is one `pool.map` that sends a (count, seed) pair to each worker and returns a single integer. Even so, the measured speedup is far from the ideal linear line (see the speedup plot). The best result is S = 1.28 at p = 4 for n = 10⁸ (E = 0.32); for n = 10⁶ the parallel version is always *slower* than the serial one (S = 0.65 at p = 1, falling to 0.33 at p = 8).

**Overhead sources.** Total overhead T_o = p·T_P − T_S grows quickly with p: for n = 10⁸ it rises from about 0 s at p = 1 to 1.59 s, 5.07 s and 16.18 s at p = 2, 4, 8. The sources are (1) creating and tearing down the process pool and importing NumPy in each worker, a fixed cost that dominates small problems (at n = 10⁶ the serial work is only 25 ms), (2) pickling/IPC of tasks and results, and (3) resource contention: the Colab machine has only **2 vCPUs**, so for p > 2 the workers are time-sliced on the same cores and compete for caches and memory bandwidth. This is why T_P for n = 10⁸ gets worse again at p = 8 (2.32 s) after improving at p = 4 (1.87 s).

**Efficiency trends and scalability.** Efficiency E = S/p decreases monotonically with p for every n, while cost C = p·T_P grows (n = 10⁸: 2.39 s at p = 1 to 18.58 s at p = 8), so the parallel program does much more total work than the serial one. Larger n is more efficient (at p = 2: E = 0.30, 0.54, 0.60 for n = 10⁶, 10⁷, 10⁸) because the fixed overhead is amortised over more useful work. This is isoefficiency behaviour: to keep E ≥ 0.6 as p doubles, n must grow. The bonus model estimates n ≳ 8.2×10⁷ for p = 2, while for p = 4 and 8 it is not attainable on this machine because overhead grows at least as fast as the useful work once p exceeds the physical core count. The scalability limit here is therefore the 2 available cores, not the algorithm.

**Parallel fraction.** From the serial fraction f = (1/S − 1/p)/(1 − 1/p), n = 10⁸ gives f ≈ 0.66–0.70 at p = 2 and 4 (and 0.97 at p = 8), meaning the effective non-parallelisable part is large. By Amdahl's law S_max = 1/f ≈ 1.4–1.5, which matches the observed plateau around 1.2–1.3. Because f *increases* with p instead of staying constant, the limitation is mostly parallel overhead and hardware contention rather than a truly serial section of the code. With more physical cores and larger n, the same program would show a much smaller f and better scaling.
