// h.c: runs one original i386 function natively on automatically found inputs and compares a rewritten one with it.
// h gen JOB CORPUS SECONDS | h test JOB CORPUS BLOB
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <signal.h>
#include <ucontext.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
typedef uint32_t u32; typedef uint8_t u8; typedef uint64_t u64;
#define IMG_LO 0x1000u
#define TXT_HI 0x446880u      /* end of code, stubs, stub helpers */
#define RO_HI 0x514000u
#define DATA_LO 0x514000u
#define DATA_HI 0x5a0000u
#define IMG_HI 0x5a0000u
#define ARENA 0x20000000u
#ifndef OBJ
#define OBJ 0x2000u
#endif
#ifndef NOBJ
#define NOBJ 64
#endif
#define MAXO (NOBJ<32?NOBJ-1:30)
#define WORDS (OBJ/4)
#define BIAS 0x400u
#define TAG 0x60000000u
#ifndef TSH
#define TSH 11
#endif
#define NSLOT (NOBJ*WORDS)
#define TAGEND (TAG+((u32)NSLOT<<TSH))
#define STK 0x50000000u
#define STKSZ 0x100000u
#define STKFILL 0x10000u
#define BLOB 0x10000000u
#define MAXCALL 256
#define MAXDIFF 4096
#define MAXOV 160
enum{K_TAG,K_F32,K_F64,K_BYTE,K_WORD};
// ---- job
typedef struct{u32 magic,fn,size,nbb,nsite,ncal,nglob,nkind,nimm,nfimm,nmut,nargs,fret,retpop,nfix,nreg;}Hdr;
typedef struct{u32 ret,mask;u32 fret;}Site;                 // sorted by return address
typedef struct{u32 addr,flags,builtin,mask;u32 rd[4],wr[4];u8 room[4];}Cal; // flags 1 fret 2 pop4 4 real(weak) 8 float32; rd/wr: bit per word offset 0..31 for args 0..3
typedef struct{u32 disp,kind;}Kind;
typedef struct{u32 off,len;u8 b[8];}Mut;
static Hdr H; static u32*bb; static Site*site; static Cal*cal; static u32*glob; static Kind*kind; static u32*imm; static float*fimm; static Mut*mut; static u32*fix; static u8 argk[64];
// ---- inputs
typedef struct{u32 slot,val;}Ov;
typedef struct{u32 seed,nov,nobj;Ov ov[MAXOV];}In;
typedef struct{u32 addr,ret,n;u32 a[16];u32 h[4];u32 mask;u32 fl[4];u32 stale;}Call; // stale: argument words that may be left over from an earlier call
typedef struct{u32 a,v;}Df;
typedef struct{u32 eax,edx;double st;u32 ncall,ndiff,end;Call*c;Df*d;}Out; // end 1 returned 2 threw
static u8*data0; static u8 *objinit[NOBJ]; static u32 bloblen; static u8*blob0;
static In cur; static Call calls[MAXCALL]; static u32 ncall; static Df diff[MAXDIFF]; static u32 ndiff;
static int isnew; static const Out*expect; static u32 covn; static u8 *cov; static int bbarm;
static volatile int status; static u32 failslot, faultaddr, faulteip; static char why[200];
enum{S_OK=1,S_THROW,S_RESOLVE,S_BAD,S_TIME,S_MANY};
u32 in_eax,in_edx,in_ecx; u32 r_eax,r_edx,r_esp,h_esp,jfn; double r_st,f_val; u32 f_ret;
static volatile int inrun; extern char etext[],L_end[],L_abort[],L_fld[];
void go(void);
__asm__(".text\n.globl go\ngo: pushl %ebp\n pushl %ebx\n pushl %esi\n pushl %edi\n movl %esp,h_esp\n fninit\n movl r_esp,%esp\n movl $0x51515151,%ebx\n movl $0x52525252,%esi\n movl $0x53535353,%edi\n movl $0x54545454,%ebp\n movl in_eax,%eax\n movl in_ecx,%ecx\n movl in_edx,%edx\n jmp *jfn\n"
 ".globl L_end\nL_end: movl %eax,r_eax\n movl %edx,r_edx\n movl h_esp,%esp\n fxam\n fnstsw %ax\n andb $0x45,%ah\n cmpb $0x41,%ah\n je 1f\n fstpl r_st\n1: fninit\n jmp 2f\n"
 ".globl L_abort\nL_abort: movl h_esp,%esp\n fninit\n2: cld\n popl %edi\n popl %esi\n popl %ebx\n popl %ebp\n ret\n"
 ".globl L_fld\nL_fld: fldl f_val\n jmp *f_ret\n");
static double fm(double a,double b){double r;unsigned short sw;__asm__("1: fprem\n fnstsw %%ax\n testb $4,%%ah\n jne 1b":"=t"(r):"0"(a),"u"(b):"ax","cc");return r;}
static u32 mix(u32 a,u32 b){u32 h=a*0x9E3779B1u^(b+0x7F4A7C15u);h^=h>>15;h*=0x85EBCA77u;h^=h>>13;h*=0xC2B2AE3Du;return h^h>>16;}
static u32 rs=1; static u32 rnd(u32 n){rs=mix(rs,0x1234567);return n?rs%n:rs;}
static u32 objaddr(u32 k){return ARENA+k*OBJ+BIAS;}
static u32 bw[OBJ/4]; // per object word: the bytes that hold a bool
static u32 canon(u32 w,u32 v){u32 m=bw[w];if(!m)return v;for(int i=0;i<4;i++)if(m>>(8*i)&1){u32 b=v>>(8*i)&255;b=b>3?b&1:!!b;v=(v&~(255u<<(8*i)))|b<<(8*i);}return v;}
static u32 tagof(u32 s){return TAG+(s<<TSH);}
static int istag(u32 v){return v>=TAG&&v<TAGEND&&!(v&((1u<<TSH)-1));}
static u32 slotof(u32 v){return (v-TAG)>>TSH;}
static int instk(u32 v){return v>=STK&&v<STK+STKSZ;}
static int isro(u32 v){return (v>=TXT_HI&&v<RO_HI)||(v>=BLOB&&v<BLOB+bloblen);}
static u32 fl(u32 s){static const float t[]={0,1,-1,0.5f,2,100,-3.25f,0.001f};u32 h=mix(cur.seed,s);float f=(h&3)?(float)((int)(h>>8)%4000)/16.0f-60:t[(h>>4)&7];u32 v;memcpy(&v,&f,4);return v;}
static const Ov*ovf(const In*in,u32 s){for(u32 i=0;i<in->nov;i++)if(in->ov[i].slot==s)return &in->ov[i];return 0;}
static u32 val(u32 s,u32 k,int hi){const Ov*o=ovf(&cur,s);if(o)return o->val;if(k==K_F32)return fl(s);if(k==K_F64){float f;u32 v=fl(hi?s-1:s);memcpy(&f,&v,4);double d=f;u32 w[2];memcpy(w,&d,8);return w[hi];}return tagof(s);}
static void setov(In*in,u32 s,u32 v){for(u32 i=0;i<in->nov;i++)if(in->ov[i].slot==s){in->ov[i].val=v;return;}if(in->nov<MAXOV){in->ov[in->nov].slot=s;in->ov[in->nov++].val=v;}}
static void fillobj(u32 k){u32*p=(u32*)objinit[k];u32 s=k*WORDS;for(u32 i=0;i<WORDS;i++)p[i]=tagof(s+i);
  for(u32 i=0;i<H.nkind;i++){u32 w=(kind[i].disp+BIAS)/4;if(kind[i].disp&3||w>=WORDS-1)continue;if((kind[i].kind&~96u)==K_F32)p[w]=fl(s+w);else if((kind[i].kind&15)==K_F64){p[w]=val(s+w,K_F64,0);p[w+1]=val(s+w+1,K_F64,1);}
    else if((kind[i].kind&15)>=K_BYTE&&!(kind[i].kind&16))p[w]=mix(cur.seed,s+w)&((kind[i].kind&15)==K_BYTE?0x07030f3f:0x0007001f);
    else if((kind[i].kind&15)==K_F32&&(kind[i].kind&16)&&k>3&&(mix(cur.seed,k)&1))p[w]=fl(s+w);}
  for(u32 i=0;i<H.nkind;i++)if(kind[i].kind&32){u32 w=(kind[i].disp+BIAS)/4;int q=kind[i].kind&15;for(u32 j=1;j<40&&w+j<WORDS;j++)if(p[w+j]==tagof(s+w+j)&&(kind[i].disp&3)==0)p[w+j]=q==K_F32?fl(s+w+j):q==K_BYTE?mix(cur.seed,s+w+j)&0x07030f3f:q==K_WORD?mix(cur.seed,s+w+j)&0x0007001f:p[w+j];}
  for(u32 i=0;i<cur.nov;i++)if(cur.ov[i].slot/WORDS==k)p[cur.ov[i].slot%WORDS]=cur.ov[i].val;
  for(u32 i=0;i<H.nkind;i++)if(kind[i].kind&64){u32 w=(kind[i].disp+BIAS)/4;if(w<WORDS)p[w]=canon(w,istag(p[w])?mix(cur.seed,s+w):p[w]);}}
