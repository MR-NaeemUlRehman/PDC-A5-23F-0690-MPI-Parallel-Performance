"""Run everything end-to-end:  python src/main.py   (set QUICK=1 for a fast smoke test)"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)  # all paths are relative to the repo root

from benchmark import run_benchmark, SIZES, PROCS, RUNS
from metrics import compute_metrics, print_table, print_isoefficiency
from plot import make_plots

if __name__ == "__main__":
    quick = os.environ.get("QUICK") == "1"
    sizes, runs = ([10**5, 10**6, 10**7], 2) if quick else (SIZES, RUNS)
    run_benchmark("results/raw_timings.csv", sizes=sizes, procs=PROCS, runs=runs)
    m = compute_metrics("results/raw_timings.csv", "results/metrics.csv")
    print_table(m); print_isoefficiency(m)
    make_plots()
