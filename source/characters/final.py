import sys
st=int(sys.argv.pop(1));sys.argv=['x']
from sheet import *
import t
for w,n in enumerate(['bruno','ruby','olive','remy']):
    with ThreadPoolExecutor(2) as e: R=list(e.map(lambda k:t.ren(w,224,4,st=st,**k),F20))
    im=Image.new('RGBA',(1120,896))
    for i,q in enumerate(R): im.paste(q,(i%5*224,i//5*224))
    im.save(f'{n}.webp',quality=80,method=6)
