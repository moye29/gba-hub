from PIL import Image
import base64
b=open('screens.raw','rb').read()
out=Image.new('RGB',(524,396),'#c4ccc9')
for i in range(4):
    a=Image.frombytes('RGB',(256,192),b[i*98304:(i+1)*98304],'raw','BGR;15')
    blue,green,red=a.split()
    out.paste(Image.merge('RGB',(red,green,blue)),(268*(i//2),204*(i%2)))
out.resize((1048,792),Image.Resampling.NEAREST).save('Preview.png')
out.save('small.png')
print('UIPNG='+base64.b64encode(open('small.png','rb').read()).decode())


b=open('borders.raw','rb').read()
assert len(b)==13*98304
out=Image.new('RGB',(524,7*204-12),'#c4ccc9')
for i in range(13):
    a=Image.frombytes('RGB',(256,192),b[i*98304:(i+1)*98304],'raw','BGR;15')
    blue,green,red=a.split()
    out.paste(Image.merge('RGB',(red,green,blue)),(268*(i%2),204*(i//2)))
out.save('Borders.png')
