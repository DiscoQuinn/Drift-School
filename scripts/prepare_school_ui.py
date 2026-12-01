"""Create a neutral, original steering-wheel application icon; no external assets."""
from pathlib import Path
import struct,zlib,sys

def narrow_fonts(root):
    font = Path(root)/"src/libs/tgfclient/guifont.cpp"
    source = font.read_text(encoding="latin-1")
    import re
    # Narrow glyph geometry and measured advance together. Leave UVs and height alone.
    source, count = re.subn(r'Char->dx\s*\*\s*size', r'Char->dx * size * .84f', source)
    if count != 4:
        raise RuntimeError(f"Expected four glyph width operations, found {count}")
    font.write_text(source, encoding="latin-1")

def prepare(root):
    narrow_fonts(root)
    size=64;rows=[]
    for y in range(size):
        row=bytearray([0])
        for x in range(size):
            dx=x-31.5;dy=y-31.5;radius=(dx*dx+dy*dy)**.5
            mark=(20<=radius<=24) or (radius<21 and ((abs(dx)<2 and dy>0) or (abs(dy+4)<2)))
            row.extend((220,230,235,255) if mark else (18,26,35,255))
        rows.append(row)
    def chunk(kind,data):return struct.pack('!I',len(data))+kind+data+struct.pack('!I',zlib.crc32(kind+data)&0xffffffff)
    png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('!2I5B',size,size,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(b''.join(rows)))+chunk(b'IEND',b'')
    ico=struct.pack('<3H',0,1,1)+struct.pack('<4B2H2I',size,size,0,0,1,32,len(png),22)+png
    path=Path(root)/'data/data/icons/icon.ico';path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(ico)
    # SDL window icon is BMP, separately from the executable resource ICO.
    pixels=bytearray()
    for y in reversed(range(32)):
        for x in range(32):
            dx=x-15.5;dy=y-15.5;radius=(dx*dx+dy*dy)**.5
            mark=(10<=radius<=12) or (radius<10 and ((abs(dx)<1 and dy>0) or abs(dy+2)<1))
            pixels.extend((235,230,220) if mark else (35,26,18))
    bmp=b'BM'+struct.pack('<IHHI',54+len(pixels),0,0,54)+struct.pack('<IiiHHIIiiII',40,32,32,1,24,0,len(pixels),0,0,0,0)+pixels
    for relative in ['data/data/icons/icon.bmp','speed-dreams-data/data/data/icons/icon.bmp']:
        target=Path(root)/relative;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(bmp)
    print('Original neutral Drift School icon prepared; licenses/credits untouched.')
if __name__=='__main__':prepare(sys.argv[1])
