"""根据完整的 OLEYA 源图生成应用与安装器的标识资源。"""

import argparse
import io
from pathlib import Path
from xml.etree import ElementTree

from PIL import Image


ICONS = Path(__file__).resolve().parents[1] / "resources" / "icons"
APP_NAMES = ("PrusaSlicer", "PrusaSlicer-gcodeviewer")
PNG_SIZES = (32, 128, 192)
ICO_SIZES = (16, 24, 32, 48, 64, 128, 256)
ICNS_SIZES = (32, 64, 128, 256, 512, 1024)
DOCUMENT_ICONS = ("stl.icns", "gcode.icns", "bgcode.icns")
SPLASH_IMAGES = ("splashscreen.jpg", "splashscreen-gcodepreview.jpg")
SPLASH_SIZE = 600
INSTALLER_CANVASES = {"header.bmp": (150, 57), "wizard.bmp": (164, 314)}
SVG_BACKGROUND = '<rect x="{0}" y="{1}" width="{2}" height="{3}" fill="#FFFFFF" />'


def encode(image, file_format, **options):
    with io.BytesIO() as output:
        image.save(output, format=file_format, **options)
        return output.getvalue()


def centered(image, size):
    background = Image.new("RGBA", size, "white")
    x = (background.width - image.width) // 2
    y = (background.height - image.height) // 2
    background.alpha_composite(image, (x, y))
    return background


def scale_canvas(image, size):
    # 方形目标以整幅源图缩放，透明边距也参与缩放。
    return image.resize((size, size), Image.Resampling.LANCZOS)


def svg_with_background(source):
    # 保留原始路径、变换、填充规则和视图范围，仅在标识下方加白底。
    document = source.read_text(encoding="utf-8")
    root = ElementTree.fromstring(document)
    view_box = root.attrib["viewBox"].split()
    if len(view_box) != 4 or float(view_box[2]) != float(view_box[3]):
        raise ValueError("矢量源图的画布必须为正方形")
    root_start = document.index("<svg")
    root_end = document.index(">", root_start) + 1
    background = SVG_BACKGROUND.format(*view_box)
    return (document[:root_end] + "\n  " + background + document[root_end:]).encode("utf-8")


def app_art(source):
    transparent = {size: scale_canvas(source, size) for size in {*PNG_SIZES, 154, SPLASH_SIZE}}
    png = {
        size: encode(centered(canvas, canvas.size), "PNG")
        for size, canvas in transparent.items()
        if size != SPLASH_SIZE
    }
    icon_sizes = sorted(set(ICO_SIZES) | set(ICNS_SIZES))
    icons = {size: centered(scale_canvas(source, size), (size, size)) for size in icon_sizes}
    ico = encode(
        icons[max(ICO_SIZES)],
        "ICO",
        sizes=[(size, size) for size in ICO_SIZES],
        append_images=[icons[size] for size in ICO_SIZES[:-1]],
    )
    icns = encode(icons[max(ICNS_SIZES)], "ICNS", append_images=[icons[size] for size in ICNS_SIZES])
    svg = svg_with_background(ICONS / "OLEYA.svg")

    for name in APP_NAMES:
        yield ICONS / f"{name}.svg", svg
        yield ICONS / f"{name}.ico", ico
        for size in PNG_SIZES:
            yield ICONS / f"{name}_{size}px.png", png[size]
        yield ICONS / f"{name}-mac_128px.png", png[128]

    yield ICONS / "PrusaSlicer.png", png[154]
    yield ICONS / "PrusaSlicer_192px_transparent.png", encode(transparent[192], "PNG")
    for name in ("PrusaSlicer.icns", *DOCUMENT_ICONS):
        yield ICONS / name, icns

    splash = centered(transparent[SPLASH_SIZE], (SPLASH_SIZE, SPLASH_SIZE)).convert("RGB")
    splash_bytes = encode(splash, "JPEG", quality=96, subsampling=0)
    for name in SPLASH_IMAGES:
        yield ICONS / name, splash_bytes


def installer_art(source, directory):
    for name, size in INSTALLER_CANVASES.items():
        logo = scale_canvas(source, min(size))
        yield directory / name, encode(centered(logo, size).convert("RGB"), "BMP")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="对比项目中的派生资源")
    parser.add_argument("--installer-art", type=Path, help="仅处理安装器页面位图")
    args = parser.parse_args()

    with Image.open(ICONS / "OLEYA.png") as image:
        source = image.convert("RGBA")
    if source.width != source.height:
        parser.error("位图源图的画布必须为正方形")

    assets = installer_art(source, args.installer_art) if args.installer_art else app_art(source)
    mismatches = []
    for path, payload in assets:
        if args.check:
            if not path.is_file() or path.read_bytes() != payload:
                mismatches.append(str(path))
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(payload)

    if mismatches:
        parser.exit(1, "派生资源与 OLEYA 源图不符\n" + "\n".join(mismatches) + "\n")


if __name__ == "__main__":
    main()
