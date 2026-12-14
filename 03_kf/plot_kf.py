#!/usr/bin/env python3
"""Kalman filter plots.

  python3 03_kf/plot_kf.py out/03_kf_1d.csv          # 1-D: estimate + 3σ band, gain K
  python3 03_kf/plot_kf.py out/03_kf_cv_eigen.csv    # CV: path, errors ±3σ, NEES / NIS
  (also works for out/03_kf_cv_own.csv and out/04_if.csv)
"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

path = next((a for a in sys.argv[1:] if not a.startswith("--")), "out/03_kf_cv_eigen.csv")
d = load_csv(path)
t = d["t"]

if "x_est" in d:  # ---------------- 1-D
    fig, (a1, a2, a3) = plt.subplots(3, 1, figsize=(11, 9), sharex=True)
    a1.plot(t, d["z"], ".", color="gray", label="z")
    a1.plot(t, d["x_true"], "k-", label="truth")
    a1.plot(t, d["x_est"], "-", label="estimate")
    a1.set_ylabel("position")
    a1.legend()
    e, s = d["x_est"] - d["x_true"], d["sigma"]
    a2.plot(t, e, label="error")
    a2.fill_between(t, -3 * s, 3 * s, alpha=0.2, label="±3σ")
    a2.set_ylim(-4 * s[-1] - 1, 4 * s[-1] + 1)
    a2.set_ylabel("error")
    a2.legend()
    a2.set_title(f"outside 3σ: {np.mean(np.abs(e) > 3 * s) * 100:.1f}% (expect ~0.3%)")
    a3.plot(t, d["K"], "o-", ms=3)
    a3.set_ylabel("Kalman gain K")
    a3.set_xlabel("step")
    for a in (a1, a2, a3):
        a.grid(alpha=0.3)
else:  # ------------------------------ 2-D constant velocity
    fig = plt.figure(figsize=(14, 9))
    ax = fig.add_subplot(2, 3, (1, 4))
    ax.plot(d["zx"], d["zy"], ".", ms=3, color="gray", label="z")
    ax.plot(d["px_true"], d["py_true"], "k-", label="truth")
    ax.plot(d["px_est"], d["py_est"], "-", label="estimate")
    ax.set_aspect("equal")
    ax.legend()
    ax.set_title(os.path.basename(path))
    for i, (name, var) in enumerate((("px", "var_px"), ("vx", "var_vx"), ("py", "var_py"), ("vy", "var_vy"))):
        a = fig.add_subplot(4, 3, [2, 3, 5, 6][i])
        e = d[f"{name}_est"] - d[f"{name}_true"]
        s = 3 * np.sqrt(np.clip(d[var], 0, None))
        a.plot(t, e, lw=1)
        a.plot(t, s, "r--", lw=0.8)
        a.plot(t, -s, "r--", lw=0.8)
        a.set_ylabel(f"{name} err")
        a.grid(alpha=0.3)
    a = fig.add_subplot(2, 3, 5)
    a.plot(t, d["nees"], lw=0.6, alpha=0.6, label="NEES")
    a.plot(t, np.cumsum(d["nees"]) / np.arange(1, len(t) + 1), lw=2, label="running mean")
    a.axhline(4, color="k", ls="--", label="expected = 4")
    a.set_title("NEES (state dim 4)")
    a.legend(fontsize=8)
    a.grid(alpha=0.3)
    a = fig.add_subplot(2, 3, 6)
    a.plot(t, d["nis"], lw=0.6, alpha=0.6, label="NIS")
    a.plot(t, np.cumsum(d["nis"]) / np.arange(1, len(t) + 1), lw=2, label="running mean")
    a.axhline(2, color="k", ls="--", label="expected = 2")
    a.set_title("NIS (meas dim 2)")
    a.legend(fontsize=8)
    a.grid(alpha=0.3)
finish(fig, os.path.splitext(path)[0] + ".png")
