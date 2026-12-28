// Mondrelief mit Schlagschatten aus LOLA LDEM_128 und LROC WAC_EMP. Liest Zeilen "lat lon eyelon eyelat sunlon sunlat halb N ss spiegeln", schreibt N*N floats nach stdout.
// gcc -O3 -march=native -ffast-math -fopenmp relief.c -lm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#define D (M_PI/180)
static const short *dem; static const float *T[2][2],*Q[2]; static const int W=46080,RN=23040; static const double RM=1737.4;
static const void*mapf(const char*n,size_t off){ int f=open(n,O_RDONLY); off_t s=lseek(f,0,SEEK_END); if(f<0||s<1){perror(n);exit(1);} return (const char*)mmap(0,s,PROT_READ,MAP_PRIVATE,f,0)+off; }
static inline float H(double lat,double lon){ // Höhe in km
  double y=(90-lat)*128-.5,x=lon*128-.5; if(x<0)x+=W; if(x>=W)x-=W; if(y<0)y=0; if(y>RN-2)y=RN-2; int j=(int)y,i=(int)x; float g=y-j,f=x-i; int k=(i+1)%W; const short*a=dem+(size_t)j*W,*b=a+W;
  return ((a[i]*(1-f)+a[k]*f)*(1-g)+(b[i]*(1-f)+b[k]*f)*g)*.0005f; }
static inline float A(double lat,double lon){ // Reflexion bei 643 nm; ab 60 Grad stereografische Polkacheln
  const float*a; float f,g; int st; double x,y; if(lon>89.99)lon=89.99; if(lon<-89.99)lon=-89.99;
  if(fabs(lat)<60.03){ x=(lon<0?lon+90:lon)*64-.5; y=lat>0?(60-lat)*64-.5:-lat*64-.5; if(x<0)x=0; if(x>5758)x=5758; if(y<0)y=0; if(y>3838)y=3838; st=5760; a=T[lat>0][lon<0]; }
  else { double r=2*RM*tan((90-fabs(lat))*D/2)/.2; x=4655.5+r*sin(lon*D); y=4655.5+(lat>0?1:-1)*r*cos(lon*D); st=9312; a=Q[lat>0]; }
  int j=(int)y,i=(int)x; g=y-j;f=x-i; a+=(size_t)j*st+i; float v=(a[0]*(1-f)+a[1]*f)*(1-g)+(a[st]*(1-f)+a[st+1]*f)*g; if(st==9312)v*=1.24f; return v>0&&v<1?v:.05f; } // Polkacheln sind im Mittel um 1,24 dunkler normiert
int main(void){
  dem=mapf("full.img",0); T[0][0]=mapf("S.img",23040);T[1][0]=mapf("N.img",23040);T[0][1]=mapf("E300S3150_064P.img",23040);T[1][1]=mapf("E300N3150_064P.img",23040);Q[0]=mapf("PS.img",37248);Q[1]=mapf("PN.img",37248);
  double la,lo,el,eb,sl,sb,half; int N,ss,mir; while(scanf("%lf %lf %lf %lf %lf %lf %lf %d %d %d",&la,&lo,&el,&eb,&sl,&sb,&half,&N,&ss,&mir)==10){
  la*=D;lo*=D;el*=D;eb*=D;sl*=D;sb*=D;
  double S[3]={cos(sb)*sin(sl),sin(sb),cos(sb)*cos(sl)}; double X0=cos(la)*sin(lo-el),Y0=sin(la)*cos(eb)-cos(la)*sin(eb)*cos(lo-el);
  float*o=calloc(N*N,4);
  #pragma omp parallel for schedule(dynamic,4)
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){ double sum=0; for(int q=0;q<ss*ss;q++){
    double u=((i+(q%ss+.5)/ss)/N*2-1)*half,w=(1-(j+(q/ss+.5)/ss)/N*2)*half; double X=X0+(mir?-u:u),Y=Y0+w,r2=X*X+Y*Y; if(r2>=.9999)continue; double Z=sqrt(1-r2);
    double y=Y*cos(eb)+Z*sin(eb),h=Z*cos(eb)-Y*sin(eb),x=X*cos(el)+h*sin(el),z=h*cos(el)-X*sin(el); double lat=asin(y)/D,lon=atan2(x,z)/D; double cl=sqrt(1-y*y);
    double dd=2./128,km=dd*2*D*RM; double ge=(H(lat,lon+dd/cl)-H(lat,lon-dd/cl))/km,gn=(H(lat+dd,lon)-H(lat-dd,lon))/km;
    double E[3]={z/cl,0,-x/cl},Nn[3]={-y*x/cl,cl,-y*z/cl},n[3]={x-ge*E[0]-gn*Nn[0],y-ge*E[1]-gn*Nn[1],z-ge*E[2]-gn*Nn[2]}; double L=sqrt(n[0]*n[0]+n[1]*n[1]+n[2]*n[2]);
    double mi=(n[0]*S[0]+n[1]*S[1]+n[2]*S[2])/L; double V[3]={cos(eb)*sin(el),sin(eb),cos(eb)*cos(el)}; double me=(n[0]*V[0]+n[1]*V[1]+n[2]*V[2])/L; if(me<.02)me=.02;
    float al=A(lat,lon); double I=.0012*al/.05; if(mi>0){
      double h0=H(lat,lon)+.03,rr=RM+h0,P[3]={x*rr,y*rr,z*rr},vis=1,step=.4; // Strahl zur Sonne, Halbschatten über den Sonnenradius 0,266 Grad
      for(double t=.5;t<420;t+=step){ double a=P[0]+t*S[0],b=P[1]+t*S[1],d=P[2]+t*S[2],rh=sqrt(a*a+b*b+d*d),hh=rh-RM; if(hh>9)break; double g=(hh-H(asin(b/rh)/D,atan2(a,d)/D))/t/.00465; double s=(g+1)/2; if(s<vis){vis=s; if(vis<=0){vis=0;break;}} step=.45+t*.011; }
      double p=.6*2*mi/(mi+me)+.4*mi; I+=al/.05*vis*p; }
    sum+=I; } o[j*N+i]=sum/(ss*ss); }
  fwrite(o,4,N*N,stdout); fflush(stdout); free(o); } return 0; }