// ---- traps
static void jump(ucontext_t*u,void*to){u->uc_mcontext.gregs[REG_EIP]=(int)to;}
static u32 sreg[7],sstk[64];static void stop(ucontext_t*u,int st){status=st;{static const int R[]={REG_EAX,REG_ECX,REG_EDX,REG_EBX,REG_ESI,REG_EDI,REG_EBP};for(int i=0;i<7;i++)sreg[i]=u->uc_mcontext.gregs[R[i]];u32 sp=u->uc_mcontext.gregs[REG_ESP];for(int i=0;i<64;i++)sstk[i]=(sp+i*4>=STK&&sp+i*4+4<=STK+STKSZ)?*(u32*)(sp+i*4):0;}jump(u,L_abort);}
static const Cal*fcal(u32 a){int l=0,h=(int)H.ncal-1;while(l<=h){int m=(l+h)/2;if(cal[m].addr==a)return cal+m;if(cal[m].addr<a)l=m+1;else h=m-1;}return 0;}
static const Site*fsite(u32 a){int l=0,h=(int)H.nsite-1;while(l<=h){int m=(l+h)/2;if(site[m].ret==a)return site+m;if(site[m].ret<a)l=m+1;else h=m-1;}return 0;}
static int okmem(u32 p,u32 n){if(p+n<p)return 0;if(p>=ARENA&&p+n<=ARENA+cur.nobj*OBJ&&n<=NOBJ*OBJ)return 1;if(p>=STK&&p+n<=STK+STKSZ)return 1;if(p>=TXT_HI&&p+n<=IMG_HI)return 1;if(p>=BLOB&&p+n<=BLOB+bloblen)return 1;return 0;}
static int need(ucontext_t*u,u32 p,u32 n){if(okmem(p,n))return 1;for(int k=0;k<=64;k+=4)if(istag(p-k)){failslot=slotof(p-k);stop(u,S_RESOLVE);return 0;}faultaddr=p;stop(u,S_BAD);return 0;}
static int needs(ucontext_t*u,u32 p){for(u32 i=0;;i++){if(!need(u,p+i,1))return 0;if(!*(u8*)(p+i))return 1;if(i>60000){stop(u,S_BAD);return 0;}}}
static u32 norm(u32 v){if(instk(v))return 0x57ACC000;if(isro(v)){u32 h=7;for(int i=0;i<48&&okmem(v+i,1);i++){u8 c=*(u8*)(v+i);h=mix(h,c);if(!c)break;}return h|1;}return v;}
static void fill(u32 p,u32 n,u32 key){for(u32 i=0;i<n;i++)*(u8*)(p+i)=(u8)(mix(key,i)&63);}
static double bfl(int b,const u32*a){float f0,f1;double d0,d1;memcpy(&f0,a,4);memcpy(&f1,a+1,4);memcpy(&d0,a,8);memcpy(&d1,a+2,8);switch(b){
 case 20:return sinf(f0);case 21:return cosf(f0);case 22:return sqrtf(f0);case 23:return atan2f(f0,f1);case 24:return powf(f0,f1);case 25:return fm(f0,f1);case 26:return acosf(f0);case 27:return asinf(f0);case 28:return tanf(f0);case 29:return floorf(f0);case 30:return ceilf(f0);case 31:return expf(f0);case 32:return logf(f0);case 33:return atanf(f0);
 case 40:return sin(d0);case 41:return cos(d0);case 42:return sqrt(d0);case 43:return atan2(d0,d1);case 44:return pow(d0,d1);case 45:return fm(d0,d1);case 46:return acos(d0);case 47:return asin(d0);case 48:return tan(d0);case 49:return floor(d0);case 50:return ceil(d0);case 51:return exp(d0);case 52:return log(d0);case 53:return atan(d0);}return 0;}
