"""Pack the prepared transparent 320×320 PNGs into an opaque RGB565 atlas for LVGL."""
from pathlib import Path
import struct

from PIL import Image


def main():
    folder = Path(__file__).resolve().parents[1] / "assets" / "characters"
    tiles = bytearray()
    for name in ("chiikawa", "hachiware", "momonga", "usagi"):
        with Image.open(folder / f"{name}.png") as original:
            image = original.convert("RGBA")
        if image.size != (320, 320):
            raise ValueError(f"{name}.png must be 320×320")
        background = Image.new("RGBA", image.size, "black")
        background.alpha_composite(image)
        pixels = background.convert("RGB").tobytes()
        for offset in range(0, len(pixels), 3):
            r, g, b = pixels[offset:offset + 3]
            tiles.extend(struct.pack("<H", (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)))
    (folder / "portraits.rgb565").write_bytes(tiles)


if __name__ == "__main__":
    main()
