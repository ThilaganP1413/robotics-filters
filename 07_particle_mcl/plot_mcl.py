#!/usr/bin/env python3
"""MCL plots: particle snapshots over time, estimate error, N_eff."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402
import robot2d_plot as rp  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

d = load_csv("out/07_mcl.csv")
p = load_csv("out/07_particles.csv")
lms = load_csv("out/landmarks.csv")
times = np.unique(p["t"])

ncol = 4
nrow_snap = int(np.ceil(len(times) / ncol))
fig = plt.figure(figsize=(16, 4 * nrow_snap + 5))
for i, t in enumerate(times):
    ax = fig.add_subplot(nrow_snap + 2, ncol, i + 1)
    m = p["t"] == t
    w = p["w"][m]
    ax.scatter(p["x"][m], p["y"][m], s=2 + 200 * w / max(w.max(), 1e-12), c=w, cmap="viridis", alpha=0.6)
    ax.plot(lms["x"], lms["y"], "r^", ms=6)
    j = np.argmin(np.abs(d["t"] - t))
    ax.plot(d["x_true"][j], d["y_true"][j], "k*", ms=14, label="truth")
    ax.plot(d["x_est"][j], d["y_est"][j], "mx", ms=12, mew=2, label="estimate")
    ax.set_xlim(-17, 17)
    ax.set_ylim(-17, 17)
    ax.set_aspect("equal")
    ax.set_title(f"t = {t:.1f} s")
    if i == 0:
        ax.legend(fontsize=7)

t = d["t"]
ex, ey, eth = rp.errors(d)
ax = fig.add_subplot(nrow_snap + 2, 1, nrow_snap + 1)
ax.plot(t, np.hypot(ex, ey), label="position error [m]")
ax.plot(t, np.abs(eth), label="|θ error| [rad]")
ax.set_yscale("log")
ax.legend()
ax.grid(alpha=0.3)
ax.set_title("Error (kidnapping at t = 45 s)")
ax = fig.add_subplot(nrow_snap + 2, 1, nrow_snap + 2)
ax.plot(t, d["neff"])
ax.set_ylabel("N_eff")
ax.set_xlabel("t [s]")
ax.grid(alpha=0.3)
finish(fig, "out/07_mcl.png")