static int same(u32 a,u32 b){return a==b||norm(a)==norm(b);}
static void callee(ucontext_t*u,u32 a,int virt){
  greg_t*g=u->uc_mcontext.gregs;u32*sp=(u32*)g[REG_ESP];if(!okmem((u32)sp,72)&&!instk((u32)sp)){stop(u,S_BAD);return;}
  u32 ret=sp[0];u32*A=sp+1;const Cal*c=virt?0:fcal(a);const Site*s=fsite(ret);
  if(ncall>=MAXCALL){stop(u,S_MANY);return;}
  u32 RA[24];u32 cr=c?(c->flags>>4)&3:0;if(cr&&ret<IMG_HI){RA[0]=g[REG_EAX];RA[1]=g[REG_EDX];RA[2]=g[REG_ECX];for(u32 i=cr;i<20;i++)RA[i]=sp[1+i-cr];A=RA;}int b=c?c->builtin:0;u32 rv=0;int have=0;
  switch(b){ // memory builtins are run, not logged: compilers may expand or merge them
   case 1:case 2:if(A[2]>0x8000){stop(u,S_BAD);return;}if(A[2]&&(!need(u,A[0],A[2])||!need(u,A[1],A[2])))return;memmove((void*)A[0],(void*)A[1],A[2]);rv=A[0];have=1;break;
   case 3:if(A[2]>0x8000){stop(u,S_BAD);return;}if(A[2]&&!need(u,A[0],A[2]))return;memset((void*)A[0],A[1],A[2]);rv=A[0];have=1;break;
   case 4:if(!needs(u,A[0]))return;rv=strlen((char*)A[0]);have=1;break;
   case 5:if(!needs(u,A[0])||!needs(u,A[1]))return;rv=strcmp((char*)A[0],(char*)A[1]);rv=(int)rv<0?-1:rv>0;have=1;break;
   case 6:if(!needs(u,A[0])||!needs(u,A[1]))return;rv=strncmp((char*)A[0],(char*)A[1],A[2]);rv=(int)rv<0?-1:rv>0;have=1;break;
   case 7:{if(!needs(u,A[1]))return;u32 n=strlen((char*)A[1])+1;if(!need(u,A[0],n))return;memmove((void*)A[0],(void*)A[1],n);rv=A[0];have=1;break;}
   case 8:{if(!needs(u,A[1])||!needs(u,A[0]))return;u32 n=strlen((char*)A[1])+1,m=strlen((char*)A[0]);if(!need(u,A[0]+m,n))return;memmove((void*)(A[0]+m),(void*)A[1],n);rv=A[0];have=1;break;}
   case 9:if(A[2]>0x8000){stop(u,S_BAD);return;}if(A[2]&&(!need(u,A[0],A[2])||!need(u,A[1],A[2])))return;rv=memcmp((void*)A[0],(void*)A[1],A[2]);rv=(int)rv<0?-1:rv>0;have=1;break;
   case 10:if(!needs(u,A[0])||!needs(u,A[1]))return;rv=strcasecmp((char*)A[0],(char*)A[1]);rv=(int)rv<0?-1:rv>0;have=1;break;
   case 11:if(!needs(u,A[0]))return;rv=(u32)strchr((char*)A[0],A[1]);have=1;break;
   case 12:if(!needs(u,A[0])||!needs(u,A[1]))return;rv=(u32)strstr((char*)A[0],(char*)A[1]);have=1;break;
   case 13:if(!needs(u,A[0]))return;rv=atoi((char*)A[0]);have=1;break;
   case 14:rv=tolower(A[0]&255);have=1;break; case 15:rv=toupper(A[0]&255);have=1;break;
   case 16:{if(A[2]>0x8000){stop(u,S_BAD);return;}if(!needs(u,A[1])||(A[2]&&!need(u,A[0],A[2])))return;strncpy((char*)A[0],(char*)A[1],A[2]);rv=A[0];have=1;break;}
   case 17:if(!A[0])have=1;break;
   case 60:status=S_THROW;jump(u,L_abort);return; }
  if(have){g[REG_EAX]=rv;g[REG_ESP]+=4;g[REG_EIP]=ret;return;}
  if(b>=20&&b<60){f_val=bfl(b,A);f_ret=ret;g[REG_ESP]+=4;jump(u,L_fld);return;}
  Call*L=&calls[ncall];memset(L,0,sizeof*L);L->addr=virt?0x80000000u|slotof(a):a;L->ret=ret;
  const Call*x=isnew&&expect&&ncall<expect->ncall?&expect->c[ncall]:0;
  u32 mask=s?s->mask:c?c->mask:1;if(cr&&c)mask=c->mask;if(!s&&virt)mask=1;if(x)mask=x->mask;L->mask=mask;
  int fr=(c&&c->flags&1)||(!c&&s&&s->fret&1),bo=(c&&c->flags&128)||(s&&s->fret&2);if(x){const Site*q=fsite(x->ret);bo=(c&&c->flags&128)||(q&&q->fret&2);if(virt)fr=q?q->fret&1:0;}
  for(int i=0;i<16;i++)if(mask>>i&1)L->a[i]=A[i];
  int p0=c&&c->flags&2; // hidden result pointer first
  for(int i=0;i<4&&c;i++)if(c->rd[i]&&(mask>>i&1)){u32 q=A[i],h=1;if(istag(q)){failslot=slotof(q);stop(u,S_RESOLVE);return;}
     for(int w=0;w<32;w++)if(c->rd[i]>>w&1&&okmem(q+w*4,4))h=mix(h,norm(*(u32*)(q+w*4)));L->h[i]=h;}
  for(int i=0;i<4&&c;i++)if(c->wr[i]){u32 q=A[i];if(istag(q)){failslot=slotof(q);stop(u,S_RESOLVE);return;}
     for(int w=0;w<32;w++)if(c->wr[i]>>w&1&&okmem(q+w*4,4)&&(q>=RO_HI))*(u32*)(q+w*4)=(w&1)||(mix(ncall,w)&1)?(mix(ncall*4+i,w)&15):tagof(1*WORDS+512+((ncall*8+i*32+w)&8191));}
  // memory of the caller's stack that is still empty: the callee is there to fill it (results by hidden pointer, out parameters)
  for(int i=0;i<4;i++)if((i==0&&p0)||(mask>>i&1&&(i>=(int)cr))){u32 q=A[i];if(!instk(q)||q&3||q<(u32)sp+4)continue;u32 n=0;
     if(x){n=x->fl[i];}else{while(n<(c?c->room[i]:16)&&q+n*4+4<STK+STKSZ&&*(u32*)(q+n*4)==0xD5D5D5D5u)n++;}
     L->fl[i]=n;for(u32 w=0;w<n;w++)if(q+w*4+4<STK+STKSZ&&*(u32*)(q+w*4)==0xD5D5D5D5u)*(u32*)(q+w*4)=(mix(ncall+w*7+i,cur.seed&3)&3)==0?(mix(ncall*4+i,w)&15):tagof(1*WORDS+512+((ncall*8+i*32+w)&8191));}
  u32 rs1=1*WORDS+ncall;ncall++;
  {static u32 psp,pa[16];if(!isnew&&!cr&&!(c&&c->flags&64)&&ncall>1&&psp==(u32)sp)for(int i=virt?1:0;i<16;i++)if((mask>>i&1)&&pa[i]==A[i])L->stale|=1u<<i;psp=(u32)sp;if(!cr)for(int i=0;i<16;i++)pa[i]=okmem((u32)&A[i],4)?A[i]:0;}
  if(p0){u32 q=A[0];if(istag(q)){failslot=slotof(q);stop(u,S_RESOLVE);return;}g[REG_EAX]=q;g[REG_EDX]=0;g[REG_ESP]+=8;g[REG_EIP]=ret;return;}
  g[REG_ESP]+=4;
  if(fr){u32 v=val(rs1,K_F32,0);float f;memcpy(&f,&v,4);f_val=f;f_ret=ret;jump(u,L_fld);}
  else{g[REG_EAX]=val(rs1,K_TAG,0);if(bo){u32 v=g[REG_EAX];g[REG_EAX]=istag(v)?mix(cur.seed,rs1)&1:(v&255)>3?v&1:!!(v&255);}g[REG_EDX]=mix(ncall,99)&7;g[REG_ECX]=0;g[REG_EIP]=ret;}}
