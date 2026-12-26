// signed-distance renderer for the four animal characters, in everyday clothes or as playing-card royalty
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
typedef struct{float x,y,z;}V;typedef struct{float d;V c;float g;}H; // g: gloss
#define S static inline
S V v(float x,float y,float z){V r={x,y,z};return r;}
S V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}S V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
S V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}S V mm(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
S float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}S float len(V a){return sqrtf(dot(a,a));}S V nrm(V a){return mul(a,1/len(a));}
S float cl(float a,float b,float c){return a<b?b:a>c?c:a;}S float mixf(float a,float b,float t){return a+(b-a)*t;}
S V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}S float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
S V rx(V p,float a){float c=cosf(a),s=sinf(a);return v(p.x,c*p.y-s*p.z,s*p.y+c*p.z);}
S V ry(V p,float a){float c=cosf(a),s=sinf(a);return v(c*p.x+s*p.z,p.y,-s*p.x+c*p.z);}
S V rz(V p,float a){float c=cosf(a),s=sinf(a);return v(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}
S float ell(V p,V r){V q=v(p.x/r.x,p.y/r.y,p.z/r.z),w=v(q.x/r.x,q.y/r.y,q.z/r.z);float k0=len(q),k1=len(w);return k1<1e-6?-r.x:k0*(k0-1)/k1;}
S float rcone(V p,V a,V b,float r1,float r2){V ba=sub(b,a),pa=sub(p,a);float h=cl(dot(pa,ba)/dot(ba,ba),0,1);return len(sub(pa,mul(ba,h)))-mixf(r1,r2,h);}
S float torz(V p,float R,float r){float q=sqrtf(p.x*p.x+p.y*p.y)-R;return sqrtf(q*q+p.z*p.z)-r;}
S float tory(V p,float R,float r){float q=sqrtf(p.x*p.x+p.z*p.z)-R;return sqrtf(q*q+p.y*p.y)-r;}
S H un(H a,H b){return a.d<b.d?a:b;}
S H su(H a,H b,float k){float h=cl(.5f+.5f*(b.d-a.d)/k,0,1);H r;r.d=mixf(b.d,a.d,h)-k*h*(1-h);r.c=mix(b.c,a.c,h);r.g=mixf(b.g,a.g,h);return r;}
S H mk(float d,V c,float g){H h={d,c,g};return h;}
S float hsh(int x,int y,int z){unsigned n=x*73856093u^y*19349663u^z*83492791u;n=(n<<13)^n;n=n*(n*n*15731u+789221u)+1376312589u;return (n&0xffff)/65535.f;}
S float noi(V p){int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);float f=p.x-x,g=p.y-y,h=p.z-z;f=f*f*(3-2*f);g=g*g*(3-2*g);h=h*h*(3-2*h);
 return mixf(mixf(mixf(hsh(x,y,z),hsh(x+1,y,z),f),mixf(hsh(x,y+1,z),hsh(x+1,y+1,z),f),g),mixf(mixf(hsh(x,y,z+1),hsh(x+1,y,z+1),f),mixf(hsh(x,y+1,z+1),hsh(x+1,y+1,z+1),f),g),h);}
typedef struct{float yaw,pitch,roll,lid,low,mouth,smile,brow,browy,gx,gy,ear,wide,wink;}P;
static P K;static int who,ST,CR,SUIT; // CR: 0 everyday clothes, 11 jack, 12 queen, 13 king
#define RGB(h) v(powf(((h>>16)&255)/255.f,2.2f),powf(((h>>8)&255)/255.f,2.2f),powf((h&255)/255.f,2.2f))
static V C1,C2,C3,C4,C5,C6,DK,WH,IR,GO;
static V RB,RB2;static const unsigned RC[4]={0x26398c,0xa80d2c,0xc9661a,0x135f43};
static void pal(){DK=RGB(0x1d1518);WH=RGB(0xfffaf2);GO=RGB(0xdc9c34);
 if(who==0){C1=RGB(0x8a5230);C2=RGB(0xe9c39a);C3=RGB(0x232b45);C4=RGB(0xc98a63);C5=RGB(0x4a2917);IR=RGB(0x5a3216);}
 if(who==1){C1=RGB(0xe8692a);C2=RGB(0xfff0dc);C3=RGB(0xb3122f);C4=RGB(0xf0a58c);C5=RGB(0x3a1c1a);IR=RGB(0x3f8a4a);}
 if(who==3){C1=RGB(0x8b8f98);C2=RGB(0xf4efe8);C3=RGB(0x2f5d45);C4=RGB(0xd9a79a);C5=RGB(0x2b2730);IR=RGB(0x6b4a26);}
 if(who==2){C1=RGB(0x8f7bb0);C2=RGB(0xf6ead9);C3=RGB(0x523c7c);C4=RGB(0xb8a5d2);C5=RGB(0x47356a);IR=RGB(0xe39a1c);}
 RB=RGB(RC[SUIT]);RB2=mul(RB,.45f);if(CR)C3=RB;}
