#!/usr/bin/env python3
"""Histogram filter plots: belief heat-map over time with the true cell, plus snapshots."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

d = load_csv("out/01_histogram.csv")
doors = load_csv("out/01_doors.csv")
bcols = sorted([c for c in d if c.startswith("b") and c[1:].isdigit()], key=lambda c: int(c[1:]))
B = np.stack([d[c] for c in bcols], axis=1)  # steps x N
k, n = d["k"], B.shape[1]

fig = plt.figure(figsize=(13, 7))
ax = fig.add_subplot(2, 1, 1)
ax.imshow(B.T, aspect="auto", origin="lower", cmap="viridis", extent=[k[0] - 0.5, k[-1] + 0.5, -0.5, n - 0.5])
ax.plot(k, d["true_cell"], "r.", ms=6, label="true cell")
for c in np.where(doors["door"] > 0)[0]:
    ax.axhline(c, color="w", lw=0.4, alpha=0.5)
ax.set_xlabel("step k")
ax.set_ylabel("cell")
ax.set_title("Belief over time (white lines = doors)")
ax.legend(loc="upper left")

snaps = [0, 1, 3, 8, len(k) - 1]
for i, s in enumerate(snaps):
    a = fig.add_subplot(2, len(snaps), len(snaps) + i + 1)
    a.bar(np.arange(n), B[s], width=1.0)
    a.bar(np.arange(n), doors["door"] * B[s].max() * 0.15, width=1.0, color="orange", alpha=0.6)
    a.axvline(d["true_cell"][s], color="r", lw=1)
    a.set_title(f"k={int(k[s])}")
    a.set_yticks([])
finish(fig, "out/01_histogram.png")
