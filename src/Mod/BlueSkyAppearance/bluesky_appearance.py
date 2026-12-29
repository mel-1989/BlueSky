# SPDX-License-Identifier: LGPL-2.1-or-later
"""Select the Open Sky pack on startup and follow the native Qt appearance signal."""

from pathlib import Path
from xml.etree import ElementTree

import FreeCAD as App

LIGHT = "Open Sky"
DARK = "Open Sky Dusk"
WINDOW = "BaseApp/Preferences/MainWindow"
THEME = (WINDOW, "Theme")
LEGACY = ("", "FreeCAD Light", "FreeCAD Dark")
_installed = False


def _group(path):
    return App.ParamGet("User parameter:" + path)


def _settings(pack):
    root = Path(App.getResourceDir()) / "Gui" / "PreferencePacks" / pack
    xml = ElementTree.parse(root / (pack + ".cfg"))
    values = {}

    def visit(node, path):
        for child in node:
            name = child.attrib["Name"]
            if child.tag == "FCParamGroup":
                visit(child, path + "/" + name)
            elif child.tag == "FCText":
                values[path, name] = ("String", child.text or "")
            else:
                kind = {"FCUInt": "Unsigned", "FCInt": "Int", "FCBool": "Bool"}[child.tag]
                value = int(child.attrib["Value"])
                values[path, name] = (kind, bool(value) if kind == "Bool" else value)

    visit(xml.find("./FCParamGroup[@Name='Root']/FCParamGroup[@Name='BaseApp']"), "BaseApp")
    if values.get(THEME) != ("String", pack):
        raise ValueError("Invalid BlueSky pack: " + pack)
    return values


def _sync(target, *, startup=False):
    window = _group(WINDOW)
    current = window.GetString("Theme", "")
    if not window.GetBool("FollowOpenSky", True):
        return
    # A manual switch to another theme takes precedence after initial migration.
    if current not in (LIGHT, DARK):
        if not startup or current not in LEGACY or window.GetBool("OpenSkyInitialized", False):
            return
        if not current and window.GetString("StyleSheet", ""):
            return
    if current != target:
        new = _settings(target)
        old = _settings(current) if current in (LIGHT, DARK) else {}
        # Both packs include the dock geometry. On a mode change update only
        # palette differences, leaving the user's layout and overrides intact.
        for (path, name), (kind, value) in new.items():
            key = (path, name)
            if key == THEME:
                continue
            group = _group(path)
            if old:
                if old.get(key) == (kind, value):
                    continue
                if key in old and getattr(group, "Get" + kind)(name, old[key][1]) != old[key][1]:
                    continue
            getattr(group, "Set" + kind)(name, value)
        # This parameter triggers BlueSky's stylesheet, icon and 3D view refresh.
        window.SetString("Theme", target)
    window.SetBool("OpenSkyInitialized", True)


def prepare():
    # Replacing ComboView after a command-line document has loaded can delete
    # its populated tree. Establish the layout before any widgets are created.
    if App.ConfigGet("ExeName") != "BlueSky":
        return
    current = _group(WINDOW).GetString("Theme", "")
    if current in LEGACY:
        try:
            _sync(DARK if current == "FreeCAD Dark" else LIGHT, startup=True)
        except Exception as error:
            App.Console.PrintWarning("BlueSky appearance: " + str(error) + "\n")


def _apply(scheme):
    from PySide import QtCore

    try:
        _sync(DARK if scheme == QtCore.Qt.ColorScheme.Dark else LIGHT)
    except Exception as error:
        App.Console.PrintWarning("BlueSky appearance: " + str(error) + "\n")


def install():
    from PySide import QtGui

    global _installed
    if _installed or App.ConfigGet("ExeName") != "BlueSky":
        return
    hints = QtGui.QGuiApplication.styleHints()
    _apply(hints.colorScheme())
    hints.colorSchemeChanged.connect(_apply)
    _installed = True