S H eye(V p,float sx,V c,float R,V lidc,float tilt){ // eyeball with lids
 V q=sub(p,c);float w=K.wide,r=R*(1+.12f*w);float d=len(q)-r;if(d>.25f)return mk(d,WH,1);
 V g=nrm(v(K.gx*.5f-sx*.10f,K.gy*.45f,1));V n=nrm(q);float a=acosf(cl(dot(n,g),-1,1));
 V co=WH;float ir=.80f-.10f*w,pu=.46f-.10f*w;if(who==2){ir=.92f;pu=.50f;}
 co=mix(mul(IR,.35f),co,ss(ir-.05f,ir+.03f,a));if(a<ir)co=mix(mix(mul(IR,1.5f),IR,ss(pu,ir,a)),co,ss(ir-.16f,ir-.02f,a));co=mix(RGB(0x0b0709),co,ss(pu-.05f,pu+.03f,a));
 H h=mk(d,co,1);
 float L=K.lid;if(K.wink>0&&sx>0)L=1;
 float ang=mixf(1.15f,-.62f,L);V t=rz(q,sx*tilt);float pl=-(t.y*cosf(ang)-t.z*sinf(ang)); // upper lid
 float up=fmaxf(len(q)-r*1.09f,pl);if(L<-.5f)up=9;h=su(h,mk(up,mix(lidc,DK,L>.85f&&fabsf(pl)<.022f?.8f:0),0),.012f);
 if(K.low>.95f){float arc=t.y-(r*.30f-t.x*t.x*1.9f/r);h=un(h,mk(len(q)-r*1.09f,mix(who==3?C2:DK,lidc,q.z>0?ss(.018f,.036f,fabsf(arc)+(fabsf(t.x)>r*.78f?1:0)):1),0));}
 else if(K.low>0){float a2=mixf(-1.2f,.25f,K.low);float p2=(t.y*cosf(a2)-t.z*sinf(a2));h=su(h,mk(fmaxf(len(q)-r*1.09f,p2),mix(lidc,DK,K.low>.7f&&fabsf(p2)<.022f?.8f:0),0),.012f);}
 return h;}
S float ringd(V p,float R,float fl,float th,float lo,float hi){float q=sqrtf(p.x*p.x+p.z*p.z)-(R+fl*p.y);return fmaxf(fabsf(q)-th,fmaxf(lo-p.y,p.y-hi));}
S H hat(V p,H h){
 if(CR==13||CR==12){int k=CR==13;float R=k?.47f:.37f;V q=rx(sub(p,k?v(0,.80f,.10f):v(0,who==2?.80f:.74f,.10f)),.10f);if(len(sub(q,v(0,.3f,0)))>1.25f)return un(h,mk(len(sub(q,v(0,.3f,0)))-1.0f,GO,.9f));
  int n=k?8:9;float a=atan2f(q.x,q.z),st=6.28318f/n,id=roundf(a/st),f=fabsf(a/st-id)*2;float hi=k?.17f+.40f*powf(1-f,1.25f):.10f+(.24f+.20f*fmaxf(0,cosf(a)))*powf(1-f,1.6f);
  H c=mk(ringd(q,R,.20f,.032f,-.02f,hi)*.55f,GO,.9f);c=un(c,mk(tory(sub(q,v(0,0,0)),R,.050f),GO,.9f));c=un(c,mk(tory(sub(q,v(0,.15f,0)),R+.03f,.034f),GO,.9f));
  c=un(c,mk(ell(sub(q,v(0,.10f,0)),v(R*.98f,k?.36f:.20f,R*.98f)),RB,.12f));
  float top=k?.60f:.38f+.20f*fmaxf(0,cosf(id*st)),rr=R+.20f*top;V b=v(sinf(id*st)*rr,top,cosf(id*st)*rr);c=un(c,mk(len(sub(q,b))-(k?.068f:.052f),k?GO:RGB(0xfdf3ea),k?.9f:.8f));
  float a2=a-st*.0f;float i2=roundf(a2/st)*st;V j=v(sinf(i2)*(R+.055f),.075f,cosf(i2)*(R+.055f));c=un(c,mk(len(sub(q,j))-.050f,((int)roundf(a/st)&1)?RGB(0xe8f4ff):mul(RB,1.7f),1));
  return un(h,c);}
 if(CR==11){V q=rz(sub(p,v(.03f,.74f,.04f)),.16f);H c=mk(ell(sub(q,v(.05f,.13f,-.03f)),v(.70f,.27f,.62f)),mul(RB,1.0f),.10f);float an=atan2f(q.x,q.z);c.d-=.016f*sinf(an*14)*ss(.05f,.3f,sqrtf(q.x*q.x+q.z*q.z));
  c=su(c,mk(tory(v(q.x,q.y*1.0f,q.z*1.06f),.55f,.075f),GO,.9f),.01f);
  // plume
  V a=v(-.42f,.12f,.42f);float best=9,tt=0;V pr=a;for(int i=1;i<=7;i++){float t=i/7.f;V b=v(-.42f-.62f*sinf(t*1.9f),.12f+.92f*t-.10f*t*t,.42f-.55f*t);V ba=sub(b,pr),pa=sub(q,pr);float u=cl(dot(pa,ba)/dot(ba,ba),0,1);V e=sub(pa,mul(ba,u));float tm=(i-1+u)/7;float wd=.035f+.17f*sinf(powf(tm,.7f)*3.0f);float d=sqrtf(e.x*e.x+e.y*e.y+e.z*e.z*5)-wd;if(d<best){best=d;tt=len(e)/wd;}pr=b;}
  float bar=.5f+.5f*sinf(q.y*60+q.x*40);c=un(c,mk(best*.45f,mul(mix(RGB(0xfff6e2),RGB(0xf0c98a),.35f*bar*ss(.1f,.8f,tt)+(tt<.14f?.6f:0)),1),.06f));
  c=un(c,mk(len(sub(q,v(-.40f,.06f,.45f)))-.10f,mul(RB,1.7f),1));c=un(c,mk(torz(rx(ry(sub(q,v(-.40f,.06f,.47f)),.7f),0),.10f,.028f),GO,.9f));
  return un(h,c);}
 return h;}