static int live(u32 s){u32 o=s/WORDS;if(o==0)return s<H.nargs;if(o==1)return s-WORDS<MAXCALL+0u||(s-WORDS>=512&&s-WORDS<512+8192);if(o==2)return s-2*WORDS<H.nglob;return o<cur.nobj;}
static u32*starts,nstart;static u8*realimg;
static void onsig(int sg,siginfo_t*si,void*uc){
  ucontext_t*u=uc;greg_t*g=u->uc_mcontext.gregs;u32 ip=g[REG_EIP];
  if(ip>=0x08048000u&&ip<(u32)etext&&(ip<(u32)go||ip>(u32)go+400)){ if(sg==SIGVTALRM)return; if(inrun){faultaddr=(u32)si->si_addr;faulteip=ip;stop(u,S_BAD);return;} char m[120];int n=snprintf(m,120,"{\"error\":\"harness crash sig %d ip %08x addr %08x\"}\n",sg,ip,(u32)si->si_addr);write(1,m,n);_exit(3);}
  if(sg==SIGVTALRM){stop(u,S_TIME);return;}
  if(sg==SIGTRAP){u32 a=ip-1;
    if(!isnew&&bbarm&&a>=H.fn&&a<H.fn+H.size){int l=0,h=(int)H.nbb-1;while(l<=h){int m=(l+h)/2;if(bb[m]==a){*(u8*)a=objinit[0]?cov[H.nbb+m]:0;if(!cov[m]){cov[m]=1;covn++;}g[REG_EIP]=a;return;}if(bb[m]<a)l=m+1;else h=m-1;}}
    if(isnew&&nstart&&a<TXT_HI&&!fcal(a)){ // the original has this function inlined: let the rewritten code run the real one
      int l=0,h=(int)nstart-2,f=-1;while(l<=h){int m=(l+h)/2;if(starts[m]==a){f=m;break;}if(starts[m]<a)l=m+1;else h=m-1;}
      if(f>=0&&expect){for(u32 i=0;i<expect->ncall;i++)if(expect->c[i].addr==a)f=-1;}
      if(f>=0){memcpy((void*)a,realimg+(a-IMG_LO),starts[f+1]-a);g[REG_EIP]=a;return;}}
    if(a>=IMG_LO&&a<TXT_HI){callee(u,a,0);return;}
    faulteip=a;stop(u,S_BAD);return;}
  u32 fa=(u32)si->si_addr;faultaddr=fa;faulteip=ip;
  if(istag(ip)){callee(u,ip,1);return;}
  static const int R[]={REG_EAX,REG_ECX,REG_EDX,REG_EBX,REG_ESI,REG_EDI,REG_EBP};u32 best=~0u,bs=0;
  if(sg==SIGSEGV)for(int i=0;i<7;i++){u32 v=g[R[i]];if(istag(v)){int d=(int)(fa-v);if(d>-(int)BIAS&&d<(int)(OBJ-BIAS)){u32 ad=d<0?-d:d;if(ad<best){best=ad;bs=slotof(v);}}}}
  if(best==~0u&&sg==SIGSEGV){ // object + unknown index: the index has to change, no new object
    for(int i=0;i<7;i++){u32 v=g[R[i]];if(v>=TAG&&v<TAGEND)for(int k=1;k<=8;k*=2){u32 b=fa-v*k;if(b>=ARENA&&b<ARENA+NOBJ*OBJ){stop(u,S_BAD);return;}}}
    if(fa>=TAG&&fa<TAGEND&&!live(slotof(fa+0x40))){stop(u,S_BAD);return;}}
  if(best==~0u&&sg==SIGSEGV&&(fa&((1u<<TSH)-1))>=(1u<<TSH)-0x40){u32 v=(fa+0x40)&~((1u<<TSH)-1);if(istag(v)){best=0;bs=slotof(v);}} // just below an object: string headers, base pointers
  if(best==~0u&&sg==SIGSEGV&&fa>=TAG&&fa<TAGEND){u32 v=fa&~((1u<<TSH)-1);if(istag(v)){best=0;bs=slotof(v);}}
  if(best==~0u&&sg==SIGSEGV){u32 v=(fa+(1u<<(TSH-1)))&~((1u<<TSH)-1);int d=(int)(fa-v);if(v>=TAG&&v<TAGEND&&d>-0x200&&d<0x200){best=1;bs=slotof(v);}}
  if(best!=~0u){failslot=bs;stop(u,S_RESOLVE);return;}
  stop(u,S_BAD);}
// ---- one run
static void restore(void){for(u32 i=0;i<ndiff;i++)*(u32*)diff[i].a=diff[i].v;ndiff=0;}
static int run1(u32 fn){ // memory must be clean for cur
  u32*sp=(u32*)(STK+STKSZ-0x1000);memset((void*)(STK+STKSZ-STKFILL),0xD5,STKFILL);
  sp=(u32*)(((u32)sp&~15u)-4);sp[0]=(u32)L_end;u32 nr=isnew?0:H.nreg;in_eax=nr>0?val(0,argk[0],0):0;in_edx=nr>1?val(1,argk[1],0):0;in_ecx=nr>2?val(2,argk[2],0):0;for(u32 i=nr;i<H.nargs&&i<32;i++){u32 v=val(i,argk[i]==5?K_F64:argk[i]==6?K_TAG:argk[i],argk[i]==5);if(argk[i]==6)v=istag(v)?mix(cur.seed,i)&1:(v&255)>3?v&1:!!(v&255);sp[1+i-nr]=v;}
  for(u32 i=0;i<H.nglob;i++){u32*p=(u32*)glob[i];const Ov*o=ovf(&cur,2*WORDS+i);*p=o?o->val:(*(u32*)(data0+glob[i]-DATA_LO)==0?tagof(2*WORDS+i):*(u32*)(data0+glob[i]-DATA_LO));}
  r_esp=(u32)sp;jfn=fn;ncall=0;r_st=0;status=0;r_eax=r_edx=0;
  struct itimerval t={{0,0},{0,8000}},z={{0,0},{0,0}};static int nt;
  if(nt++%16==0||1){setitimer(ITIMER_VIRTUAL,&t,0);} inrun=1;go();inrun=0; setitimer(ITIMER_VIRTUAL,&z,0);
  if(!status)status=S_OK;return status;}
static Df final[MAXDIFF];static u32 nfinal;
static int collect(void){ // differences from the start state, then clean
  nfinal=0;int over=0;
  #define CMP(base,init,len,skipg) for(u32 pg=0;pg<(len);pg+=4096)if(memcmp((void*)((base)+pg),(init)+pg,4096))for(u32 i=pg;i<pg+4096;i+=4){u32 v=*(u32*)((base)+i),o=*(u32*)((init)+i);if(v!=o){if(nfinal<MAXDIFF){final[nfinal].a=(base)+i;final[nfinal++].v=v;}else over=1;*(u32*)((base)+i)=o;}}
  for(u32 k=3;k<cur.nobj;k++)CMP(ARENA+k*OBJ,objinit[k],OBJ,0)
  CMP(DATA_LO,data0,(DATA_HI-DATA_LO),1)
  u32 w=0;for(u32 i=0;i<nfinal;i++){int skip=0;if(final[i].a<IMG_HI)for(u32 j=0;j<H.nglob;j++)if(glob[j]==final[i].a){const Ov*o=ovf(&cur,2*WORDS+j);u32 init=o?o->val:*(u32*)(data0+glob[j]-DATA_LO)?*(u32*)(data0+glob[j]-DATA_LO):tagof(2*WORDS+j);if(init==final[i].v)skip=1;}if(!skip)final[w++]=final[i];}nfinal=w;
  if(bloblen)memcpy((void*)BLOB,blob0,bloblen);
  return !over;}
