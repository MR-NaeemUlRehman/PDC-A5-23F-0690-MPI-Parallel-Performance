"""Metrics engine: reads results/raw_timings.csv, writes results/metrics.csv."""
import numpy as np
import pandas as pd


def speedup(ts, tp):      return ts / tp
def efficiency(s, p):     return s / p
def cost(p, tp):          return p * tp
def overhead(p, tp, ts):  return p * tp - ts
def serial_fraction(s, p):
    """Karp-Flatt / Amdahl: f = (1/S - 1/p) / (1 - 1/p); undefined for p = 1."""
    return np.nan if p == 1 else (1 / s - 1 / p) / (1 - 1 / p)


def compute_metrics(raw_csv, out_csv):
    df = pd.read_csv(raw_csv)
    med = df.groupby(["workload", "n", "p"])["time_sec"].median().reset_index()
    ts = med[med.workload == "pi_serial"].set_index("n")["time_sec"]       # T_S per n
    par = med[med.workload == "pi_parallel"]
    rows = []
    for _, r in par.sort_values(["n", "p"]).iterrows():
        n, p, tp = int(r.n), int(r.p), r.time_sec
        s = speedup(ts[n], tp)
        rows.append(dict(n=n, p=p, T_S=ts[n], T_P=tp, speedup=s, efficiency=efficiency(s, p),
                         cost=cost(p, tp), overhead=overhead(p, tp, ts[n]),
                         serial_fraction=serial_fraction(s, p)))
    m = pd.DataFrame(rows)
    m.to_csv(out_csv, index=False)
    return m


def print_table(m):
    hdr = f"{'n':>11} {'p':>2} {'T_S(s)':>9} {'T_P(s)':>9} {'Speedup':>8} {'Eff':>7} {'Cost(s)':>9} {'T_o(s)':>9} {'f':>8}"
    print(hdr); print("-" * len(hdr))
    for _, r in m.iterrows():
        f = "   n/a" if np.isnan(r.serial_fraction) else f"{r.serial_fraction:8.4f}"
        print(f"{int(r.n):>11} {int(r.p):>2} {r.T_S:9.4f} {r.T_P:9.4f} {r.speedup:8.3f} "
              f"{r.efficiency:7.3f} {r.cost:9.4f} {r.overhead:9.4f} {f:>8}")


def isoefficiency_estimate(m, target=0.6):
    """Bonus: model T_S = c*n and T_o(n,p) = a_p + b_p*n (least squares over measured n).
    E = T_S/(T_S+T_o) >= target  <=>  T_o <= T_S*(1-target)/target.
    Solving a_p + b_p*n <= k*c*n gives n >= a_p / (k*c - b_p)."""
    ns = np.array(sorted(m.n.unique()), float)
    ts = np.array([m[m.n == n].T_S.iloc[0] for n in ns])
    c = float(np.sum(ns * ts) / np.sum(ns * ns))          # through-origin fit
    k = (1 - target) / target
    out = {}
    for p in sorted(m.p.unique()):
        if p == 1: continue
        sub = m[m.p == p].sort_values("n")
        b, a = np.polyfit(sub.n.values.astype(float), sub.overhead.values, 1)
        denom = k * c - b
        out[int(p)] = None if denom <= 0 else max(a, 0) / denom
    return out


def print_isoefficiency(m, target=0.6):
    est = isoefficiency_estimate(m, target)
    print(f"\nBonus - estimated n needed for E >= {target} (overhead model T_o = a_p + b_p*n):")
    for p, n in est.items():
        if n is None:
            print(f"  p={p:>2}: not attainable (overhead grows at least as fast as useful work on this machine)")
        else:
            print(f"  p={p:>2}: n >= {n:,.0f}")


if __name__ == "__main__":
    m = compute_metrics("results/raw_timings.csv", "results/metrics.csv")
    print_table(m); print_isoefficiency(m)