S H headf0(V p);
S H headf(V p){H h=headf0(p);return CR&&p.y>.2f?hat(p,h):h;}
S H headf0(V p){
 float ax=fabsf(p.x),sx=p.x<0?-1:1;V m=v(ax,p.y,p.z);H h;float fz=1;
 if(who==0){
  h=mk(ell(p,v(1.02f,.93f,.90f)),C1,0);h=su(h,mk(ell(sub(m,v(.5f,-.32f,.25f)),v(.52f,.42f,.5f)),C1,0),.2f);
  V e=rz(sub(m,v(.74f,.72f+.05f*K.ear,-.05f)),.1f*K.ear);float o=ell(e,v(.33f,.33f,.2f));o=fmaxf(o,-(ell(sub(e,v(-.02f,-.02f,.2f)),v(.2f,.2f,.14f))));
  V ec=mix(C4,C1,ss(.17f,.23f,sqrtf(e.x*e.x+e.y*e.y)));if(e.z<0)ec=C1;h=su(h,mk(o,ec,0),.09f);
  V mp=sub(p,v(0,-.30f,.70f));float mu=ell(mp,v(.45f,.34f,.40f));
  H mh=mk(mu,C2,0);h=su(h,mh,.07f);
  V bp=rz(sub(m,v(.37f,.44f+.07f*K.browy,.80f)),-K.brow*.5f);h=su(h,mk(ell(bp,v(.15f,.05f,.07f)),C5,0),.03f);
 }else if(who==1){
  h=mk(ell(p,v(.98f,.84f,.82f)),C1,0);
  h=su(h,mk(rcone(m,v(.5f,-.22f,.25f),v(1.0f,-.42f,.02f),.38f,.05f),C2,0),.14f);
  V a=v(.52f,.55f,-.02f),b=v(.80f+.05f*(1-K.ear),1.28f+.09f*K.ear,-.06f);V e=m;e.z*=1.7f;float o=rcone(e,a,b,.34f,.045f)*.62f;
  float in=rcone(v(m.x,m.y,m.z*1.2f),v(.54f,.58f,.24f),v(.75f,1.08f,.09f),.17f,.03f);o=fmaxf(o,-in);V ec=mix(C1,C5,ss(.92f,1.04f,m.y));ec=mix(ec,C4,1-ss(.0f,.05f,in));h=su(h,mk(o,ec,0),.08f);
  float mz=rcone(v(p.x*.95f,p.y*1.05f,p.z),v(0,-.26f,.52f),v(0,-.29f,1.10f),.38f,.13f);
  float cut=ss(-.21f,-.15f,p.y+.30f*ax-.10f*ax*ax);h=su(h,mk(mz,mix(C2,C1,cut),0),.10f);
  float ck=ss(-.12f,-.26f,p.y-.35f*ax+.12f);if(p.z>0)h.c=mix(h.c,C2,ck*(1-ss(.9f,1.1f,p.y+1)));
  V bp=rz(sub(m,v(.36f,.42f+.08f*K.browy,.70f)),-K.brow*.5f-.18f);h=su(h,mk(ell(bp,v(.14f,.035f,.06f)),C5,0),.03f);
 }else if(who==3){
  h=mk(ell(p,v(1.0f,.86f,.84f)),C1,0);h=su(h,mk(rcone(m,v(.55f,-.24f,.22f),v(.96f,-.34f,.05f),.40f,.12f),mix(C1,C2,.75f),0),.16f);
  V e=rz(sub(m,v(.68f,.72f+.06f*K.ear,-.04f)),.25f+.12f*K.ear);float o=ell(e,v(.27f,.36f,.17f));o=fmaxf(o,-ell(sub(e,v(-.02f,-.03f,.18f)),v(.16f,.24f,.13f)));float rr=sqrtf(e.x*e.x*1.7f+e.y*e.y);V ec2=mix(C5,C2,ss(.24f,.33f,rr));if(e.z<0)ec2=C1;h=su(h,mk(o,ec2,0),.09f);
  float mz=rcone(v(p.x*.9f,p.y*1.02f,p.z),v(0,-.27f,.52f),v(0,-.30f,1.06f),.38f,.15f);h=su(h,mk(mz,C2,0),.10f);
  if(p.z>0){float mx=(m.x-.42f)/.44f,my=(m.y-.07f+.22f*(m.x-.38f))/.25f;float q=sqrtf(mx*mx+my*my);h.c=mix(C5,h.c,ss(.88f,1.06f,q));float bx=(m.x-.42f)/.40f,by=(m.y-.36f+.30f*(m.x-.38f)*(m.x-.38f)+.12f*(m.x-.38f))/.13f;if(q>.95f)h.c=mix(C2,h.c,ss(.7f,1.25f,sqrtf(bx*bx+by*by)));if(p.y>.0f&&p.y<.62f){float sw=.085f*(1-ss(.25f,.62f,p.y));h.c=mix(C5,h.c,ss(sw*.6f,sw+.012f,m.x));}}
  V bp=rz(sub(m,v(.36f,.40f+.08f*K.browy,.72f)),-K.brow*.5f);h=su(h,mk(ell(bp,v(.14f,.035f,.06f)),C5,0),.03f);
 }else{
  h=mk(ell(p,v(1.0f,.92f,.84f)),C1,0);
  h=su(h,mk(rcone(m,v(.60f,.62f,.05f),v(.98f-.05f*K.ear,1.18f+.1f*K.ear,-.05f),.24f,.03f),mix(C1,C5,ss(.75f,1.05f,m.y)),0),.18f);
  V f=rz(sub(m,v(.37f,.02f,.53f)),0);float fr=sqrtf(f.x*f.x+f.y*f.y);V fc=mix(C2,mul(C4,1.05f),ss(.36f,.47f,fr));float ry2=.5f+.5f*sinf(atan2f(f.y,f.x)*26);fc=mix(fc,C4,ry2*.28f*ss(.2f,.36f,fr));
  h=su(h,mk(ell(f,v(.49f,.50f,.33f)),fc,0),.07f);
  h=su(h,mk(rcone(m,v(.10f,.47f+.06f*K.browy-.10f*K.brow,.76f),v(.62f,.55f+.10f*K.browy+.12f*K.brow,.58f),.035f,.07f),C5,0),.06f);
 }
 if(ST==6&&h.d<.1f&&h.g<.05f){ // sleek fur combed back from the nose
  V q=sub(p,v(0,-.25f,.95f));float a=atan2f(q.y,q.x),l=len(q);float st=noi(v(a*26+noi(mul(p,5))*3,l*5.5f,p.z*4))*.55f+noi(v(a*58+noi(mul(p,7))*3,l*10,p.z*7))*.45f;
  h.d-=(st-.5f)*.017f;h.c=mul(h.c,.66f+.68f*st);float ey=len(sub(m,who==0?v(.36f,.13f,.80f):v(.38f,.10f,.70f)));if(who<2)h.c=mul(h.c,mixf(.62f,1,ss(.17f,.36f,ey)));h.c=mul(h.c,mixf(.80f,1.06f,ss(-.7f,.6f,p.y)));
  if(who==2){float ry3=p.y*6+ax*1.5f,rw=floorf(ry3),fx=p.x*6+(((int)rw)&1?.5f:0);fx=fx-floorf(fx)-.5f;float k=ss(0,.22f,(ry3-rw)-fx*fx*2.2f);if(len(sub(m,v(.37f,.02f,.62f)))>.52f)h.c=mul(h.c,.80f+.24f*k);}}
 // fibres
 if(ST==0&&h.d<.12f){float n=noi(v(p.x*26,p.y*11,p.z*22))*.6f+noi(v(p.x*55,p.y*24,p.z*45))*.4f;h.d-=(n-.5f)*.028f;h.c=mul(h.c,.80f+.42f*n);}
 // mouth
 if(who!=2){float my=who?-.50f:-.52f,mz=who?.80f:.98f;float mo=K.mouth;
  if(mo>.02f){V q=sub(p,v(0,my-.02f-.05f*mo,mz+.02f));float w=(who?.15f:.19f)*(1+.25f*K.smile),hh=.03f+.15f*mo;float c=ell(v(q.x,q.y-hh*.35f,q.z),v(w,hh*1.35f,.26f));c=fmaxf(c,q.y-hh*.42f-2.2f*K.smile*ax*ax);
   if(c<.05f){float ins=-c;if(ins>h.d){h.d=ins;h.c=mix(RGB(0x5a1420),RGB(0x24070c),ss(.0f,.18f,-q.z));h.g=.2f;}
   h=un(h,mk(ell(sub(q,v(0,-hh*.70f,-.15f)),v(w*.66f,hh*.42f,.17f)),RGB(0xe0626c),.4f));}}
  else if(p.z>.45f){float a=ax,yy=(who?-.485f:-.50f)+K.smile*(2.3f*a*a)-(K.smile>0?0:0)-(who?.0f:.0f);float ln=fabsf(p.y-yy)/sqrtf(1+18*a*a*K.smile*K.smile);float lim=who?.20f:.21f;if(a<lim)h.c=mix(DK,h.c,ss(.010f,.026f,ln));}
  if(who==0&&ax<.02f&&p.y<-.2f&&p.y>-.5f&&p.z>.6f)h.c=mix(DK,h.c,ss(.006f,.02f,ax));
  V np=who?v(0,-.235f,1.20f):v(0,-.13f,1.06f);h=un(h,mk(ell(sub(p,np),who?v(.105f,.08f,.08f):v(.165f,.115f,.10f)),RGB(0x20161a),1));
 }else{
  float mo=K.mouth;h=un(h,mk(rcone(p,v(0,-.10f,.86f),v(0,-.36f,1.02f),.125f,.03f),GO,.6f));
  V lo=v(0,-.30f-.21f*mo,.86f);if(mo>.02f){h=un(h,mk(ell(sub(p,v(0,-.28f-.10f*mo,.84f)),v(.095f,.07f+.10f*mo,.09f)),RGB(0x6a1a26),.3f));}
  h=un(h,mk(ell(sub(p,lo),v(.10f,.045f,.12f)),mul(GO,.72f),.5f));}
 V ec=who==0?v(sx*.36f,.13f,.745f):(who==1||who==3)?v(sx*.38f,.10f,.63f):v(sx*.37f,.04f,.70f);
 float R=who==2?.245f:.185f;if(ST==6)R*=who==2?.94f:.93f;h=un(h,eye(p,sx,ec,R,who==2?C4:who==3?C5:C1,who==1?.28f:-.05f-.2f*K.brow));
 if(who==1||who==2){float L=(K.low>.95f)?.75f:K.lid;if(K.wink>0&&sx>0)L=1;float el=mixf(.62f,-.35f,L),RR=R*(1+.12f*K.wide)*1.08f;for(int i=0;i<3;i++){float a=.55f+.30f*i;V d0=nrm(v(sx*sinf(a),el*(1-.12f*i)+.05f,cosf(a)*.95f));V b=add(ec,mul(d0,RR));V tip=add(b,mul(nrm(v(sx*(.55f+.32f*i),.62f-.20f*i-.75f*L,.45f)),R*.55f));h=un(h,mk(rcone(p,b,tip,.021f,.007f),RGB(0x1a0d12),.2f));}}
 if(who==1){V fl=v(p.x+.60f,p.y-.62f,p.z-.42f);fl=ry(fl,.5f);float a=atan2f(fl.y,fl.x),rr=len(v(fl.x,fl.y,0));if(!CR&&len(fl)<.5f){float pet=ell(fl,v(.17f+.045f*cosf(a*5),.17f+.045f*cosf(a*5),.07f));h=un(h,mk(pet,mix(RGB(0xf2c14e),RGB(0xd81f45),ss(.04f,.07f,rr)),.12f));h=un(h,mk(len(sub(fl,v(0,0,.05f)))-.055f,GO,.6f));}
  h=un(h,mk(len(sub(m,v(.87f,-.56f,.16f)))-.055f,GO,.9f));}
 if(who==2){V g=sub(m,v(.37f,.04f,.90f));h=un(h,mk(torz(g,.335f,.028f),GO,.9f));h=un(h,mk(rcone(m,v(0,.12f,.98f),v(.06f,.09f,.97f),.025f,.025f),GO,.9f));}
 return h;}
