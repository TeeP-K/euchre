from t import *
B=dict(smile=.55)
F20=[B,dict(B,roll=.05,yaw=.07),dict(B,lid=.55),dict(B,lid=1),dict(B,mouth=.25),dict(B,mouth=.6),dict(B,mouth=1,browy=.4),
 dict(B,yaw=-.55,gx=-.6),dict(B,yaw=-.28,gx=-.5),dict(B,yaw=.28,gx=.5),dict(B,yaw=.55,gx=.6),dict(B,pitch=.12,gy=-.5,lid=.12),dict(B,pitch=.22,gy=-.8,lid=.25),
 dict(smile=1,mouth=.35,low=.4,roll=.05,browy=.4),dict(smile=1,mouth=.9,low=1,pitch=-.13,roll=.12,ear=1,browy=.8),dict(smile=1,mouth=.8,low=1,pitch=-.10,roll=-.12,ear=1,browy=.8),
 dict(smile=-.7,brow=-1.1,lid=.32,pitch=.14,gy=-.4,ear=-1.2,browy=.2),dict(smile=.1,mouth=.55,wide=1,browy=1.3,ear=1.2,pitch=-.06),dict(smile=.3,yaw=.18,gx=.5,gy=.8,roll=-.10,browy=.6),dict(smile=1,mouth=.35,wink=1,roll=.11,browy=.3)]
def sheet(w,N,AA):
    with ThreadPoolExecutor(2) as e: R=list(e.map(lambda k:ren(w,N,AA,**k),F20))
    im=Image.new('RGBA',(N*5,N*4))
    for i,r in enumerate(R): im.paste(r,(i%5*N,i//5*N))
    return im
if __name__=='__main__':
    import sys
    if sys.argv[1]=='p':
        im=Image.new('RGB',(1000,2400),(24,98,94))
        for w in range(3): q=sheet(w,200,1);im.paste(q,(0,800*w),q)
        im.save('/tmp/c.png')
    else:
        for w,n in enumerate(['bruno','ruby','olive']):
            q=sheet(w,224,4);q.save(n+'.png');q.save(n+'.webp',quality=80,method=6)
