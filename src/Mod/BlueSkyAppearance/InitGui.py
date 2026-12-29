# SPDX-License-Identifier: LGPL-2.1-or-later
"""Use the two bundled Open Sky palettes as one adaptive macOS theme."""

import sys

if sys.platform == "darwin":
    import bluesky_appearance

    bluesky_appearance.install()
