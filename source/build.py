"""Builds the playable page: python3 source/build.py  ->  index.html"""
import base64,os
H=os.path.dirname(os.path.abspath(__file__));b=lambda f:base64.b64encode(open(os.path.join(H,f),'rb').read()).decode()
s=open(os.path.join(H,'game/src.html')).read()
for k,f in {'VOX':'audio/voices.mp3','S1':'characters/ruby.webp','S2':'characters/bruno.webp','S3':'characters/olive.webp','S4':'characters/remy.webp','CARDS':'characters/cards.webp','FELT':'characters/felt.webp'}.items():
    assert s.count('%'+k+'%')==1;s=s.replace('%'+k+'%',b(f))
open(os.path.join(H,'..','index.html'),'w').write(s)