S H robe(V p){
 float ax=fabsf(p.x),y=p.y;V sh=RGB(0xfaf6ee);int fr=p.z>-.1f;H b=mk(ell(sub(p,v(0,-1.95f,-.12f)),v(1.42f,1.12f,.80f)),RB,.10f);
 if(CR==13){ // velvet robe, ermine cape, gold chain
  if(fr&&ax<.26f){b.c=mix(GO,RGB(0xfff0c4),ss(.4f,.6f,.5f+.5f*sinf(y*26)*sinf(p.x*26)));b.g=.35f;}else if(fr&&ax<.33f){b.c=GO;b.g=.9f;b.d-=.03f;}
  V q=rx(sub(p,v(0,-1.10f,-.04f)),-.22f);float R=sqrtf(q.x*q.x+q.z*q.z);float e=fmaxf(len(v(R-.62f,(q.y+.45f*(R-.62f))*1.9f,0))-.36f,-9);e=e*.6f-.02f*(noi(mul(p,9))-.5f);
  float an=atan2f(q.x,q.z);float row=floorf(R*4.2f),ph=an*9/6.28318f*2+(((int)row)&1?.5f:0);float fx=ph-floorf(ph)-.5f,fy=R*4.2f-row-.5f;float sp=ss(.10f,.16f,sqrtf(fx*fx*1.6f+fy*fy*.35f));V ec=mix(RGB(0x1d1518),sh,R>.55f?sp:1);b=un(b,mk(e,ec,.03f));
  for(int i=-3;i<=3;i++){float t=i*.24f;b=un(b,mk(len(sub(p,v(t,-1.80f+.9f*t*t,.74f-.25f*t*t)))-.066f,GO,.9f));}
  b=un(b,mk(ell(sub(p,v(0,-1.98f,.78f)),v(.17f,.17f,.06f)),GO,.9f));b=un(b,mk(ell(sub(p,v(0,-1.98f,.83f)),v(.10f,.10f,.05f)),mul(RB,1.7f),1));}
 else{ // doublet with slashed sleeves and a ruff
  float s=.5f+.5f*sinf(ax*24+y*2);if(ax>.62f){b.c=mix(RB,GO,ss(.55f,.8f,s));b.d-=.03f*s;b.g=.2f;}else{b.c=mul(RB,.85f);if(fr&&ax<.03f)b.c=RB2;if(fr&&ax>.55f){b.c=GO;b.g=.8f;}}
  for(int i=0;i<4;i++)b=un(b,mk(len(sub(p,v(0,-1.42f-.21f*i,.60f+.05f*i)))-.05f,GO,.9f));
  V q=rx(sub(p,v(0,-1.02f,-.02f)),-.20f);float an=atan2f(q.x,q.z),R=sqrtf(q.x*q.x+q.z*q.z);float w=sinf(an*15)*.055f*ss(.4f,.8f,R);b=un(b,mk(fmaxf(fabsf(q.y+w+.25f*(R-.5f))-.055f,fabsf(R-.55f)-.32f)*.6f-.012f,mix(sh,RGB(0xd9d2e6),.5f+.5f*sinf(an*15)),.04f));}
 return b;}
