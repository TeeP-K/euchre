import subprocess,sys
from PIL import Image
from concurrent.futures import ThreadPoolExecutor
F=['yaw','pitch','roll','lid','low','mouth','smile','brow','browy','gx','gy','ear','wide','wink']
def ren(w,N,AA,st=0,cr=0,suit=0,**k):
    b=subprocess.run(['./render',str(w),str(N),str(AA),str(st)]+[str(k.get(f,0)) for f in F]+[str(cr),str(suit)],capture_output=True,check=True).stdout
    return Image.frombytes('RGBA',(N,N),b)
if __name__=='__main__':
    P=[dict(smile=1,lid=.12),dict(smile=1,mouth=.9,low=.8,lid=.3,pitch=-.12,roll=.12,ear=1),dict(yaw=.5,smile=.5,gx=.8,lid=.1)]
    J=[(w,p) for p in P for w in range(3)]
    im=Image.new('RGB',(330*3,330*3),(24,98,94))
    with ThreadPoolExecutor(2) as e: R=list(e.map(lambda j:ren(j[0],330,2,**j[1]),J))
    for i,r in enumerate(R): im.paste(r,(i%3*330,i//3*330),r)
    im.save('/tmp/c.png')
