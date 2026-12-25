import json, pathlib, urllib.request, zipfile, io
from PIL import Image, ImageFont, ImageDraw
from fontTools.ttLib import TTFont
P=pathlib.Path
repo='TakWolf/fusion-pixel-font'
tag='2026.11.10'
def get(url):
    return urllib.request.urlopen(url, timeout=45).read()
release=json.loads(get(f'https://api.github.com/repos/{repo}/releases/tags/{tag}'))
names=[a for a in release['assets'] if '12px-monospaced-ttf' in a['name'] and 'hinted' not in a['name']]
assert names,[a['name'] for a in release['assets']][:20]
asset=names[0]
print(asset['name'])
data=get(asset['browser_download_url'])
import hashlib
digest=hashlib.sha256(data).hexdigest()
assert digest=='2d13900c20b57a01c00eea13b1f050a96a3392d1db7fbf2b1b6b8aee59ca7859'
if asset.get('digest'): assert 'sha256:'+digest==asset['digest']
z=zipfile.ZipFile(io.BytesIO(data))
font=z.read(next(n for n in z.namelist() if 'zh_hans' in n and n.endswith('.ttf')))
license_text=get(f'https://raw.githubusercontent.com/{repo}/{tag}/LICENSE-OFL')
P('LICENSE-OFL.txt').write_bytes(license_text)
cmap=TTFont(io.BytesIO(font)).getBestCmap()
f=ImageFont.truetype(io.BytesIO(font),12)
chars=set(''.join(chr(c) for c in range(33,127)))
for path in ['source/main.c','source/ui.h']:
    chars.update(c for c in P(path).read_text(encoding='utf-8-sig') if ord(c)>127)
with open('source/font.h','w') as out:
    print('static const struct { unsigned code; unsigned short rows[14]; } glyphs[]={',file=out)
    for c in sorted(chars):
        assert ord(c) in cmap,c
        im=Image.new('1',(12,14))
        ImageDraw.Draw(im).text((0,11),c,fill=1,font=f,anchor='ls')
        assert im.getbbox(),c
        rows=[sum((1<<x) for x in range(12) if im.getpixel((x,y))) for y in range(14)]
        print('{%d,{%s}},'%(ord(c),','.join(map(str,rows))),file=out)
    print('};',file=out)