static void prepobj(u32 from){for(u32 k=from;k<cur.nobj;k++){fillobj(k);mprotect((void*)(ARENA+k*OBJ),OBJ,PROT_READ|PROT_WRITE);memcpy((void*)(ARENA+k*OBJ),objinit[k],OBJ);}}
static void dropobj(void){for(u32 k=3;k<NOBJ;k++)mprotect((void*)(ARENA+k*OBJ),OBJ,PROT_NONE);}
static u32 liveobj=3;
static void load(const In*in){cur=*in;if(cur.nobj<3)cur.nobj=3;for(u32 k=cur.nobj;k<liveobj;k++)mprotect((void*)(ARENA+k*OBJ),OBJ,PROT_NONE);liveobj=cur.nobj;prepobj(3);}
static void patch(u32 s,u32 v){setov(&cur,s,v);u32 o=s/WORDS;if(o>=3&&o<cur.nobj){v=canon(s%WORDS,v);((u32*)objinit[o])[s%WORDS]=v;*(u32*)(ARENA+o*OBJ+(s%WORDS)*4)=v;}}
static int resolve(void){ // give the slot an object of its own
  u32 s=failslot;if(getenv("DBG2"))fprintf(stderr,"resolve slot %x (obj %u word %x) fault %08x ip %08x now %08x\n",s,s/WORDS,s%WORDS,faultaddr,faulteip,s/WORDS>=3&&s/WORDS<cur.nobj?*(u32*)(ARENA+s/WORDS*OBJ+(s%WORDS)*4):0);if(cur.nov<MAXOV-1&&(cur.nobj>=MAXO||(cur.nobj>5&&!rnd(24)))){if(!rnd(3)&&cur.nobj>10){return 0;}patch(s,rnd(2)&&cur.nobj<MAXO?objaddr(3+rnd(cur.nobj-3)):0);return 1;}if(cur.nobj>=NOBJ||cur.nov>=MAXOV-1)return 0;u32 k=cur.nobj++;setov(&cur,s,objaddr(k));for(u32 i=0;i<cur.nov;i++)if(cur.ov[i].slot!=s&&cur.ov[i].val==tagof(s))patch(cur.ov[i].slot,objaddr(k));liveobj=cur.nobj;
  u32 o=s/WORDS;if(o>=3&&o<k){((u32*)objinit[o])[s%WORDS]=objaddr(k);*(u32*)(ARENA+o*OBJ+(s%WORDS)*4)=objaddr(k);}prepobj(k);return 1;}
static u32 ncand,cand[3000];
static void addc(u32 s){if(ncand<3000)cand[ncand++]=s;}
static u32 curval(u32 s){u32 o=s/WORDS;if(o>=3&&o<cur.nobj)return *(u32*)(ARENA+o*OBJ+(s%WORDS)*4);const Ov*p=ovf(&cur,s);if(p)return p->val;if(o==0)return val(s,argk[s&63],0);return tagof(s);}
static int isobj(u32 v){return v>=ARENA&&v<ARENA+NOBJ*OBJ;}
static int repair(void){ // choose the value that led the run astray and make it small or a nearby pointer
  static const int sc[]={1,2,4,8,12,16,20,24,28,32,36,48,64};ncand=0;u32 fa=faultaddr;int hard=0;
  if((status==S_TIME||(status==S_BAD&&!(fa+64<0x4000+64)))&&rnd(4)){ // a loop over a range whose end is unrelated to its start: bring them together
    for(int i=0;i<71;i++){u32 v=i<7?sreg[i]:sstk[i-7];if(istag(v)&&live(slotof(v))&&slotof(v)&&isobj(curval(slotof(v)-1)))addc(slotof(v));}
    if(!ncand||!rnd(3))for(u32 i=0;i<cur.nov;i++)if(isobj(cur.ov[i].val)&&live(cur.ov[i].slot+1)&&curval(cur.ov[i].slot+1)==tagof(cur.ov[i].slot+1))addc(cur.ov[i].slot+1);
    if(ncand){u32 s=cand[rnd(ncand)];patch(s,curval(s-1)+(rnd(3)?0:(4u<<rnd(4))*(1+rnd(3))));return 1;}}
  if(status==S_BAD&&fa+64<0x4000+64&&rnd(6)){ // a zero or small number is followed as a pointer: give that slot back its own value
    int n=0;u32 pick=0;for(u32 i=0;i<cur.nov;i++)if(cur.ov[i].val<0x1000&&cur.ov[i].val<=fa+64)if(!rnd(++n))pick=i;
    if(n){u32 s=cur.ov[pick].slot;patch(s,tagof(s));return 1;}}
  if(status==S_BAD){
    #define TRY(s) {u32 t=tagof(s);for(int q=0;q<13;q++){u32 b=fa-(u32)sc[q]*t;if((b>=ARENA&&b<ARENA+cur.nobj*OBJ)||(b>=STK+STKSZ-0x4000&&b<STK+STKSZ)||(b>=RO_HI-0x90000&&b<IMG_HI)||(q&&b<0x200)){addc(s);break;}}}
    for(u32 i=0;i<H.nargs;i++)TRY(i) for(u32 i=0;i<ncall;i++)TRY(WORDS+i) for(u32 i=0;i<H.nglob;i++)TRY(2*WORDS+i)
    for(u32 k=3;k<cur.nobj;k++)for(u32 i=0;i<H.nkind;i++){u32 w=(kind[i].disp+BIAS)/4;if(w<WORDS)TRY(k*WORDS+w)}
    if(ncand)hard=1;}
  if(!ncand){for(int i=0;i<71;i++){u32 v=i<7?sreg[i]:sstk[i-7];u32 b=(v+1024)&~((1u<<TSH)-1);if(b>=TAG&&b<TAGEND&&live(slotof(b))){addc(slotof(b));if(b==v)addc(slotof(b));}}}
  if(!ncand||!rnd(5)){for(u32 i=0;i<H.nargs;i++)addc(i);for(u32 i=0;i<ncall&&i<40;i++)addc(WORDS+i);for(u32 i=0;i<H.nglob;i++)addc(2*WORDS+i);for(u32 k=3;k<cur.nobj;k++)for(u32 i=0;i<H.nkind;i++){u32 w=(kind[i].disp+BIAS)/4;if(w<WORDS)addc(k*WORDS+w);}}
  if(!ncand)return 0;u32 s=cand[rnd(ncand)];const Ov*o=ovf(&cur,s);if(o&&!hard&&o->val>=ARENA&&o->val<ARENA+NOBJ*OBJ&&rnd(4))return 1;
  u32 v=rnd(3)?rnd(4):0;if(!hard&&cur.nobj>3&&rnd(5)<2){v=objaddr(3+rnd(cur.nobj-3))+4*rnd(9);const Ov*p=s?ovf(&cur,s-1):0;if(p&&p->val>=ARENA&&p->val<ARENA+NOBJ*OBJ)v=p->val+(4u<<rnd(4))*rnd(5);}
  patch(s,v);return 1;}
