#!/usr/bin/env python3
"""Information filter plots: single-sensor IF (should equal the KF) vs 3-sensor fusion."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

one = load_csv("out/04_if.csv")
fused = load_csv("out/04_if_fused.csv")
kf = load_csv("out/03_kf_cv_eigen.csv") if os.path.exists("out/03_kf_cv_eigen.csv") else None

fig, axes = plt.subplots(2, 2, figsize=(13, 8))
t = one["t"]
a = axes[0, 0]
a.plot(one["px_true"], one["py_true"], "k-", label="truth")
a.plot(one["px_est"], one["py_est"], label="IF, 1 sensor")
a.plot(fused["px_est"], fused["py_est"], label="IF, 3 sensors fused")
a.set_aspect("equal")
a.legend()
a.set_title("Path")

a = axes[0, 1]
a.plot(t, np.sqrt(one["var_px"]), label="σ_px 1 sensor")
a.plot(t, np.sqrt(fused["var_px"]), label="σ_px 3 sensors")
a.set_title("Position std: information adds")
a.legend()

a = axes[1, 0]
for d, name in ((one, "1 sensor"), (fused, "3 sensors")):
    e = d["px_est"] - d["px_true"]
    a.plot(t, e, lw=0.8, label=f"{name}  RMSE {np.sqrt(np.mean(e**2)):.3f}")
a.set_title("px error")
a.legend()

a = axes[1, 1]
if kf is not None:
    n = min(len(kf["t"]), len(t))
    a.semilogy(t[:n], np.abs(one["px_est"][:n] - kf["px_est"][:n]) + 1e-18)
    a.set_title("|IF − KF| on px (should be ~1e-12)")
else:
    a.text(0.5, 0.5, "run ./build/03_kf_kf_cv_eigen to compare", ha="center", transform=a.transAxes)
for a in axes.flat:
    a.grid(alpha=0.3)
finish(fig, "out/04_if.png")
