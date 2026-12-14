"""Shared CSV loader for all plot scripts (numpy only, no pandas)."""
import csv
import os
import sys

import numpy as np


def load_csv(path):
    """Return {column_name: numpy array}. Exits with a hint if the file is missing."""
    if not os.path.exists(path):
        sys.exit(f"{path} not found - run the C++ program first (from the repo root).")
    with open(path) as f:
        reader = csv.reader(f)
        header = next(reader)
        rows = [[float(v) for v in row] for row in reader if row]
    data = np.array(rows) if rows else np.zeros((0, len(header)))
    return {name: data[:, i] for i, name in enumerate(header)}


def finish(fig, save_path=None):
    """Show the figure, or save it if --save was given on the command line."""
    import matplotlib.pyplot as plt
    fig.tight_layout()
    if "--save" in sys.argv and save_path:
        fig.savefig(save_path, dpi=120)
        print("saved", save_path)
    else:
        plt.show()


def setup_backend():
    """Call before importing pyplot so --save works without a display."""
    if "--save" in sys.argv:
        import matplotlib
        matplotlib.use("Agg")
