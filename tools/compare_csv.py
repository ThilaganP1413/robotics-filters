#!/usr/bin/env python3
"""Compare two filter outputs column by column.

  python3 tools/compare_csv.py out/03_kf_cv_own.csv out/03_kf_cv_eigen.csv
  python3 tools/compare_csv.py out/03_kf_cv_eigen.csv out/04_if.csv --cols px_est py_est

Prints the max |a - b| for each shared column. Used for the "must match" checks:
own Matrix vs Eigen KF, IF vs KF, EKF-on-linear vs KF, UKF-on-linear vs KF.
"""
import argparse
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from csvio import load_csv  # noqa: E402


def main():
    p = argparse.ArgumentParser()
    p.add_argument("a")
    p.add_argument("b")
    p.add_argument("--cols", nargs="+", help="only these columns")
    p.add_argument("--tol", type=float, default=1e-9)
    args = p.parse_args()

    A, B = load_csv(args.a), load_csv(args.b)
    cols = args.cols or [c for c in A if c in B]
    worst = 0.0
    for c in cols:
        n = min(len(A[c]), len(B[c]))
        d = float(np.max(np.abs(A[c][:n] - B[c][:n]))) if n else 0.0
        worst = max(worst, d)
        print(f"{c:>14s}  max|diff| = {d:.3e}  {'OK' if d <= args.tol else 'DIFFERENT'}")
    print(f"\nworst = {worst:.3e}  ->  {'MATCH' if worst <= args.tol else 'NO MATCH'} (tol {args.tol:g})")


if __name__ == "__main__":
    main()
