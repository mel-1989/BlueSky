# SPDX-License-Identifier: LGPL-2.1-or-later
# Makes BlueSky's sky-gradient icon files from one SVG. Run from the source tree root.
import sys, os, re, subprocess, io
os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
from PySide6 import QtCore, QtGui, QtSvg
from PIL import Image
app = QtGui.QGuiApplication([])
OUT = sys.argv[1]
TOP, MID, LOW = "#1b6fe0", "#56adf4", "#a9d8fa"

def tile(x, y, s, gid="sky"):
    r = s * 0.225
    return (f'<linearGradient id="{gid}" x1="0" y1="{y}" x2="0" y2="{y+s}" gradientUnits="userSpaceOnUse">'
            f'<stop offset="0" stop-color="{TOP}"/><stop offset="0.55" stop-color="{MID}"/><stop offset="1" stop-color="{LOW}"/></linearGradient>',
            f'<rect x="{x}" y="{y}" width="{s}" height="{s}" rx="{r:.2f}" ry="{r:.2f}" fill="url(#{gid})"/>')

d, r = tile(2, 2, 44)
SVG = ('<?xml version="1.0" encoding="UTF-8" standalone="no"?>\n'
       '<!-- SPDX-License-Identifier: LGPL-2.1-or-later -->\n'
       '<svg width="48" height="48" viewBox="0 0 48 48" version="1.1" id="svg1" xmlns="http://www.w3.org/2000/svg">'
       f'<title id="title11">BlueSky</title><defs id="defs1">{d}</defs>{r}</svg>\n')
open("src/Gui/Icons/freecad.svg", "w").write(SVG)

def render(svg, w, h=None):
    h = h or w
    img = QtGui.QImage(w, h, QtGui.QImage.Format_ARGB32); img.fill(0)
    p = QtGui.QPainter(img); p.setRenderHint(QtGui.QPainter.Antialiasing)
    QtSvg.QSvgRenderer(QtCore.QByteArray(svg.encode())).render(p, QtCore.QRectF(0, 0, w, h)); p.end()
    ba = QtCore.QByteArray(); buf = QtCore.QBuffer(ba); buf.open(QtCore.QIODevice.WriteOnly); img.save(buf, "PNG")
    return Image.open(io.BytesIO(bytes(ba))).convert("RGBA")

for n in (16, 32, 48, 64):
    render(SVG, n).save(f"src/Gui/Icons/freecad-icon-{n}.png")
sizes = [256, 128, 64, 48, 32, 24, 16]
ims = [render(SVG, n) for n in sizes]
for ico in ("src/Main/icon.ico", "package/WindowsInstaller/icons/FreeCAD.ico"):
    ims[0].save(ico, format="ICO", sizes=[(n, n) for n in sizes], append_images=ims[1:])
ims[1].save("package/WindowsInstaller/icons/FreeCAD-clean.ico", format="ICO", sizes=[(128, 128)])
render(SVG, 128).save("package/WindowsInstaller/icons/FreeCAD-icon.bmp")
render(SVG, 57).save("package/WindowsInstaller/icons/FreeCAD-icon-57px-height.bmp")

# installer header: white, tile at the right
hd = Image.new("RGBA", (150, 57), "white"); hd.alpha_composite(render(SVG, 45), (99, 6))
hd.convert("RGB").save("package/WindowsInstaller/graphics/header.bmp")

# installer side banner: sky from top to bottom, wordmark low
splash = open("src/Gui/Icons/freecadsplash.svg").read()
word = re.search(r'id="logo-wordmark"\s+class="logo-wordmark"\s+d="([^"]*)"', splash).group(1)
BW, BH = 164, 314
ban = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {BW} {BH}"><defs>'
       f'<linearGradient id="g" x1="0" y1="0" x2="0" y2="{BH}" gradientUnits="userSpaceOnUse">'
       f'<stop offset="0" stop-color="{TOP}"/><stop offset="0.6" stop-color="{MID}"/><stop offset="1" stop-color="{LOW}"/></linearGradient></defs>'
       f'<rect width="{BW}" height="{BH}" fill="url(#g)"/>'
       f'<g transform="translate(20,96) scale(0.552) translate(-164.2,-132.6)"><path fill="#ffffff" d="{word}"/></g></svg>')
open(OUT + "/banner.svg", "w").write(ban)
render(ban, BW * 4, BH * 4).resize((BW, BH), Image.LANCZOS).convert("RGB").save("package/WindowsInstaller/graphics/banner.bmp")
open("package/WindowsInstaller/graphics/banner.svg", "w").write(ban + "\n")

# Mac app icon: tile inset as macOS icons are
iset = OUT + "/freecad.iconset"; os.makedirs(iset, exist_ok=True)
d2, r2 = tile(100, 100, 824)
mac = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1024 1024"><defs>{d2}</defs>{r2}</svg>'
for n in (16, 32, 128, 256, 512):
    render(mac, n).save(f"{iset}/icon_{n}x{n}.png"); render(mac, 2 * n).save(f"{iset}/icon_{n}x{n}@2x.png")
subprocess.check_call(["iconutil", "-c", "icns", iset, "-o", "package/bundle/osx/resources/freecad.icns"])

# splash: the tile takes the F's place
td, tr_ = tile(86, 78, 64, "sky-tile")
s2 = re.sub(r'\s*<path\s+id="icon-(blue|light-red|dark-red|cutout)"[^>]*/>', '', splash)
assert s2 != splash and 'icon-blue"' not in s2.replace('.icon-blue', '')
s2 = s2.replace('  <path\n     id="border"', f'  {tr_}\n  <path\n     id="border"', 1).replace('</defs>', td + '\n  </defs>', 1)
assert 'sky-tile' in s2
open("src/Gui/Icons/freecadsplash.svg", "w").write(s2)
render(s2, 960, 440).save(OUT + "/splash.png")

sheet = Image.new("RGBA", (1100, 360), (120, 120, 120, 255)); x = 10
for im in [render(SVG, 256), render(SVG, 64), render(SVG, 32), render(SVG, 16), Image.open("package/WindowsInstaller/graphics/banner.bmp").convert("RGBA"), hd, render(mac, 256)]:
    sheet.alpha_composite(im, (x, 10)); x += im.width + 14
dark = Image.new("RGBA", (300, 80), (30, 30, 30, 255)); white = Image.new("RGBA", (300, 80), "white")
for i, n in enumerate((48, 32, 24, 16)):
    dark.alpha_composite(render(SVG, n), (10 + i * 60, 10)); white.alpha_composite(render(SVG, n), (10 + i * 60, 10))
sheet.alpha_composite(dark, (10, 275)); sheet.alpha_composite(white, (320, 275))
sheet.save(OUT + "/new_sheet.png")
