#!/usr/bin/env python3
"""EKF plots: trajectory with 3σ ellipses and landmarks, pose errors with ±3σ, NEES."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402
import robot2d_plot as rp  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

path = next((a for a in sys.argv[1:] if not a.startswith("--")), "out/05_ekf.csv")
d = load_csv(path)
lms = load_csv("out/landmarks.csv")

fig = plt.figure(figsize=(14, 8))
rp.plot_trajectory(fig.add_subplot(1, 2, 1), d, lms, label=os.path.basename(path))
axes = [fig.add_subplot(4, 2, i) for i in (2, 4, 6)]
rp.plot_errors(axes, d)
a = fig.add_subplot(4, 2, 8)
a.plot(d["t"], d["nees"], lw=0.5, alpha=0.6)
a.plot(d["t"], np.cumsum(d["nees"]) / np.arange(1, len(d["t"]) + 1), lw=2, label="running mean")
a.axhline(3, color="k", ls="--", label="expected 3")
a.set_ylabel("NEES")
a.set_xlabel("t [s]")
a.legend(fontsize=8)
a.grid(alpha=0.3)
pos, th = rp.rmse(d)
fig.suptitle(f"{os.path.basename(path)}  RMSE pos {pos:.3f} m, θ {th:.4f} rad")
finish(fig, os.path.splitext(path)[0] + ".png")
