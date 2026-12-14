#!/usr/bin/env python3
"""Generic CSV plotter for the filter exercises.

  python3 tools/plot.py out/03_kf.csv                 # plot every column vs the first
  python3 tools/plot.py out/03_kf.csv -y x_true z x_est
  python3 tools/plot.py out/03_kf.csv -y x_true x_est --band x_est sigma   # +/- 3 sigma band
  python3 tools/plot.py out/xy.csv -x x -y y --scatter                      # 2-D path / samples
  python3 tools/plot.py out/samples.csv --hist value                        # histogram

Columns whose name starts with 'z' (measurements) are drawn as dots.
Add --save to write a PNG next to the CSV instead of opening a window.
"""
import argparse
import csv
import os
import sys

import numpy as np
import matplotlib

if "--save" in sys.argv:
    matplotlib.use("Agg")
import matplotlib.pyplot as plt


def load(path):
    with open(path) as f:
        reader = csv.reader(f)
        header = next(reader)
        data = np.array([[float(v) for v in row] for row in reader if row])
    return {name: data[:, i] for i, name in enumerate(header)}, header


def main():
    p = argparse.ArgumentParser()
    p.add_argument("csv")
    p.add_argument("-x", help="x-axis column (default: first column)")
    p.add_argument("-y", nargs="+", help="columns to plot (default: all others)")
    p.add_argument("--band", nargs=2, metavar=("MEAN", "SIGMA"), help="shade MEAN +/- 3*SIGMA")
    p.add_argument("--scatter", action="store_true", help="draw all series as dots")
    p.add_argument("--hist", metavar="COL", help="histogram of one column")
    p.add_argument("--save", action="store_true", help="save PNG instead of showing")
    a = p.parse_args()

    cols, header = load(a.csv)
    fig, ax = plt.subplots(figsize=(10, 5))

    if a.hist:
        ax.hist(cols[a.hist], bins=60, density=True, alpha=0.7)
        ax.set_xlabel(a.hist)
        ax.set_ylabel("density")
    else:
        xname = a.x or header[0]
        ynames = a.y or [h for h in header if h != xname]
        x = cols[xname]
        if a.band:
            m, s = cols[a.band[0]], cols[a.band[1]]
            ax.fill_between(x, m - 3 * s, m + 3 * s, alpha=0.2, label=f"{a.band[0]} ±3σ")
        for name in ynames:
            if a.scatter or name.startswith("z"):
                ax.plot(x, cols[name], ".", markersize=3, label=name)
            else:
                ax.plot(x, cols[name], "-", label=name)
        ax.set_xlabel(xname)
        ax.legend()

    ax.set_title(os.path.basename(a.csv))
    ax.grid(alpha=0.3)
    fig.tight_layout()
    if a.save:
        png = os.path.splitext(a.csv)[0] + ".png"
        fig.savefig(png, dpi=120)
        print("saved", png)
    else:
        plt.show()


if __name__ == "__main__":
    main()
