#!/usr/bin/env python3
"""Attitude plots for one or more filters (same truth).

  python3 08_attitude/plot_attitude.py out/08_complementary.csv
  python3 08_attitude/plot_attitude.py out/08_complementary.csv out/08_mahony.csv out/08_madgwick.csv
"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

paths = [a for a in sys.argv[1:] if not a.startswith("--")] or ["out/08_complementary.csv"]
runs = [(os.path.basename(p).replace(".csv", ""), load_csv(p)) for p in paths]


def wrap(a):
    return (a + np.pi) % (2 * np.pi) - np.pi


fig, axes = plt.subplots(4, 2, figsize=(15, 11), sharex=True)
d0 = runs[0][1]
t = d0["t"]
for row, ang in enumerate(("roll", "pitch", "yaw")):
    a = axes[row, 0]
    a.plot(t, np.degrees(d0[f"{ang}_true"]), "k-", lw=2, label="truth")
    for name, d in runs:
        a.plot(t, np.degrees(d[f"{ang}_est"]), lw=1, label=name)
    if f"{ang}_acc" in d0:
        a.plot(t, np.degrees(d0[f"{ang}_acc"]), lw=0.4, alpha=0.4, label="accel only")
    if f"{ang}_gyro" in d0:
        a.plot(t, np.degrees(d0[f"{ang}_gyro"]), "--", lw=0.8, label="gyro only")
    a.set_ylabel(f"{ang} [deg]")
    a.legend(fontsize=7, ncol=2)
    e = axes[row, 1]
    for name, d in runs:
        err = np.degrees(wrap(d[f"{ang}_est"] - d[f"{ang}_true"]))
        e.plot(t, err, lw=0.8, label=f"{name} RMS {np.sqrt(np.mean(err**2)):.2f}°")
    e.set_ylabel(f"{ang} error [deg]")
    e.legend(fontsize=7)
for a in axes[:3].flat:
    a.axvspan(20, 24, color="red", alpha=0.08)  # linear-acceleration burst
a = axes[3, 0]
for name, d in runs:
    if np.any(d["bgx_est"] != 0):
        for c, col in zip("xyz", ("tab:blue", "tab:orange", "tab:green")):
            a.plot(t, d[f"bg{c}_est"], color=col, label=f"{name} b{c}")
a.axhline(0.02, color="tab:blue", ls=":")
a.axhline(-0.015, color="tab:orange", ls=":")
a.axhline(0.01, color="tab:green", ls=":")
a.set_ylabel("gyro bias est [rad/s]")
a.set_xlabel("t [s]")
a.legend(fontsize=7)
axes[3, 1].axis("off")
axes[3, 1].text(0.0, 0.5, "dotted = true gyro bias\nred band = linear-accel burst (accel lies)", fontsize=10)
for a in axes.flat:
    a.grid(alpha=0.3)
finish(fig, "out/08_attitude.png")