S H bodyf0(V p);
S H bodyf(V p){if(CR==13||CR==11)return robe(p);H b=bodyf0(p);
 if(CR==12){ // standing lace collar behind the head, gold edge
  V q=rx(sub(p,v(0,-.55f,-.50f)),.18f);float a=atan2f(q.x,q.y),R=sqrtf(q.x*q.x+q.y*q.y);float edge=1.38f+.07f*fabsf(sinf(a*7));float d=fmaxf(fabsf(q.z-.10f*R*R*.5f)-.022f,R-edge);d=fmaxf(d,-1.0f-q.y);
  V c=mix(RB,mul(RB,1.8f),ss(.3f,.7f,.5f+.5f*sinf(a*28)));float g=.15f;if(R>edge-.10f){c=GO;g=.9f;}else if(R>edge-.17f){c=RGB(0xfaf6ee);}
  b=un(b,mk(d*.7f,c,g));V s=v(fabsf(p.x),p.y,p.z);H pf=mk(ell(sub(s,v(.98f,-1.72f,-.12f)),v(.46f,.50f,.46f)),mix(RB,GO,ss(.75f,.95f,.5f+.5f*sinf(p.x*22+p.y*5))),.2f);b=su(b,pf,.05f);}
 return b;}
S H bodyf0(V p){
 float ax=fabsf(p.x);V c0=C3;V sh=RGB(0xfaf6ee);float y=p.y;H b=mk(ell(sub(p,v(0,-1.78f,-.12f)),who==1?v(1.0f,.96f,.68f):who==2?v(1.04f,.97f,.70f):v(1.14f,.99f,.74f)),C3,.10f);int fr=p.z>-.1f;
 if(who==0){ // dinner jacket: satin lapels, white shirt, gold bow tie
  float V0=cl(.36f*(y+1.95f)/.85f,0,.5f);if(fr&&ax<V0){b.c=sh;if(ax<.012f)b.c=mul(sh,.7f);}
  else if(fr&&ax<V0+.20f&&y>-1.98f){b.c=RGB(0x3d4a74);b.g=.35f;b.d-=.022f;}
  for(int i=0;i<2;i++)if(fr)b=un(b,mk(len(sub(p,v(0,-1.36f-.20f*i,.60f+.02f*i)))-.035f,GO,.9f));
  b=su(b,mk(tory(rx(sub(p,v(0,-.97f,-.02f)),-.16f),.47f,.095f),sh,.1f),.02f);
  V t=sub(p,v(0,-1.12f,.72f));V u=v(fabsf(t.x),t.y,t.z);float bow=rcone(u,v(.04f,0,0),v(.30f,0,-.05f),.04f,.15f);bow=fmaxf(bow,fabsf(u.z+.03f)-.075f);b=un(b,mk(bow-.012f,RGB(0xb3122f),.3f));b=un(b,mk(ell(t,v(.075f,.08f,.09f)),RGB(0x8c0e24),.3f));}
 if(who==1){ // evening dress, gold necklace, earrings
  float nk=-1.36f+.10f*fabsf(sinf(ax*4.6f))-.05f*(1-ss(0,.12f,ax));int st=ax>.50f&&ax<.64f;
  if(y>nk&&!st){b.c=mix(C2,C1,ss(.34f,.62f,ax));if(!fr)b.c=C1;b.g=0;}else{b.g=.3f;b.d-=.02f;if(fabsf(y-nk)<.035f&&!st){b.c=GO;b.g=.8f;}else b.c=mix(C3,RGB(0xe0304f),.5f+.5f*sinf(p.x*16+y*3));}
  b=su(b,mk(rcone(p,v(0,-1.15f,-.05f),v(0,-.80f,0),.42f,.40f),mix(C1,C2,p.z>.1f?ss(.42f,.25f,ax):0),0),.12f);
  V q=rx(sub(p,v(0,-1.0f,.03f)),-.30f);b=un(b,mk(tory(q,.50f,.032f),GO,.9f));b=un(b,mk(ell(sub(p,v(0,-1.21f,.55f)),v(.075f,.10f,.05f)),RGB(0x25b39a),1));}
 if(who==2){ // silk blouse, lace collar, two strands of pearls, brooch
  if(fr&&ax<.05f&&y<-1.3f)b.c=mul(C3,1.5f);
  V q0=rx(sub(p,v(0,-1.02f,0)),-.22f);float an=atan2f(q0.x,q0.z),sc=.60f+.10f*fabsf(sinf(an*6));float rr=sqrtf(q0.x*q0.x+q0.z*q0.z);float lace=fmaxf(fabsf(q0.y+ (rr-.45f)*.55f)-.030f,rr-sc-.10f);b=un(b,mk(lace-.012f,sh,.05f));
  for(int k=0;k<2;k++){V q=rx(sub(p,v(0,-1.0f-.13f*k,.02f+.05f*k)),-.35f-.12f*k);float a=atan2f(q.x,q.z),n=24+4*k,st=6.28318f/n;float id=roundf(a/st)*st,RR=.62f+.09f*k;V c=v(sinf(id)*RR,0,cosf(id)*RR);b=un(b,mk(len(sub(q,c))-.062f,RGB(0xfdf3ea),.8f));}
  b=un(b,mk(ell(sub(p,v(.40f,-1.55f,.55f)),v(.09f,.11f,.05f)),GO,.9f));b=un(b,mk(ell(sub(p,v(.40f,-1.55f,.59f)),v(.055f,.075f,.04f)),RGB(0x25b39a),1));}
 if(who==3){ // waistcoat, shirt sleeves, tie
  if(ax>.66f){b.c=sh;b.g=.05f;}else if(fr){float V0=cl(.34f*(y+1.85f)/.75f,0,.5f);if(ax<V0){b.c=sh;}else{b.d-=.025f;if(ax<V0+.05f)b.c=mul(C3,1.6f);}}
  b=su(b,mk(tory(rx(sub(p,v(0,-.97f,0)),-.18f),.48f,.10f),sh,.1f),.02f);V tc=RGB(0xc65a22);
  float tie=rcone(p,v(0,-1.15f,.70f),v(0,-1.78f,.72f),.06f,.13f);float sp=.5f+.5f*sinf((p.x+p.y)*30);b=un(b,mk(fmaxf(tie,fabsf(p.z-.70f)-.08f),mix(tc,RGB(0xf0b45a),ss(.80f,.92f,sp)),.2f));b=un(b,mk(ell(sub(p,v(0,-1.12f,.71f)),v(.10f,.085f,.09f)),tc,.2f));
  for(int i=0;i<2;i++)b=un(b,mk(len(sub(p,v(.24f,-1.52f-.17f*i,.60f)))-.036f,GO,.9f));}
 return b;}
