# SPDX-License-Identifier: LGPL-2.1-or-later
"""Set up the dock layout before BlueSky creates the main window."""

import sys

import FreeCAD as App

if sys.platform == "darwin" and App.ConfigGet("RunMode") == "Gui":
    import bluesky_appearance

    bluesky_appearance.prepare()
