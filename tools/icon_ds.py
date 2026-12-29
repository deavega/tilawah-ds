"""Ikon 32x32 untuk Nintendo DS: pastel, 15 warna, tanpa piksel transparan."""
import cairocffi as C, icons, math
from PIL import Image
k = 16; s = C.ImageSurface(C.FORMAT_RGB24, 32 * k, 32 * k); c = C.Context(s); c.scale(k, k)
hx = lambda h: [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
c.set_source_rgb(*hx('D8EEE4')); c.paint()                                   # mint pastel
c.set_source_rgb(*hx('98CDB9')); icons.star8(c, 16, 16, 15.4); c.set_fill_rule(C.FILL_RULE_WINDING); c.fill()
def page(sg, dy=0):
    X = lambda x: 16 + sg * x
    c.move_to(X(0), 12 + dy); c.curve_to(X(2.5), 9.9 + dy, X(6), 9.5 + dy, X(9), 10.3 + dy); c.line_to(X(9), 21 + dy); c.curve_to(X(6), 20.2 + dy, X(2.5), 20.6 + dy, X(0), 22.7 + dy); c.close_path()
c.set_source_rgb(*hx('4F9883'))
for g in (1, -1): page(g, 1.5); c.fill()
c.set_source_rgb(*hx('FFFDF6'))
for g in (1, -1): page(g); c.fill()
c.set_source_rgb(*hx('8DBDAC')); c.set_line_width(.7); c.move_to(16, 12.2); c.line_to(16, 22.4); c.stroke()
c.set_source_rgb(*hx('F0B96B')); c.move_to(20, 9.6); c.line_to(23, 9.8); c.line_to(23, 16.4); c.line_to(21.5, 15); c.line_to(20, 16.2); c.close_path(); c.fill()   # pita penanda
s.write_to_png('/tmp/ic.png'); im = Image.open('/tmp/ic.png').convert('RGB').resize((32, 32), Image.LANCZOS)

base = ['D8EEE4', '98CDB9', '4F9883', 'FFFDF6', 'F0B96B']; mix = lambda a, b, t: tuple(round((x * (1 - t) + y * t) * 255) for x, y in zip(hx(a), hx(b)))
B = base; pal = [mix(x, x, 0) for x in B] + [mix(B[0], B[1], .35), mix(B[0], B[1], .7), mix(B[1], B[3], .3), mix(B[1], B[3], .6), mix(B[3], B[1], .15), mix(B[1], B[2], .5), mix(B[2], B[3], .5), mix(B[3], B[4], .5), mix(B[1], B[4], .5), mix(B[0], B[3], .5)]
near = lambda p: min(range(15), key=lambda i: sum((a - b) ** 2 for a, b in zip(p, pal[i]))) + 1
o = Image.new('P', (32, 32)); o.putpalette(list(pal[0]) + [v for q in pal for v in q] + [0] * 720)
for y in range(32):
    for x in range(32): o.putpixel((x, y), near(im.getpixel((x, y))))
o.save('../icon.gif', optimize=False)      # indeks 0 = transparan di DS, sengaja tidak dipakai