static int runfull(u32 fn,int grow){int rep=0;for(int t=0;t<240;t++){int st=run1(fn);int ok=collect();if(st==S_RESOLVE&&grow){if(!resolve())return S_BAD;continue;}if(!ok)st=S_MANY;if(grow&&st!=S_OK&&st!=S_THROW&&rep<(st==S_TIME?30:60)){status=st;rep+=1;if(!repair())return st;continue;}return st;}return S_BAD;}
static Out*save(void){Out*o=calloc(1,sizeof*o);o->eax=r_eax;o->edx=r_edx;o->st=r_st;o->end=status;o->ncall=ncall;o->ndiff=nfinal;o->c=malloc(ncall*sizeof(Call)+1);memcpy(o->c,calls,ncall*sizeof(Call));o->d=malloc(nfinal*sizeof(Df)+1);memcpy(o->d,final,nfinal*sizeof(Df));return o;}
static int rettype=0; // 0 void 1 u8 2 u16 3 u32 4 i64 5 float
static int feq(double a,double b){return a==b||(isnan(a)&&isnan(b));}
static int cmp(const Out*o){
  if(status!=(int)o->end){snprintf(why,200,"ended with %s (original: %s) fault address %08x at code %08x",status==S_OK?"return":status==S_THROW?"throw":status==S_TIME?"endless loop":status==S_RESOLVE?"access through a pointer the original does not follow":status==S_BAD?"crash":"too many calls or writes",o->end==S_OK?"return":"throw",faultaddr,faulteip);return 0;}
  for(u32 i=0;i<ncall||i<o->ncall;i++){if(i>=ncall||i>=o->ncall){const Call*c=i>=ncall?&o->c[i]:&calls[i];snprintf(why,200,"call %u: %s call to %08x",i,i>=ncall?"missing":"extra",c->addr);return 0;}
    const Call*a=&calls[i],*b=&o->c[i];if(a->addr!=b->addr){snprintf(why,200,"call %u: goes to %08x, original calls %08x",i,a->addr,b->addr);return 0;}
    u32 bm=b->mask;{const Cal*c=fcal(b->addr);if(c&&c->flags&64)bm&=c->mask;}
    for(int j=0;j<16;j++)if(bm>>j&1&&!same(a->a[j],b->a[j])){if((bm>>j&~(b->stale>>j))==0)continue;float x,y;memcpy(&x,&a->a[j],4);memcpy(&y,&b->a[j],4);if(isnan(x)&&isnan(y))continue;snprintf(why,200,"call %u to %08x: argument word %d is %08x (%g), original %08x (%g)",i,a->addr,j,a->a[j],x,b->a[j],y);return 0;}
    for(int j=0;j<4;j++)if(a->h[j]!=b->h[j]){snprintf(why,200,"call %u to %08x: memory passed through argument word %d differs",i,a->addr,j);return 0;}}
  if(o->end==S_OK){u32 m=rettype==1?0xff:rettype==2?0xffff:~0u;if(rettype>=1&&rettype<=4&&!((r_eax&m)==(o->eax&m)||(m==~0u&&same(r_eax,o->eax)))){snprintf(why,200,"returns %08x, original %08x",r_eax&m,o->eax&m);return 0;}
    if(rettype==4&&r_edx!=o->edx){snprintf(why,200,"upper half of the result is %08x, original %08x",r_edx,o->edx);return 0;}
    if(rettype==5&&!feq((float)r_st,(float)o->st)){snprintf(why,200,"returns %.9g, original %.9g",r_st,o->st);return 0;}}
  #define VTAB(v) (H.fret&2&&(v)>=0x51d720u&&(v)<0x558e20u) /* destructors: which table a dying object points to does not matter */
  u32 i=0,j=0;while(i<nfinal||j<o->ndiff){u32 a=i<nfinal?final[i].a:~0u,b=j<o->ndiff?o->d[j].a:~0u;
    if(a==b){if(!same(final[i].v,o->d[j].v)&&!(VTAB(final[i].v)&&VTAB(o->d[j].v))){float x,y;memcpy(&x,&final[i].v,4);memcpy(&y,&o->d[j].v,4);if(!(isnan(x)&&isnan(y))){snprintf(why,200,"memory %s+0x%x becomes %08x (%g), original %08x (%g)",a<IMG_HI?"global":"object",a<IMG_HI?a:(a-ARENA)%OBJ-BIAS,final[i].v,x,o->d[j].v,y);return 0;}}i++;j++;}
    else if(a<b){snprintf(why,200,"writes %s+0x%x = %08x, original does not",a<IMG_HI?"global":"object",a<IMG_HI?a:(a-ARENA)%OBJ-BIAS,final[i].v);return 0;}
    else{snprintf(why,200,"does not write %s+0x%x (original writes %08x)",b<IMG_HI?"global":"object",b<IMG_HI?b:(b-ARENA)%OBJ-BIAS,o->d[j].v);return 0;}}
  return 1;}
