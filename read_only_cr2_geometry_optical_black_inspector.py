"""Read-only inspector for Canon EOS 5D Mark II, 5D Mark III and related DIGIC models (.CR2) raw sensor geometry.

Prints uncropped vs. active sensor dimensions and estimates Optical Black (OB)
border black-level statistics without modifying any file or hardware.
"""

import sys
import numpy as np
import rawpy


def inspect_cr2(path: str) -> None:
    with rawpy.imread(path) as raw:
        full = raw.raw_image
        visible = raw.raw_image_visible
        h_full, w_full = full.shape
        h_vis, w_vis = visible.shape

        ob_top_rows = raw.sizes.top_margin
        ob_left_cols = raw.sizes.left_margin

        print(f"File:               {path}")
        print(f"Uncropped (SDRAM):  {w_full} x {h_full} px")
        print(f"Active area:        {w_vis} x {h_vis} px")
        print(f"OB_top margin:      {ob_top_rows} rows")
        print(f"OB_left margin:     {ob_left_cols} cols")

        if ob_left_cols > 0:
            ob_left = full[ob_top_rows:ob_top_rows + h_vis, :ob_left_cols]
            print(f"OB_left mean ADU:   {np.mean(ob_left):.2f} (std {np.std(ob_left):.2f})")

        if ob_top_rows > 0:
            ob_top = full[:ob_top_rows, :]
            print(f"OB_top mean ADU:    {np.mean(ob_top):.2f} (std {np.std(ob_top):.2f})")

        print(f"Active mean ADU:    {np.mean(visible):.2f} (min {np.min(visible)}, max {np.max(visible)})")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python read_only_cr2_geometry_optical_black_inspector.py <sample_5d2.CR2>")
        sys.exit(1)
    inspect_cr2(sys.argv[1])
