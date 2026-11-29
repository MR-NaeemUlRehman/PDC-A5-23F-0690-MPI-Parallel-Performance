"""Timing loop: all (n, p) combinations, 5 repeats, saved to results/raw_timings.csv."""
import csv, os, time
from workload import pi_serial, pi_parallel

SIZES = [10**6, 10**7, 10**8]
PROCS = [1, 2, 4, 8]
RUNS = 5


def run_benchmark(out_csv, sizes=SIZES, procs=PROCS, runs=RUNS):
    os.makedirs(os.path.dirname(out_csv), exist_ok=True)
    with open(out_csv, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["workload", "n", "p", "run", "time_sec"])
        for n in sizes:
            for r in range(1, runs + 1):                      # serial baseline (T_S)
                t0 = time.perf_counter(); pi_serial(n); t = time.perf_counter() - t0
                w.writerow(["pi_serial", n, 1, r, f"{t:.6f}"])
                print(f"serial   n={n:>9} p=1 run={r} {t:.3f}s", flush=True)
            for p in procs:
                for r in range(1, runs + 1):
                    t0 = time.perf_counter(); pi_parallel(n, p); t = time.perf_counter() - t0
                    w.writerow(["pi_parallel", n, p, r, f"{t:.6f}"])
                    print(f"parallel n={n:>9} p={p} run={r} {t:.3f}s", flush=True)
                f.flush()
    return out_csv