// ---- files
static u8*rd(const char*f,u32*n){int d=open(f,O_RDONLY);if(d<0){printf("{\"error\":\"cannot open %s\"}\n",f);exit(2);}*n=lseek(d,0,SEEK_END);u8*p=malloc(*n+16);lseek(d,0,SEEK_SET);if(read(d,p,*n)!=(int)*n)exit(2);close(d);return p;}
static void setup(const char*img,const char*job){
  u32 n;u8*p=rd(job,&n);memcpy(&H,p,sizeof H);p+=sizeof H;memcpy(argk,p,64);p+=64;
  #define TAKE(v,c) v=(void*)p;p+=sizeof(*v)*(c);
  TAKE(bb,H.nbb)TAKE(site,H.nsite)TAKE(cal,H.ncal)TAKE(glob,H.nglob)TAKE(kind,H.nkind)TAKE(imm,H.nimm)TAKE(fimm,H.nfimm)TAKE(mut,H.nmut)TAKE(fix,H.nfix*2)
  int d=open(img,O_RDONLY);if(mmap((void*)IMG_LO,IMG_HI-IMG_LO,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_FIXED,d,0)==MAP_FAILED){perror("image");exit(2);}close(d);
  for(u32 i=0;i<H.nfix;i++){u32 a=fix[2*i],l=fix[2*i+1];memcpy((void*)a,p,l);p+=(l+3)&~3u;}
  data0=malloc(DATA_HI-DATA_LO);memcpy(data0,(void*)DATA_LO,DATA_HI-DATA_LO);
  mmap((void*)ARENA,NOBJ*OBJ,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED|MAP_NORESERVE,-1,0);
  mmap((void*)TAG,TAGEND-TAG,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED|MAP_NORESERVE,-1,0);
  mmap((void*)STK,STKSZ,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED,-1,0);
  for(int k=0;k<NOBJ;k++)objinit[k]=mmap(0,OBJ,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
  cov=calloc(H.nbb+1,2);for(u32 i=0;i<H.nbb;i++)cov[H.nbb+i]=*(u8*)bb[i];
  stack_t ss={mmap(0,65536,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0),0,65536};sigaltstack(&ss,0);
  struct sigaction sa;memset(&sa,0,sizeof sa);sa.sa_sigaction=onsig;sa.sa_flags=SA_SIGINFO|SA_ONSTACK|SA_NODEFER;int sg[]={SIGSEGV,SIGTRAP,SIGBUS,SIGFPE,SIGILL,SIGVTALRM};for(int i=0;i<6;i++)sigaction(sg[i],&sa,0);}
static void bools(void){for(u32 i=0;i<H.nkind;i++)if(kind[i].kind&64){u32 d=kind[i].disp+BIAS;if(d/4<WORDS)bw[d/4]|=1u<<(8*(d&3));}}
// job image keeps every non-weak function filled with int3 (done once by prep); the tested function itself is copied in from fix[]
static void w32(FILE*f,u32 v){fwrite(&v,4,1,f);}
static void arm(void){for(u32 i=0;i<H.nbb;i++)if(!cov[i])*(u8*)bb[i]=0xCC;bbarm=1;}
static void disarm(void){for(u32 i=0;i<H.nbb;i++)*(u8*)bb[i]=cov[H.nbb+i];bbarm=0;}
static double now(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
#define MAXC 400
static In*corp[MAXC];static Out*res[MAXC];static u32 nc;static u32 usedcalls;
static u32 sval(void){switch(rnd(10)){case 0:return 0;case 1:return 1;case 2:return rnd(8);case 3:return ~0u;case 4:return rnd(256);case 5:return rnd(0);case 6:case 7:case 8:if(H.nimm)return imm[rnd(H.nimm)]+rnd(3)-1;/*fall*/default:return 2;}}
static u32 fval(void){float f;if(H.nfimm&&rnd(3)){f=fimm[rnd(H.nfimm)];switch(rnd(5)){case 0:f+=0.01f;break;case 1:f-=0.01f;break;case 2:f=-f;break;case 3:f*=0.5f;}}else f=(float)((int)rnd(2000)-1000)/(1<<rnd(8));u32 v;memcpy(&v,&f,4);return v;}
static u32 pickslot(int*isf){*isf=0;u32 r=rnd(12);
  if(r<2&&H.nargs){u32 i=rnd(H.nargs);*isf=argk[i]==K_F32;return i;}
  if(r<4&&usedcalls){return WORDS+rnd(usedcalls);}
  if(r<5&&H.nglob)return 2*WORDS+rnd(H.nglob);
  if(cur.nobj>3&&H.nkind){Kind*k=&kind[rnd(H.nkind)];*isf=(k->kind&15)==K_F32;if((k->kind&16))*isf=rnd(2);u32 o=3+rnd(cur.nobj-3);u32 w=(k->disp+BIAS)/4;if(w<WORDS)return o*WORDS+w;}
  return H.nargs?rnd(H.nargs):WORDS;}
static u32 bytes(u32 v){return rnd(2)?v&0xff:(rnd(2)?(v&0xff)*0x01010101u:(v&0xff)<<(8*rnd(4)));}
static int hunt; // looking for inputs where two values are equal or differ by one
static void mutate(void){int n=1+rnd(3);if(!rnd(8))n+=rnd(10);for(int i=0;i<n;i++){int f;u32 s=pickslot(&f);const Ov*o=ovf(&cur,s);
    if(o&&o->val>=ARENA&&o->val<ARENA+NOBJ*OBJ&&rnd(6))continue;
    if(!rnd(hunt?2:4)){int f2;u32 s2=pickslot(&f2);if(s2!=s&&f2==f){u32 v=curval(s2);if(!(v>=ARENA&&v<ARENA+NOBJ*OBJ)){if(f){float x;memcpy(&x,&v,4);x+=(float)((int)rnd(3)-1)*(rnd(2)?1:0.25f);memcpy(&v,&x,4);}else if(rnd(2))v+=rnd(3)-1;setov(&cur,s,v);if(rnd(2))patch(s,v);continue;}}}
    if(!rnd(6)&&!f){setov(&cur,s,tagof(s));continue;}
    if(!rnd(12)&&cur.nobj>4){setov(&cur,s,objaddr(3+rnd(cur.nobj-3)));continue;}
    if(!rnd(6)&&o&&o->val>=ARENA&&o->val<ARENA+NOBJ*OBJ&&s/WORDS>=3){u32 b=o->val,n=(4u<<rnd(4))*rnd(6);setov(&cur,s+1,b+n);if(rnd(2))setov(&cur,s+2,b+n+(4u<<rnd(4))*rnd(3));continue;}
    setov(&cur,s,f?fval():rnd(3)?sval():bytes(sval()));}
  if(!rnd(5))cur.seed=rnd(0);}
// an argument that points into an object which is also reachable another way: then the order of reads and writes shows, which no real call does
static int aliased(const In*in){for(u32 i=0;i<in->nov;i++)if(in->ov[i].slot<WORDS&&isobj(in->ov[i].val))for(u32 j=0;j<in->nov;j++)if(j!=i&&isobj(in->ov[j].val)&&(in->ov[j].val-ARENA)/OBJ==(in->ov[i].val-ARENA)/OBJ)return 1;return 0;}
static void unalias(void){for(int t=0;t<4&&aliased(&cur);t++)for(u32 i=0;i<cur.nov;i++)if(cur.ov[i].slot<WORDS&&isobj(cur.ov[i].val)){
  int hit=0;for(u32 j=0;j<cur.nov;j++)if(j!=i&&isobj(cur.ov[j].val)&&(cur.ov[j].val-ARENA)/OBJ==(cur.ov[i].val-ARENA)/OBJ)hit=1;if(hit&&(cur.ov[i].slot||!rnd(3))){cur.ov[i].val=rnd(2)?tagof(cur.ov[i].slot):sval();break;}}}
static int gen(const char*out,double secs){
  u32 stat[8]={0};double t0=now();u32 it=0,last=0;u32 seenret=0;arm();
  while(it<60000&&nc<MAXC){ if((it&15)==0&&now()-t0>secs)break; if(it>1500&&it-last>(H.size<100?2500u:12000u)&&nc>=(H.size<100?16u:24u)&&covn==H.nbb)break;
    In in;memset(&in,0,sizeof in);in.nobj=3;in.seed=it;
    if(nc&&it>6){in=*corp[rnd(3)?rnd(nc):nc-1-rnd(nc<8?nc:8)];}
    load(&in);if(it>2){mutate();if(rnd(4))unalias();In c=cur;load(&c);}
    u32 c0=covn;int st=runfull(H.fn,1);it++;stat[st&7]++;
    if(st!=S_OK&&st!=S_THROW){ static int dbg=-1;if(dbg<0)dbg=getenv("DBG")?12:0;if(dbg){dbg--;fprintf(stderr,"st %d fault %08x ip %08x regs %08x %08x %08x %08x %08x %08x nobj %u nov %u calls %u cand %u\n",st,faultaddr,faulteip,sreg[0],sreg[1],sreg[2],sreg[3],sreg[4],sreg[5],cur.nobj,cur.nov,ncall,ncand);} if(covn>c0){/* blocks seen only on a failing path do not count */ for(u32 i=0;i<H.nbb;i++)if(cov[i]==1)cov[i]=0;covn=0;for(u32 i=0;i<H.nbb;i++)covn+=cov[i]==2;arm();}continue;}
    if(ncall>usedcalls)usedcalls=ncall;
    int fresh=covn>c0;u32 h=mix(r_eax,ncall*77+nfinal);for(u32 i=0;i<nfinal;i++)h=mix(h,final[i].v);for(u32 i=0;i<ncall;i++)h=mix(h,calls[i].addr+calls[i].a[0]);
    static u32 seen[4096];int nw=seen[h&4095]!=h;seen[h&4095]=h;(void)seenret;
    if(fresh){for(u32 i=0;i<H.nbb;i++)if(cov[i]==1)cov[i]=2;last=it;}
    if(fresh||(nw&&(nc<48||!rnd(nc)))||(nc<16&&!rnd(6))){In*k=malloc(sizeof*k);*k=cur;
      // must repeat exactly
      Out*o=save();In c=cur;load(&c);disarm();int s2=runfull(H.fn,0);rettype=H.fret&1?5:3;int good=s2==st&&cmp(o);arm();if(!good){stat[7]++;free(k);continue;}
      corp[nc]=k;res[nc++]=o;}}
  disarm();u32 cv=0;for(u32 i=0;i<H.nbb;i++)cv+=cov[i]==2;
  // how many small changes of the original do these inputs notice?
  rettype=H.fret&1?5:3;u32 tried=H.nmut,na=0;static u32 al_[4096];static u8 sv[8];
  #define MPUT(m) {u8*p=(u8*)(H.fn+mut[m].off);memcpy(sv,p,8);memcpy(p,mut[m].b,mut[m].len);}
  #define MGET(m) memcpy((u8*)(H.fn+mut[m].off),sv,8);
  for(u32 m=0;m<H.nmut&&m<4096;m++)al_[na++]=m;
  for(u32 i=0;i<nc&&na;i++){if(aliased(corp[i]))continue;load(corp[i]);u32 w=0;for(u32 q=0;q<na;q++){u32 m=al_[q];MPUT(m)runfull(H.fn,0);int d=!cmp(res[i]);MGET(m)if(!d)al_[w++]=m;}na=w;}
  double t1=now();u32 rounds=0,quiet=0;
  while(na&&nc&&nc<MAXC&&now()-t1<secs&&quiet<6000){rounds++;quiet++;hunt=rounds&1;
    In in=*corp[rnd(3)?rnd(nc):nc-1-rnd(nc<8?nc:8)];load(&in);mutate();unalias();In c=cur;load(&c);int st=runfull(H.fn,1);if((st!=S_OK&&st!=S_THROW)||aliased(&cur))continue;
    Out*o=save();c=cur;load(&c);runfull(H.fn,0);if(!cmp(o)){free(o->c);free(o->d);free(o);continue;}
    u32 k0=na,w=0,lim=na<40?na:40,sh=na>40?rnd(na):0;static u8 dead[4096];memset(dead,0,na);
    for(u32 q=0;q<lim;q++){u32 x=(q+sh)%na,m=al_[x];MPUT(m)runfull(H.fn,0);if(!cmp(o))dead[x]=1;MGET(m)}
    for(u32 q=0;q<na;q++)if(!dead[q])al_[w++]=al_[q];na=w;
    if(na<k0){In*k=malloc(sizeof*k);*k=c;corp[nc]=k;res[nc++]=o;quiet=0;}else{free(o->c);free(o->d);free(o);}}
  u32 killed=tried-na;char alive[4000];int al=0;alive[0]=0;for(u32 q=0;q<na&&al<3900;q++)al+=snprintf(alive+al,60,"%s%u",al?",":"",H.fn+mut[al_[q]].off);
  FILE*f=fopen(out,"wb");w32(f,0x39433031);w32(f,nc);for(u32 i=0;i<nc;i++){fwrite(corp[i],12+8*corp[i]->nov,1,f);Out*o=res[i];fwrite(o,28,1,f);fwrite(o->c,sizeof(Call),o->ncall,f);fwrite(o->d,8,o->ndiff,f);}fclose(f);
  printf("{\"runs\":%u,\"inputs\":%u,\"blocks\":%u,\"covered\":%u,\"mutants\":%u,\"killed\":%u,\"bad\":%u,\"time\":%u,\"many\":%u,\"unstable\":%u,\"maxcalls\":%u,\"missing\":[",it,nc,H.nbb,cv,tried,killed,stat[S_BAD],stat[S_TIME],stat[S_MANY],stat[7],usedcalls);
  int c=0;for(u32 i=0;i<H.nbb;i++)if(cov[i]!=2)printf("%s%u",c++?",":"",bb[i]);printf("],\"alive\":[%s]}\n",alive);return 0;}
static int test(const char*cf,const char*bf,int rt){
  u32 n;u8*p=rd(cf,&n);u32 k=((u32*)p)[1];p+=8;for(u32 i=0;i<k;i++){In*in=calloc(1,sizeof*in);memcpy(in,p,12);p+=12;memcpy(in->ov,p,8*in->nov);p+=8*in->nov;Out*o=calloc(1,sizeof*o);memcpy(o,p,28);p+=28;o->c=(Call*)p;p+=sizeof(Call)*o->ncall;o->d=(Df*)p;p+=8*o->ndiff;corp[i]=in;res[i]=o;}nc=k;
  blob0=rd(bf,&bloblen);u32 entry=*(u32*)blob0;blob0+=16;bloblen-=16;u32 len=(bloblen+4095)&~4095u;mmap((void*)BLOB,len,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED,-1,0);memcpy((void*)BLOB,blob0,bloblen);
  if(getenv("STARTS")){u32 z;starts=(u32*)rd(getenv("STARTS"),&z);nstart=z/4;realimg=rd(getenv("REAL"),&z);}
  rettype=rt;isnew=1;u32 bad=0,al=0;printf("{\"inputs\":%u,\"fails\":[",nc);
  u32 odd=0;for(u32 i=0;i<nc;i++){expect=res[i];
    if(!H.nreg&&!getenv("NOSELF")){load(corp[i]);rettype=H.fret&1?5:3;runfull(H.fn,0);int same0=cmp(res[i]);rettype=rt;if(!same0){odd++;continue;}} // the original itself does not repeat this run (it read code bytes, or uninitialised memory): the input says nothing
    load(corp[i]);runfull(entry,0);if(!cmp(res[i])){if(aliased(corp[i])){al++;continue;}if(getenv("DBGC")&&(int)i==atoi(getenv("DBGC"))){fprintf(stderr,"input %u: %s\nnov %u nobj %u\n",i,why,cur.nov,cur.nobj);for(u32 k=0;k<cur.nov;k++)fprintf(stderr,"  slot %u:%x = %08x\n",cur.ov[k].slot/WORDS,cur.ov[k].slot%WORDS,cur.ov[k].val);
   for(u32 k=0;k<ncall||k<expect->ncall;k++){fprintf(stderr,"%3u ",k);if(k<ncall)fprintf(stderr,"%08x(%08x %08x %08x) ret %08x",calls[k].addr,calls[k].a[0],calls[k].a[1],calls[k].a[2],calls[k].ret);if(k<expect->ncall)fprintf(stderr,"   | %08x(%08x %08x %08x) mask %x ret %08x",expect->c[k].addr,expect->c[k].a[0],expect->c[k].a[1],expect->c[k].a[2],expect->c[k].mask,expect->c[k].ret);fprintf(stderr,"\n");}}
   if(bad<4)printf("%s\"input %u: %s\"",bad?",":"",i,why);bad++;}}
  printf("],\"failed\":%u,\"overlap\":%u,\"odd\":%u}\n",bad,al,odd);return 0;}
int main(int c,char**v){if(c<6)return 2;setup(v[2],v[3]);bools();if(!strcmp(v[1],"gen"))return gen(v[4],atof(v[5]));return test(v[4],v[5],atoi(v[6]));}
