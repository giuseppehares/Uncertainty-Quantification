#!/usr/bin/env python3
"""
Cross-platform Monte Carlo plotter.

This script can be:
- imported as a module (MonteCarloPlotter class)
- executed as a CLI tool: python plotter.py data.txt --dim 2 --has-status --has-values

Expected data file format (whitespace or comma separated):
- dim = 1:  x  [val]  [status]
- dim = 2:  x  y  [val]  [status]
- dim = 3:  x  y  z  [val]  [status]

Columns in [] are optional and controlled via flags:
--has-values, --has-status
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
from pathlib import Path
from typing import Optional, Sequence, Tuple

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.axes import Axes
from mpl_toolkits.mplot3d import Axes3D  # noqa: F401  # needed for 3D projection import side-effect


@dataclass
class MonteCarloPlotter:
    """High-level plotter for Monte Carlo samples in 1D/2D/3D."""
    dim: int

    def _split_columns(
        self,
        data: np.ndarray,
        has_values: bool,
        has_status: bool,
    ) -> Tuple[np.ndarray, Optional[np.ndarray], Optional[np.ndarray]]:
        """
        Split raw matrix into:
        - points: (N, dim)
        - values: (N,) or None
        - status: (N,) or None
        """
        if data.ndim != 2:
            raise ValueError("Data must be a 2D array [N, columns].")

        if data.shape[1] < self.dim:
            raise ValueError(f"Data has {data.shape[1]} columns but dim={self.dim}.")

        points = data[:, :self.dim]
        col_idx = self.dim

        values = None
        status = None

        if has_values:
            if col_idx >= data.shape[1]:
                raise ValueError("Flag --has-values set but no value column present.")
            values = data[:, col_idx]
            col_idx += 1

        if has_status:
            if col_idx >= data.shape[1]:
                raise ValueError("Flag --has-status set but no status column present.")
            status = data[:, col_idx].astype(int)

        return points, values, status

    def plot(
        self,
        data: np.ndarray,
        has_values: bool = False,
        has_status: bool = False,
        title: Optional[str] = None,
        show: bool = True,
        save_path: Optional[Path] = None,
    ) -> None:
        """
        Main dispatch: plots according to self.dim.

        Parameters
        ----------
        data : np.ndarray
            Raw data matrix.
        has_values : bool
            If True, there is a function value column.
        has_status : bool
            If True, there is a status column (0=out,1=in).
        title : str | None
            Optional plot title.
        show : bool
            If True, display the figure interactively.
        save_path : Path | None
            If provided, save the figure to this path.
        """
        points, values, status = self._split_columns(data, has_values, has_status)

        if self.dim == 1:
            fig, ax = plt.subplots()
            self._plot_1d(ax, points[:, 0], status)
        elif self.dim == 2:
            fig, ax = plt.subplots()
            self._plot_2d(ax, points[:, 0], points[:, 1], status)
        elif self.dim == 3:
            fig = plt.figure()
            ax = fig.add_subplot(111, projection="3d")
            self._plot_3d(ax, points[:, 0], points[:, 1], points[:, 2], values)
        else:
            raise ValueError("Only dim=1,2,3 are supported.")

        if title:
            plt.title(title)

        if save_path is not None:
            save_path = Path(save_path)
            save_path.parent.mkdir(parents=True, exist_ok=True)
            plt.savefig(save_path, bbox_inches="tight")

        if show:
            plt.show()
        else:
            plt.close()

    # ---------- Internal plotting helpers ----------

    @staticmethod
    def _plot_1d(ax: Axes, x: np.ndarray, status: Optional[np.ndarray]) -> None:
        """
        Plot 1D points on a line y=0, splitting by status if provided.
        """
        ax.set_xlabel("X")
        ax.set_yticks([])
        ax.set_ylim(-1, 1)

        y = np.zeros_like(x)

        if status is None:
            ax.scatter(x, y, s=10)
        else:
            mask_out = status == 0
            mask_in = status == 1

            if np.any(mask_out):
                ax.scatter(x[mask_out], y[mask_out], s=10, label="Out")
            if np.any(mask_in):
                ax.scatter(x[mask_in], y[mask_in], s=10, label="In")

            ax.legend()

    @staticmethod
    def _plot_2d(
        ax: Axes,
        x: np.ndarray,
        y: np.ndarray,
        status: Optional[np.ndarray],
    ) -> None:
        """
        Plot 2D points, splitting by status if provided.
        """
        ax.set_xlabel("X")
        ax.set_ylabel("Y")
        ax.set_aspect("equal", adjustable="box")

        if status is None:
            ax.scatter(x, y, s=10)
        else:
            mask_out = status == 0
            mask_in = status == 1

            if np.any(mask_out):
                ax.scatter(x[mask_out], y[mask_out], s=10, label="Out")
            if np.any(mask_in):
                ax.scatter(x[mask_in], y[mask_in], s=10, label="In")

            ax.legend()

    @staticmethod
    def _plot_3d(
        ax: Axes,
        x: np.ndarray,
        y: np.ndarray,
        z: np.ndarray,
        values: Optional[np.ndarray],
    ) -> None:
        """
        Plot 3D points. If 'values' is provided, use it as color (like gnuplot palette).
        """
        ax.set_xlabel("X")
        ax.set_ylabel("Y")
        ax.set_zlabel("Z")

        if values is not None:
            sc = ax.scatter(x, y, z, c=values, s=10)
            cbar = plt.colorbar(sc, ax=ax, pad=0.1)
            cbar.set_label("f(x)")
        else:
            ax.scatter(x, y, z, s=10)

        # Try to keep axes scales comparable
        max_range = max(
            x.max() - x.min(),
            y.max() - y.min(),
            z.max() - z.min(),
        )
        if max_range > 0:
            mid_x = 0.5 * (x.max() + x.min())
            mid_y = 0.5 * (y.max() + y.min())
            mid_z = 0.5 * (z.max() + z.min())

            ax.set_xlim(mid_x - max_range / 2, mid_x + max_range / 2)
            ax.set_ylim(mid_y - max_range / 2, mid_y + max_range / 2)
            ax.set_zlim(mid_z - max_range / 2, mid_z + max_range / 2)


# ---------- CLI interface ----------

def _load_data(path: Path) -> np.ndarray:
    """
    Load data from a text file using numpy.
    Supports whitespace or comma separated values.
    """
    path = Path(path)
    if not path.exists():
        raise FileNotFoundError(path)

    try:
        # First try whitespace-separated
        return np.loadtxt(path)
    except ValueError:
        # Fallback to comma-separated
        return np.loadtxt(path, delimiter=",")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Cross-platform Monte Carlo plotter (1D/2D/3D)."
    )
    parser.add_argument(
        "datafile",
        type=Path,
        help="Path to data file (txt/csv).",
    )
    parser.add_argument(
        "--dim",
        type=int,
        required=True,
        choices=[1, 2, 3],
        help="Geometric dimension of the points.",
    )
    parser.add_argument(
        "--has-values",
        action="store_true",
        help="Data file includes a column with function values.",
    )
    parser.add_argument(
        "--has-status",
        action="store_true",
        help="Data file includes a column with status (0=out,1=in).",
    )
    parser.add_argument(
        "--no-show",
        action="store_true",
        help="Do not open an interactive window (useful on headless machines).",
    )
    parser.add_argument(
        "--save",
        type=Path,
        default=None,
        help="Optional path where to save the figure (e.g. plot.png).",
    )
    parser.add_argument(
        "--title",
        type=str,
        default=None,
        help="Optional plot title.",
    )

    args = parser.parse_args()

    data = _load_data(args.datafile)
    plotter = MonteCarloPlotter(dim=args.dim)
    plotter.plot(
        data=data,
        has_values=args.has_values,
        has_status=args.has_status,
        title=args.title,
        show=not args.no_show,
        save_path=args.save,
    )


if __name__ == "__main__":
    main()