"""Draws the playing-card royalty: python3 cards.py  ->  cards.webp
Four columns (spades, hearts, diamonds, clubs); rows are jack, queen, king, then the same three celebrating."""
from t import *
N=256
CALM={11:dict(smile=1,yaw=.16,gx=.35,roll=.06,browy=.5,lid=.12),12:dict(smile=.8,yaw=-.12,gx=-.1,lid=.22,browy=.2),13:dict(smile=.5,yaw=-.08,lid=.16,brow=-.25)}
JOY={11:dict(smile=1,mouth=.7,wink=1,roll=.12,browy=.7,ear=1),12:dict(smile=1,mouth=.6,low=1,roll=-.09,pitch=-.05,browy=.7,ear=1),13:dict(smile=1,mouth=.95,low=1,pitch=-.09,browy=.8,ear=1)}
WHO={11:(3,3,3,3),12:(2,1,1,2),13:(0,0,0,0)}
J=[(x,y+3*h,WHO[r][x],r,(JOY if h else CALM)[r]) for h in(0,1) for y,r in enumerate((11,12,13)) for x in range(4)]
with ThreadPoolExecutor(4) as e: R=list(e.map(lambda j:ren(j[2],N,4,st=6,cr=j[3],suit=j[0],**j[4]),J))
im=Image.new('RGBA',(N*4,N*6))
for j,q in zip(J,R): im.paste(q,(j[0]*N,j[1]*N))
im.save('cards.webp',quality=78,method=6)
