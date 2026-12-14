#!/usr/bin/env python3
"""UKF vs EKF on the same run: trajectories, errors with ±3σ, NEES, RMSE.

Run both programs with the SAME Robot2DConfig changes first.
"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402
import robot2d_plot as rp  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

runs = [("EKF", "out/05_ekf.csv", "tab:blue"), ("UKF", "out/06_ukf.csv", "tab:orange")]
runs = [(n, load_csv(p), c) for n, p, c in runs if os.path.exists(p)]
lms = load_csv("out/landmarks.csv")

fig = plt.figure(figsize=(15, 8))
ax = fig.add_subplot(1, 2, 1)
for i, (name, d, c) in enumerate(runs):
    rp.plot_trajectory(ax, d, lms if i == 0 else None, label=name, color=c, ellipse_every=80)
axes = [fig.add_subplot(4, 2, i) for i in (2, 4, 6)]
nees_ax = fig.add_subplot(4, 2, 8)
summary = []
for name, d, c in runs:
    rp.plot_errors(axes, d, label=name, color=c)
    nees_ax.plot(d["t"], np.cumsum(d["nees"]) / np.arange(1, len(d["t"]) + 1), color=c, label=name)
    pos, th = rp.rmse(d)
    summary.append(f"{name}: pos {pos:.3f} m, θ {th:.4f} rad, NEES {np.mean(d['nees']):.2f}")
axes[0].legend(fontsize=8)
nees_ax.axhline(3, color="k", ls="--")
nees_ax.set_ylabel("mean NEES")
nees_ax.legend(fontsize=8)
nees_ax.grid(alpha=0.3)
fig.suptitle("   |   ".join(summary))
print("\n".join(summary))
finish(fig, "out/06_ukf_vs_ekf.png")
