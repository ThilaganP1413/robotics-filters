#!/usr/bin/env python3
"""Low-pass / alpha-beta plots: position, velocity, and error per filter."""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from csvio import finish, load_csv, setup_backend  # noqa: E402

setup_backend()
import matplotlib.pyplot as plt  # noqa: E402

d = load_csv("out/02_lpf.csv")
t = d["t"]
fig, (a1, a2, a3) = plt.subplots(3, 1, figsize=(12, 9), sharex=True)
a1.plot(t, d["z"], ".", ms=2, color="gray", label="z (measured)")
a1.plot(t, d["x_true"], "k-", lw=2, label="truth")
for c in ("ema", "rc", "ab_x", "abg_x"):
    a1.plot(t, d[c], lw=1.2, label=c)
a1.set_ylabel("position")
a1.legend(ncol=3, fontsize=8)

a2.plot(t, d["v_true"], "k-", lw=2, label="truth")
a2.plot(t, d["ab_v"], label="ab_v")
a2.plot(t, d["abg_v"], label="abg_v")
a2.set_ylabel("velocity")
a2.legend(fontsize=8)

for c in ("ema", "rc", "ab_x", "abg_x"):
    e = d[c] - d["x_true"]
    a3.plot(t, e, lw=1, label=f"{c}  RMSE={np.sqrt(np.mean(e**2)):.3f}")
a3.axhline(0, color="k", lw=0.5)
a3.set_ylabel("error")
a3.set_xlabel("t [s]")
a3.legend(fontsize=8)
for a, x0 in ((a1, 2), (a1, 5), (a1, 10)):
    a.axvline(x0, color="gray", lw=0.5, ls=":")
for a in (a1, a2, a3):
    a.grid(alpha=0.3)
finish(fig, "out/02_lpf.png")