static H map(V p){V q=sub(p,v(0,-.75f,0));q=rz(q,-K.roll);q=rx(q,-K.pitch);q=ry(q,-K.yaw);q=add(q,v(0,-.75f,0));H h=headf(q);H b=bodyf(p);return un(h,b);}
S V norm(V p){float e=.0035f;V a=v(1,-1,-1),b=v(-1,-1,1),c=v(-1,1,-1),d=v(1,1,1);return nrm(add(add(mul(a,map(add(p,mul(a,e))).d),mul(b,map(add(p,mul(b,e))).d)),add(mul(c,map(add(p,mul(c,e))).d),mul(d,map(add(p,mul(d,e))).d))));}
S V env(V r){float t=.5f+.5f*r.y;V c=mix(v(.16f,.08f,.11f),v(.55f,.60f,.72f),t);float k=ss(.90f,.96f,dot(r,nrm(v(-.5f,.75f,.62f))));float k2=ss(.965f,.985f,dot(r,nrm(v(.55f,.25f,.75f))));return add(c,add(mul(v(6,5.6f,5),k),mul(v(1.2f,1.3f,1.6f),k2)));}
typedef struct{V n,al;float z;}AO;
static V fib[140];static int NF=110;
static int shade(V o,V d,V*out,AO*ao_){float t=2.2f;H h;int i;for(i=0;i<130;i++){h=map(add(o,mul(d,t)));if(h.d<.0012f*t*.5f)break;t+=h.d*.72f;if(t>9)return 0;}if(i==130&&h.d>.02f)return 0;
 V p=add(o,mul(d,t)),n=norm(p);ao_->n=n;ao_->al=h.c;ao_->z=t;
 if(ST==4&&h.g<.5f){int bi=0;float bd=-9;V w=nrm(add(n,mul(v(noi(mul(p,2.3f))-.5f,noi(add(mul(p,2.3f),v(9,3,1)))-.5f,noi(add(mul(p,2.3f),v(2,7,5)))-.5f),.55f)));for(int k=0;k<NF;k++){float q=dot(w,fib[k]);if(q>bd){bd=q;bi=k;}}n=fib[bi];h.g=fmaxf(h.g,.16f);}V l=nrm(v(-.55f,.80f,.70f));float nl=dot(n,l);
 float sh=1;if(nl>-.2f){float s=.04f;for(i=0;i<36&&s<3;i++){float q=map(add(p,add(mul(l,s),mul(n,.02f)))).d;sh=fminf(sh,9*q/s);if(sh<.01f)break;s+=cl(q,.03f,.2f);}sh=cl(sh,0,1);sh=sh*sh*(3-2*sh);}
 float ao=0,w=1;for(i=1;i<=5;i++){float q=.055f*i*i*.5f+.02f;ao+=w*(q-map(add(p,mul(n,q))).d);w*=.7f;}ao=cl(1-1.15f*ao,0.12f,1);
 float fr=powf(cl(1+dot(n,d),0,1),3);float wrap=cl((nl+.28f)/1.28f,0,1);
 V lit=add(mul(v(2.75f,2.50f,2.20f),wrap*mixf(.22f,1,sh)*(nl>0?1:.8f)),add(mul(mix(v(.42f,.26f,.30f),v(.62f,.72f,.92f),.5f+.5f*n.y),ao*.85f),mul(v(.35f,.55f,.60f),cl(dot(n,nrm(v(.9f,.1f,.35f))),0,1)*ao*.7f)));
 if(ST==5){float side=ss(-.012f,.012f,.25f*n.x*-1+.55f*n.y+.35f*n.z-.16f);float cs=ss(.35f,.45f,mixf(.0f,1,sh)*(nl>0?1:0)+(nl>.0f?0:1));V al=h.c;float lu=.3f*al.x+.59f*al.y+.11f*al.z;V sat=add(mul(al,.90f),mul(v(lu*1.06f+.018f,lu*.98f+.012f,lu+.028f),.16f));V c=mul(mm(sat,mix(v(.66f,.55f,.74f),v(1,1,1),fminf(side,.35f+.65f*cs))),1.95f);V hf=nrm(sub(l,d));if(h.g>.95f&&dot(n,hf)>.95f)c=v(2.6f,2.6f,2.6f);*out=c;return 1;}
 if(ST==2||ST==3){float q=wrap*mixf(.25f,1,sh)*mixf(.6f,1,ao);float k=q>.52f?1.0f:q>.26f?.72f:.48f;V hf=nrm(sub(l,d));float sp=dot(n,hf);V al=h.c;V c;if(ST==2){V tint=mix(v(.62f,.42f,.72f),v(1,1,1),(k-.48f)/.52f);c=mul(mm(al,tint),1.75f*(.55f+.45f*k));if(h.g>.5f&&sp>.93f)c=v(2.6f,2.6f,2.6f);else if(sp>.972f)c=add(c,mul(add(al,v(.1f,.1f,.1f)),.9f));}
  else{float lu=.3f*al.x+.59f*al.y+.11f*al.z;V de=add(mul(al,.62f),mul(v(1.0f,.72f,.42f),lu*.30f));c=mul(de,k>.9f?1.55f:k>.6f?.85f:.38f);if(h.g>.5f&&sp>.94f)c=v(2.4f,2.2f,1.7f);}*out=c;return 1;}
 float rim=powf(cl(1+dot(n,d),0,1),2.2f)*cl(dot(n,nrm(v(.7f,.55f,-.6f)))+.35f,0,1);
 V c=mm(h.c,lit);c=add(c,mul(mm(add(mul(h.c,.7f),v(.18f,.18f,.18f)),v(1.7f,1.5f,1.3f)),rim*1.1f*ao));
 if(h.g<.05f)c=add(c,mul(mm(h.c,v(1,.95f,.9f)),fr*.8f*ao));
 if(h.g>.05f){V r=sub(d,mul(n,2*dot(d,n)));V e=env(r);float f=(.045f+.6f*fr)*h.g;if(h.g>.85f&&h.g<.95f)c=add(mul(c,.45f),mul(mm(h.c,e),1.0f*mixf(.4f,1,ao)));else c=add(c,mul(e,f*1.6f*mixf(.5f,1,ao)));}
 if(ST==1&&h.g<.5f){V hf=nrm(sub(l,d));float sp=powf(cl(dot(n,hf),0,1),70)*.9f+powf(cl(dot(n,hf),0,1),12)*.16f;c=add(c,mul(v(1,.96f,.9f),sp*sh));V r=sub(d,mul(n,2*dot(d,n)));c=add(c,mul(env(r),(.03f+.35f*fr)*.7f*ao));}
 if(ST==6&&h.g<.5f){V hf=nrm(sub(l,d));float q=cl(dot(n,hf),0,1);c=add(c,mul(add(mul(h.c,.8f),v(.12f,.11f,.10f)),(powf(q,26)*.55f+powf(q,7)*.16f)*sh));}
 if(ST==6){float g=.3f*c.x+.59f*c.y+.11f*c.z;c=add(v(g,g,g),mul(sub(c,v(g,g,g)),1.22f));c=v(fmaxf(c.x,0),fmaxf(c.y,0),fmaxf(c.z,0));c=mul(c,.93f);}
 if(ST==4&&h.g<.5f){V r=sub(d,mul(n,2*dot(d,n)));c=add(c,mul(env(r),.09f));}
 *out=c;return 1;}
