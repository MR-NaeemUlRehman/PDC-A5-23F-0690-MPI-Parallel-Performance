"""Reads results/metrics.csv and writes all plots to figures/."""
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd


def _lines(ax, m, col, ylabel, title, ideal=False):
    for n, g in m.groupby("n"):
        ax.plot(g.p, g[col], marker="o", label=f"n = {n:.0e}")
    if ideal:
        ps = sorted(m.p.unique()); ax.plot(ps, ps, "k--", label="Ideal linear speedup")
    ax.set_xscale("log", base=2); ax.set_xticks(sorted(m.p.unique()))
    ax.set_xticklabels(sorted(m.p.unique()))
    ax.set_xlabel("Number of processes (p)"); ax.set_ylabel(ylabel)
    ax.set_title(title); ax.grid(alpha=.3); ax.legend()


SPECS = [
    ("T_P", "Execution time (seconds)", "Execution Time vs p", False, "1_time_vs_p.png"),
    ("speedup", "Speedup S = T_S / T_P (unitless)", "Speedup vs p", True, "2_speedup_vs_p.png"),
    ("efficiency", "Efficiency E = S / p (unitless)", "Efficiency vs p", False, "3_efficiency_vs_p.png"),
    ("overhead", "Total overhead T_o (seconds)", "Total Overhead vs p", False, "4_overhead_vs_p.png"),
]


def make_plots(csv="results/metrics.csv", outdir="figures"):
    os.makedirs(outdir, exist_ok=True)
    m = pd.read_csv(csv)
    for col, yl, title, ideal, fn in SPECS:
        fig, ax = plt.subplots(figsize=(6.5, 4.5))
        _lines(ax, m, col, yl, title, ideal); fig.tight_layout()
        fig.savefig(os.path.join(outdir, fn), dpi=150); plt.close(fig)
    fig, axs = plt.subplots(2, 2, figsize=(13, 9))
    for ax, (col, yl, title, ideal, _) in zip(axs.ravel(), SPECS):
        _lines(ax, m, col, yl, title, ideal)
    fig.suptitle("Monte-Carlo pi: Parallel Performance Dashboard", fontsize=15)
    fig.tight_layout(); fig.savefig(os.path.join(outdir, "5_dashboard.png"), dpi=150); plt.close(fig)
    print(f"Saved 5 figures to {outdir}/")


if __name__ == "__main__":
    make_plots()
