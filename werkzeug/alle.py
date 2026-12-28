import numpy as np,cv2,json,subprocess,math,os,sys,re,unicodedata,time
from PIL import Image,ImageCms
icc=ImageCms.ImageCmsProfile(ImageCms.createProfile('sRGB')).tobytes(); r=math.radians
F=json.load(open('formationen.json')); N=800; HS=(1,2,3.5,5.5,8,12); OUT=sys.argv[1]; NUR=sys.argv[2:]
slug=lambda n:re.sub('[^a-z]','',unicodedata.normalize('NFD',n.lower()))
half=lambda km:round(min(1000,max(500,1.35*km))/2/1737.4,4)
P=subprocess.Popen(['./relief2'],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
def rechne(*a):
    P.stdin.write((' '.join(map(str,a))+'\n').encode()); P.stdin.flush(); n=int(a[7]); return np.frombuffer(P.stdout.read(4*n*n),np.float32).reshape(n,n)
# Randnahe Formationen sieht man fast nur bei günstiger Libration, deshalb dort leicht zugewandt
auge=lambda la,lo:(math.copysign(4,lo) if abs(lo)>55 else 0,math.copysign(3,la) if abs(la)>58 else 0)
def bild(a,km): # km je Punkt; Auflösung wie 150 mm Öffnung, rund 1,5 km
    a=cv2.GaussianBlur(a,(0,0),max(.5,1.5/2.355/km)); lit=a[a>.02]; w=np.clip(np.percentile(lit,99) if lit.size>500 else .35,.3,2.4)*1.12
    v=a/w; v=np.where(v<.75,v,.75+.25*np.tanh((v-.75)/.25)); v=np.clip(v,0,1)**.5; return Image.fromarray(np.dstack([v*k*255 for k in(1,.965,.89)]).astype(np.uint8))
jobs=[(slug(x[1]),x[4],x[5],half(x[6]),s,h) for x in F for s in(1,-1) for h in HS]+[('mondx',-25.5,1.1,half(300),1,h) for h in(-.5,0,.5,1)]
assert len({slug(x[1]) for x in F})==len(F)
if __name__=='__main__':
    t=time.time(); n=0
    for g,la,lo,hf,s,h in jobs:
        if NUR and g not in NUR: continue
        p=f"{OUT}/{g}/{'m' if s>0 else 'a'}{'-' if h<0 else ''}{abs(round(h*10)):03d}.jpg"
        if os.path.exists(p): continue
        q=math.sin(r(h))/math.cos(r(la)); sl=lo+s*math.degrees(math.acos(min(1,q)))
        im=bild(rechne(la,lo,*auge(la,lo),round(sl,5),0,hf,N,2,1),hf*2*1737.4/N); os.makedirs(os.path.dirname(p),exist_ok=True); im.save(p+'.tmp','JPEG',quality=84,icc_profile=icc); os.replace(p+'.tmp',p); n+=1
        print(n,p,os.path.getsize(p)//1024,round(time.time()-t),flush=True)
