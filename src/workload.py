"""Workload: Monte-Carlo estimation of pi (Option 3).
Serial (T_S) and parallel (multiprocessing) implementations share one fast NumPy kernel."""
import numpy as np
from multiprocessing import Pool

BLOCK = 5_000_000  # samples per vectorised block (bounds memory use)


def _count_inside(args):
    """Count random points (x, y) in [0,1)^2 that fall inside the unit quarter circle."""
    n, seed = args
    rng = np.random.default_rng(seed)
    inside, done = 0, 0
    while done < n:
        m = min(BLOCK, n - done)
        x = rng.random(m)
        y = rng.random(m)
        inside += int(np.count_nonzero(x * x + y * y <= 1.0))
        done += m
    return inside


def pi_serial(n, seed=0):
    """Fastest single-process version (vectorised NumPy, no pool) -> T_S."""
    return 4.0 * _count_inside((n, seed)) / n


def pi_parallel(n, p, seed=0):
    """Split n samples across p worker processes (independent RNG streams), then reduce."""
    base, rem = divmod(n, p)
    tasks = [(base + (1 if i < rem else 0), seed + i + 1) for i in range(p)]
    with Pool(processes=p) as pool:                 # pool start-up counted as overhead
        counts = pool.map(_count_inside, tasks)     # map = scatter work, gather counts
    return 4.0 * sum(counts) / n                    # reduction