S float tone(float x){x*=.52f;x=(x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f);return powf(cl(x,0,1),1/2.2f);}
int main(int n,char**a){who=atoi(a[1]);int N=atoi(a[2]),AA=atoi(a[3]);ST=atoi(a[4]);if(n>20){CR=atoi(a[19]);SUIT=atoi(a[20]);}float*f=(float*)&K;for(int i=0;i<14;i++)f[i]=i+5<n?atof(a[i+5]):0;pal();
 for(int k=0;k<NF;k++){float y=1-2*(k+.5f)/NF,r=sqrtf(1-y*y),t=k*2.399963f;fib[k]=v(cosf(t)*r,y,sinf(t)*r);}
 int M=N*AA;V*col=calloc(M*M,sizeof(V));AO*ao=calloc(M*M,sizeof(AO));unsigned char*al=calloc(M*M,1),*ed=calloc(M*M,1);V o=v(0,.12f,6.2f);float zm=CR?.352f:.292f,sf=CR?-.052f:-.075f;
 for(int y=0;y<M;y++)for(int x=0;x<M;x++){float u=(x+.5f)/M*2-1,w=1-(y+.5f)/M*2;if(!CR&&w<-.02f){float R=.80f,cy=-.14f;if(u*u+(w-cy)*(w-cy)>R*R&&w<cy)continue;}
  V d=nrm(v(u*zm,w*zm+sf,-1));V c;if(shade(o,d,&c,&ao[y*M+x])){int i=y*M+x;al[i]=1;col[i]=v(tone(c.x),tone(c.y),tone(c.z));}}
 if(ST==2||ST==3||ST==6){int R=(int)(M/224.f*(ST==2?1.0f:ST==6?.62f:.72f)+.5f);if(R<1)R=1;int g=R>2?2:1;unsigned char*e0=calloc(M*M,1);
  for(int y=g;y<M-g;y++)for(int x=g;x<M-g;x++){int i=y*M+x;if(!al[i])continue;int q[4]={i+g,i-g,i+g*M,i-g*M};for(int k=0;k<4;k++){int j=q[k];if(!al[j]){e0[i]=1;break;}float dz=fabsf(ao[i].z-ao[j].z);V da=sub(ao[i].al,ao[j].al);if(dz>(ST==6?.10f:.07f)||(ST!=6&&dot(ao[i].n,ao[j].n)<.55f)||(ST==3&&len(da)>.16f)||(ST==2&&len(da)>.30f)){e0[i]=1;break;}}}
  for(int y=0;y<M;y++)for(int x=0;x<M;x++)if(e0[y*M+x])for(int j=-R;j<=R;j++)for(int i=-R;i<=R;i++){int X=x+i,Y=y+j;if(i*i+j*j<=R*R&&X>=0&&Y>=0&&X<M&&Y<M)ed[Y*M+X]=1;}
  for(int i=0;i<M*M;i++)if(ed[i]){float w=1-(i/M)/(float)M*2,u=(i%M)/(float)M*2-1;if(!CR&&w<-.02f&&u*u+(w+.14f)*(w+.14f)>.64f&&w<-.14f){if(!al[i])continue;}al[i]=1;float gy=.5f+.5f*sinf(u*5+w*7);V kc=ao[i].al;col[i]=ST==6?v(.10f+.18f*sqrtf(kc.x),.05f+.10f*sqrtf(kc.y),.08f+.10f*sqrtf(kc.z)):ST==2?v(.13f,.05f,.10f):mix(v(.72f,.48f,.20f),v(1,.88f,.58f),gy);}}
 unsigned char*im=malloc(N*N*4);for(int y=0;y<N;y++)for(int x=0;x<N;x++){V s=v(0,0,0);float k=0;for(int j=0;j<AA;j++)for(int i=0;i<AA;i++){int q=(y*AA+j)*M+x*AA+i;if(al[q]){s=add(s,col[q]);k++;}}unsigned char*q=im+4*(y*N+x);if(k>0){q[0]=s.x/k*255;q[1]=s.y/k*255;q[2]=s.z/k*255;}else q[0]=q[1]=q[2]=0;q[3]=k/(AA*AA)*255;}
 fwrite(im,1,N*N*4,stdout);return 0;}
