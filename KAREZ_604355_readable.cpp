// KAREZ_604355.cpp
// KAREZ-26 by <YOUR FULL NAME>, CMS ID 604355
#include <iostream>
#include <iomanip>
using namespace std;
const long long SIGMOD = 1000000007LL;
const long long HASHMOD = 1000000007LL;
const long long MOD5 = 1000003LL;
const int MAXN = 32, MAXR = 24, MAXC = 24, MAXP = 512;
// ============ TEXT ============
int myLen(const char *s) {
    int n=0;
    while(s[n]) n++;
    return n;
}
int myCmp(const char *a,const char *b) {
    int i=0;
    while(a[i]&&b[i]) {
        if(a[i]!=b[i]) return (unsigned char)a[i]-(unsigned char)b[i];
        i++;
    }
    return (unsigned char)a[i]-(unsigned char)b[i];
}
void myCpy(char *d,const char *s) {
    int i=0;
    while(s[i]) {
        d[i]=s[i];
        i++;
    }
    d[i]='\0';
}
void myUpper(char *s) {
    for(int i=0;s[i];i++) if(s[i]>='a'&&s[i]<='z') s[i]-=32;
}
int mySplit(const char *l,char w[][101],int mw) {
    int n=0,i=0;
    while(l[i]&&n<mw) {
        while(l[i]==' '||l[i]=='\t') i++;
        if(!l[i]) break;
        int k=0;
        while(l[i]&&l[i]!=' '&&l[i]!='\t'&&k<100) w[n][k++]=l[i++];
        w[n][k]='\0';
        n++;
    }
    return n;
}
bool myToNum(const char *s,long long &o) {
    int n=myLen(s);
    if(n==0||n>9) return false;
    long long v=0;
    for(int i=0;i<n;i++) {
        if(s[i]<'0'||s[i]>'9') return false;
        v=v*10+(s[i]-'0');
    }
    o=v;
    return true;
}
// ============ RNG ============
long long nextRandom(long long &s) {
    s=(s*48271LL)%2147483647LL;
    return s;
}
long long rnd(long long &s,long long lo,long long hi) {
    return lo+nextRandom(s)%(hi-lo+1);
}
void startPart(long long &s,long long ID,int p) {
    s=ID*10+p;
    for(int i=0;i<10;i++) nextRandom(s);
}
void addToSig(long long &S,long long x)
{
    S=(S*31LL+x)%SIGMOD;
}
long long myAbs(long long x) {
    return x<0?-x:x;
}
// ============ DIRECTION ORDER ============
// fills DR/DC/AR for DIR (0..7); compass: 0=N,1=E,2=S,3=W
void dirOrder(long long DIR, int DR[], int DC[], char AR[]) {
    int NDR[4]= {
        -1,0,1,0
    }
    , NDC[4]= {
        0,1,0,-1
    }
    ;
    char NAR[4]= {
        '^','>','v','<'
    }
    ;
    int perms[8][4]= {
        {
            0,1,2,3
        }
        , {
            1,2,3,0
        }
        , {
            2,3,0,1
        }
        , {
            3,0,1,2
        }
        ,
        {
            0,3,2,1
        }
        , {
            3,2,1,0
        }
        , {
            2,1,0,3
        }
        , {
            1,0,3,2
        }
    }
    ;
    int D=(int)(DIR&7);
    for(int i=0;i<4;i++) {
        int d=perms[D][i];
        DR[i]=NDR[d];
        DC[i]=NDC[d];
        AR[i]=NAR[d];
    }
}
// ============ PART 0 ============
void computeParams(long long ID,long long &N,long long &PCT,long long &VAR,long long &M,
long long &Q,long long &R,long long &C,long long &SM,long long &DIR,long long &KW,
long long &KB,long long &NR,long long &K) {
    N=12+ID%7;
    PCT=40+ID%31;
    VAR=ID%2;
    M=10+ID%6;
    Q=12000+500*(ID%13);
    R=12+ID%5;
    C=16+(ID/10)%7;
    SM=5+(ID/100)%3;
    DIR=ID%8;
    KW=2+(ID/1000)%3;
    KB=3+(ID/10000)%4;
    NR=6+(ID/7)%3;
    K=20+ID%11;
}
long long sigP0(long long N,long long PCT,long long VAR,long long M,long long Q,long long R,
long long C,long long SM,long long DIR,long long KW,long long KB,long long NR,long long K) {
    long long a[13]= {
        N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K
    }
    ,S=0;
    for(int i=0;i<13;i++) addToSig(S,a[i]);
    return S;
}
long long printP0(long long ID,long long N,long long PCT,long long VAR,long long M,long long Q,
long long R,long long C,long long SM,long long DIR,long long KW,long long KB,
long long NR,long long K,bool pr) {
    long long S=sigP0(N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K);
    if(pr) {
        cout<<"===== PART 0 (ID "<<ID<<") =====\n";
        cout<<"N="<<N<<" PCT="<<PCT<<" VAR="<<VAR<<" M="<<M<<" Q="<<Q<<"\n";
        cout<<"R="<<R<<" C="<<C<<" SM="<<SM<<" DIR="<<DIR<<" KW="<<KW
        <<" KB="<<KB<<" NR="<<NR<<" K="<<K<<"\n";
        cout<<"P0 SIGNATURE = "<<S<<"\n";
    }
    return S;
}
// ============ PART 1 ============
long long litPerUnit(char t) {
    if(t=='H')return 120;
    if(t=='S')return 20;
    if(t=='R')return 75;
    return 3000;
}
void buildCode(char L1,char L2,int num,char out[8]) {
    out[0]=L1;
    out[1]=L2;
    out[2]='-';
    out[3]=(char)('0'+num/100);
    out[4]=(char)('0'+(num/10)%10);
    out[5]=(char)('0'+num%10);
    out[6]='\0';
}
void buildMohallas(long long ID,long long N,char ty[],int tn[],long long sz[],char l1[],char l2[],
int nu[],int lr[],int lc[],long long dm[],long long &D) {
    long long st;
    startPart(st,ID,1);
    for(int i=0;i<N;i++) {
        long long t=rnd(st,1,100);
        char T;
        if(t<=8)T='H';
        else if(t<=20)T='S';
        else if(t<=40)T='F';
        else T='R';
        int ti=(T=='H')?1:(T=='S')?2:(T=='R')?3:4;
        long long lo,hi;
        if(T=='H') {
            lo=50;
            hi=400;
        } else if(T=='S') {
            lo=200;
            hi=1500;
        }
        else if(T=='F') {
            lo=5;
            hi=60;
        } else {
            lo=300;
            hi=6000;
        }
        long long S1=rnd(st,lo,hi);
        char a,b;
        int num;
        bool dup;
        do {
            a=(char)('A'+rnd(st,0,25));
            b=(char)('A'+rnd(st,0,25));
            num=(int)rnd(st,100,999);
            dup=false;
            for(int j=0;j<i;j++) if(l1[j]==a&&l2[j]==b&&nu[j]==num) {
                dup=true;
                break;
            }
        }
        while(dup);
        lr[i]=(int)rnd(st,0,99);
        lc[i]=(int)rnd(st,0,99);
        ty[i]=T;
        tn[i]=ti;
        sz[i]=S1;
        l1[i]=a;
        l2[i]=b;
        nu[i]=num;
        dm[i]=S1*litPerUnit(T);
    }
    D=0;
    for(int i=0;i<N;i++) D+=dm[i];
}
long long sigP1(long long N,int tn[],long long sz[],char l1[],char l2[],int nu[],int lr[],
int lc[],long long dm[],long long D) {
    long long S=0;
    for(int i=0;i<N;i++) {
        char c[8];
        buildCode(l1[i],l2[i],nu[i],c);
        addToSig(S,tn[i]);
        addToSig(S,sz[i]);
        for(int k=0;k<6;k++) addToSig(S,(long long)(unsigned char)c[k]);
        addToSig(S,lr[i]);
        addToSig(S,lc[i]);
        addToSig(S,dm[i]);
    }
    addToSig(S,D);
    return S;
}
long long printP1(long long N,char ty[],int tn[],long long sz[],char l1[],char l2[],int nu[],
int lr[],int lc[],long long dm[],long long D,bool pr) {
    long long S=sigP1(N,tn,sz,l1,l2,nu,lr,lc,dm,D);
    if(pr) {
        cout<<"===== PART 1 =====\nNo  Code   Type Size   Demand     Loc\n";
        for(int i=0;i<N;i++) {
            char c[8];
            buildCode(l1[i],l2[i],nu[i],c);
            cout<<setw(2)<<(i+1)<<"  "<<c<<"   "<<ty[i]<<"  "<<setw(4)<<sz[i]
            <<"  "<<setw(8)<<dm[i]<<"   ("<<lr[i]<<","<<lc[i]<<")\n";
        }
        char o[4]= {
            'H','S','R','F'
        }
        ;
        for(int k=0;k<4;k++) {
            int c=0;
            long long t=0;
            for(int i=0;i<N;i++) if(ty[i]==o[k]) {
                c++;
                t+=dm[i];
            }
            cout<<"Type "<<o[k]<<": count="<<c<<" total="<<t<<"\n";
        }
        cout<<"Total D = "<<D<<"\nP1 SIGNATURE = "<<S<<"\n";
    }
    return S;
}
// ============ PART 2 ============
void policyAOrder(long long N,long long VAR,int tn[],long long dm[],int ord[]) {
    for(int i=0;i<N;i++) ord[i]=i;
    for(int i=0;i<N-1;i++) {
        int b=i;
        for(int j=i+1;j<N;j++) {
            int a=ord[b],c=ord[j];
            bool sw=false;
            if(tn[a]!=tn[c]) {
                if(tn[c]<tn[a]) sw=true;
            }
            else if(dm[a]!=dm[c]) {
                if(VAR==0) {
                    if(dm[c]<dm[a])sw=true;
                } else {
                    if(dm[c]>dm[a])sw=true;
                }
            }
            else if(c<a) sw=true;
            if(sw) b=j;
        }
        if(b!=i) {
            int t=ord[i];
            ord[i]=ord[b];
            ord[b]=t;
        }
    }
}
void policyA(long long N,long long V,long long VAR,int tn[],long long dm[],long long a[],int ord[]) {
    policyAOrder(N,VAR,tn,dm,ord);
    long long L=V;
    for(int i=0;i<N;i++) {
        int id=ord[i];
        if(L>=dm[id]) {
            a[id]=dm[id];
            L-=dm[id];
        } else {
            a[id]=L;
            L=0;
        }
    }
}
void policyB(long long N,long long V,long long D,long long dm[],long long a[]) {
    long long rem[MAXN],sb=0;
    for(int i=0;i<N;i++) {
        a[i]=(V*dm[i])/D;
        rem[i]=(V*dm[i])%D;
        sb+=a[i];
    }
    long long L=V-sb;
    int idx[MAXN];
    for(int i=0;i<N;i++) idx[i]=i;
    for(int i=0;i<N-1;i++) {
        int b=i;
        for(int j=i+1;j<N;j++) if(rem[idx[j]]>rem[idx[b]]||(rem[idx[j]]==rem[idx[b]]&&idx[j]<idx[b])) b=j;
        if(b!=i) {
            int t=idx[i];
            idx[i]=idx[b];
            idx[b]=t;
        }
    }
    for(long long k=0;k<L;k++) a[idx[k]]++;
}
void policyC(long long N,long long V,long long dm[],long long a[]) {
    long long sh=V/N,u=0;
    for(int i=0;i<N;i++) {
        a[i]=(sh<dm[i])?sh:dm[i];
        u+=a[i];
    }
    long long L=V-u;
    while(L>0) {
        int b=-1;
        long long bn=-1;
        for(int i=0;i<N;i++) {
            long long nd=dm[i]-a[i];
            if(nd<=0)continue;
            if(nd>bn) {
                bn=nd;
                b=i;
            }
        }
        if(b==-1)break;
        a[b]++;
        L--;
    }
}
void measures(long long N,long long a[],long long dm[],long long &F,long long &Z,long long &MN,long long &AV) {
    F=0;
    Z=0;
    long long mp=2000000000LL,sp=0;
    for(int i=0;i<N;i++) {
        if(a[i]==dm[i])F++;
        if(a[i]==0)Z++;
        long long p=a[i]*100/dm[i];
        if(p<mp)mp=p;
        sp+=p;
    }
    MN=mp;
    AV=sp/N;
}
long long binSearch(long long s[],long long N,long long X,long long &c) {
    long long lo=0,hi=N;
    c=0;
    while(lo<hi) {
        long long m=(lo+hi)/2;
        c++;
        if(s[m]<=X)lo=m+1;
        else hi=m;
    }
    return lo;
}
long long linSearch(long long s[],long long N,long long X,long long &c) {
    long long p=0;
    c=0;
    while(p<N) {
        c++;
        if(s[p]>X)break;
        p++;
    }
    return p;
}
long long sigP2(long long V,long long N,long long aA[],long long aB[],long long FA,long long ZA,
long long MA,long long AA,long long FB,long long ZB,long long MB,long long AB,
long long Xs[],long long bA[],long long bC[],long long lA[],long long lC[]) {
    long long S=0;
    addToSig(S,V);
    for(int i=0;i<N;i++) addToSig(S,aA[i]);
    for(int i=0;i<N;i++) addToSig(S,aB[i]);
    addToSig(S,FA);
    addToSig(S,ZA);
    addToSig(S,MA);
    addToSig(S,AA);
    addToSig(S,FB);
    addToSig(S,ZB);
    addToSig(S,MB);
    addToSig(S,AB);
    for(int k=0;k<3;k++) {
        addToSig(S,Xs[k]);
        addToSig(S,bA[k]);
        addToSig(S,bC[k]);
        addToSig(S,lA[k]);
        addToSig(S,lC[k]);
    }
    return S;
}
long long printP2(long long N,long long PCT,long long VAR,int tn[],long long dm[],long long D,bool pr) {
    long long V=D*PCT/100;
    long long aA[MAXN]= {
        0
    }
    ,aB[MAXN]= {
        0
    }
    ,aC[MAXN]= {
        0
    }
    ;
    int ord[MAXN];
    policyA(N,V,VAR,tn,dm,aA,ord);
    policyB(N,V,D,dm,aB);
    policyC(N,V,dm,aC);
    long long FA,ZA,MA,AA,FB,ZB,MB,AB,FC,ZC,MC,AC;
    measures(N,aA,dm,FA,ZA,MA,AA);
    measures(N,aB,dm,FB,ZB,MB,AB);
    measures(N,aC,dm,FC,ZC,MC,AC);
    long long so[MAXN];
    for(int i=0;i<N;i++) so[i]=dm[i];
    for(int i=1;i<N;i++) {
        long long k=so[i];
        int j=i-1;
        while(j>=0&&so[j]>k) {
            so[j+1]=so[j];
            j--;
        }
        so[j+1]=k;
    }
    long long Xs[3]= {
        V/N,50000,250000
    }
    ,bA[3],lA[3],bC[3],lC[3];
    for(int k=0;k<3;k++) {
        bA[k]=binSearch(so,N,Xs[k],bC[k]);
        lA[k]=linSearch(so,N,Xs[k],lC[k]);
    }
    if(pr) {
        cout<<"===== PART 2 =====\nV = "<<V<<"\n";
        cout<<"Policy A order: ";
        for(int i=0;i<N;i++) cout<<(ord[i]+1)<<" ";
        cout<<"\n";
        cout<<"No Demand     A      B      C\n";
        for(int i=0;i<N;i++) cout<<setw(2)<<(i+1)<<" "<<setw(7)<<dm[i]<<" "
        <<setw(6)<<aA[i]<<" "<<setw(6)<<aB[i]<<" "<<setw(6)<<aC[i]<<"\n";
        cout<<"Measures:  A  B  C\nFULL "<<FA<<" "<<FB<<" "<<FC<<"\nZERO "<<ZA<<" "<<ZB<<" "<<ZC
        <<"\nMIN% "<<MA<<" "<<MB<<" "<<MC<<"\nAVG% "<<AA<<" "<<AB<<" "<<AC<<"\n";
        for(int k=0;k<3;k++)
        cout<<"X"<<(k+1)<<"="<<Xs[k]<<" bin="<<bA[k]<<"("<<bC[k]<<") lin="<<lA[k]<<"("<<lC[k]<<")\n";
    }
    long long S=sigP2(V,N,aA,aB,FA,ZA,MA,AA,FB,ZB,MB,AB,Xs,bA,bC,lA,lC);
    if(pr) cout<<"P2 SIGNATURE = "<<S<<"\n";
    return S;
}
// ============ PART 3 ============
void copyFlags(const int a[],int b[],int M) {
    for(int i=0;i<M;i++) b[i]=a[i];
}
void tryRepl(long long L,int P,const int f[],int M,long long &bL,int &bP,int bc[]) {
    bool b=false;
    if(P>bP)b=true;
    else if(P==bP&&L<bL)b=true;
    if(b) {
        bP=P;
        bL=L;
        copyFlags(f,bc,M);
    }
}
void recV1(int j,int M,long long L,int P,long long Q,const int f[],const long long s[],
const int p[],long long &bL,int &bP,int bc[],long long &c) {
    c++;
    if(j==M) {
        if(L<=Q) tryRepl(L,P,f,M,bL,bP,bc);
        return;
    }
    int f2[MAXN];
    copyFlags(f,f2,M);
    f2[j]=1;
    recV1(j+1,M,L+s[j],P+p[j],Q,f2,s,p,bL,bP,bc,c);
    int f3[MAXN];
    copyFlags(f,f3,M);
    f3[j]=0;
    recV1(j+1,M,L,P,Q,f3,s,p,bL,bP,bc,c);
}
void recV2(int j,int M,long long L,int P,long long Q,const int f[],const long long s[],
const int p[],long long &bL,int &bP,int bc[],long long &c) {
    c++;
    if(j==M) {
        tryRepl(L,P,f,M,bL,bP,bc);
        return;
    }
    if(L+s[j]<=Q) {
        int f2[MAXN];
        copyFlags(f,f2,M);
        f2[j]=1;
        recV2(j+1,M,L+s[j],P+p[j],Q,f2,s,p,bL,bP,bc,c);
    }
    int f3[MAXN];
    copyFlags(f,f3,M);
    f3[j]=0;
    recV2(j+1,M,L,P,Q,f3,s,p,bL,bP,bc,c);
}
void recV3(int j,int M,long long L,int P,long long Q,const int f[],const long long s[],
const int p[],const long long suf[],long long &bL,int &bP,int bc[],long long &c) {
    c++;
    if(P+suf[j]<bP) return;
    if(j==M) {
        tryRepl(L,P,f,M,bL,bP,bc);
        return;
    }
    if(L+s[j]<=Q) {
        int f2[MAXN];
        copyFlags(f,f2,M);
        f2[j]=1;
        recV3(j+1,M,L+s[j],P+p[j],Q,f2,s,p,suf,bL,bP,bc,c);
    }
    int f3[MAXN];
    copyFlags(f,f3,M);
    f3[j]=0;
    recV3(j+1,M,L,P,Q,f3,s,p,suf,bL,bP,bc,c);
}
void runVer(int ver,int M,long long Q,const long long s[],const int p[],const long long suf[],
long long &bL,int &bP,int bc[],long long &c) {
    bL=0;
    bP=0;
    c=0;
    for(int i=0;i<M;i++) bc[i]=0;
    int f[MAXN]= {
        0
    }
    ;
    if(ver==1) recV1(0,M,0,0,Q,f,s,p,bL,bP,bc,c);
    else if(ver==2) recV2(0,M,0,0,Q,f,s,p,bL,bP,bc,c);
    else recV3(0,M,0,0,Q,f,s,p,suf,bL,bP,bc,c);
}
long long sigP3(long long M,const long long s[],const int p[],int bc[],int bP,long long bL,
long long c1,long long c2,long long c3,long long Q4,int b4ch[],int b4P,long long b4L,long long b4c) {
    long long S=0;
    for(int j=0;j<M;j++) {
        addToSig(S,s[j]);
        addToSig(S,p[j]);
    }
    for(int j=0;j<M;j++) if(bc[j]) addToSig(S,j+1);
    addToSig(S,bP);
    addToSig(S,bL);
    addToSig(S,c1);
    addToSig(S,c2);
    addToSig(S,c3);
    addToSig(S,Q4);
    for(int j=0;j<4;j++) if(b4ch[j]) addToSig(S,j+1);
    addToSig(S,b4P);
    addToSig(S,b4L);
    addToSig(S,b4c);
    return S;
}
long long printP3(long long ID,long long M,long long Q,bool pr) {
    long long st;
    startPart(st,ID,3);
    long long s[MAXN];
    int p[MAXN];
    for(int j=0;j<M;j++) {
        s[j]=rnd(st,10,90)*100;
        p[j]=(int)rnd(st,1,9);
    }
    long long suf[MAXN];
    suf[M]=0;
    for(int j=M-1;j>=0;j--) suf[j]=suf[j+1]+p[j];
    long long bL1,bL2,bL3;
    int bP1,bP2,bP3,c1[MAXN],c2[MAXN],c3[MAXN];
    long long k1,k2,k3;
    runVer(1,M,Q,s,p,suf,bL1,bP1,c1,k1);
    runVer(2,M,Q,s,p,suf,bL2,bP2,c2,k2);
    runVer(3,M,Q,s,p,suf,bL3,bP3,c3,k3);
    long long Q4=(s[0]+s[1]+s[2]+s[3])/2;
    long long sv[MAXN];
    for(int j=0;j<MAXN;j++) sv[j]=suf[j];
    suf[4]=0;
    for(int j=3;j>=0;j--) suf[j]=suf[j+1]+p[j];
    long long b4L;
    int b4P,c4[MAXN];
    long long b4c;
    runVer(2,4,Q4,s,p,suf,b4L,b4P,c4,b4c);
    for(int j=0;j<MAXN;j++) suf[j]=sv[j];
    if(pr) {
        cout<<"===== PART 3 =====\nQ="<<Q<<"\n";
        for(int j=0;j<M;j++) cout<<(j+1)<<": "<<s[j]<<" L, p="<<p[j]<<"\n";
        cout<<"Best: ";
        for(int j=0;j<M;j++) if(c2[j]) cout<<(j+1)<<" ";
        cout<<"\n L="<<bL2<<" P="<<bP2<<"\nCalls V1="<<k1<<" V2="<<k2<<" V3="<<k3<<"\n";
        bool same=(bP1==bP2&&bP2==bP3&&bL1==bL2&&bL2==bL3);
        cout<<(same?"SAME ANSWER IN ALL VERSIONS: YES\n":"SAME: NO <-- BUG\n");
        cout<<"Small test V2 req1-4 Q4="<<Q4<<": best ";
        for(int j=0;j<4;j++) if(c4[j]) cout<<(j+1)<<" ";
        cout<<" L="<<b4L<<" P="<<b4P<<" calls="<<b4c<<"\n";
    }
    long long S=sigP3(M,s,p,c2,bP2,bL2,k1,k2,k3,Q4,c4,b4P,b4L,b4c);
    if(pr) cout<<"P3 SIGNATURE = "<<S<<"\n";
    return S;
}
// ============ PART 4 ============
bool inMap(int r,int c,int R,int C) {
    return r>=0&&r<R&&c>=0&&c<C;
}
bool nb4(int r,int c,int d,int &nr,int &nc,int R,int C,bool isRk[][MAXC],const int DR[],const int DC[]) {
    nr=r+DR[d];
    nc=c+DC[d];
    return inMap(nr,nc,R,C)&&!isRk[nr][nc];
}
int flowDir(int r,int c,int R,int C,int h[][MAXC],bool isW[][MAXC],bool isRk[][MAXC],
const int DR[],const int DC[]) {
    if(isW[r][c]) return -1;
    int bd=-1,bh=2000000000;
    for(int d=0;d<4;d++) {
        int nr,nc;
        if(!nb4(r,c,d,nr,nc,R,C,isRk,DR,DC))continue;
        if(h[nr][nc]<bh) {
            bh=h[nr][nc];
            bd=d;
        }
    }
    if(bd==-1||bh>=h[r][c]) return -1;
    return bd;
}
void findSinkMem(int r,int c,int &or_,int &oc,long long &calls,int R,int C,int h[][MAXC],
bool isW[][MAXC],bool isRk[][MAXC],int skR[][MAXC],int skC[][MAXC],const int DR[],const int DC[]) {
    calls++;
    if(skR[r][c]!=-1) {
        or_=skR[r][c];
        oc=skC[r][c];
        return;
    }
    if(isW[r][c]) {
        skR[r][c]=r;
        skC[r][c]=c;
        or_=r;
        oc=c;
        return;
    }
    int bd=-1,bh=2000000000;
    for(int d=0;d<4;d++) {
        int nr,nc;
        if(!nb4(r,c,d,nr,nc,R,C,isRk,DR,DC))continue;
        if(h[nr][nc]<bh) {
            bh=h[nr][nc];
            bd=d;
        }
    }
    if(bd==-1||bh>=h[r][c]) {
        skR[r][c]=r;
        skC[r][c]=c;
        or_=r;
        oc=c;
        return;
    }
    int nr=r+DR[bd],nc=c+DC[bd],sr,sc;
    findSinkMem(nr,nc,sr,sc,calls,R,C,h,isW,isRk,skR,skC,DR,DC);
    skR[r][c]=sr;
    skC[r][c]=sc;
    or_=sr;
    oc=sc;
}
void findSinkNoMem(int r,int c,int &or_,int &oc,long long &calls,int R,int C,int h[][MAXC],
bool isW[][MAXC],bool isRk[][MAXC],const int DR[],const int DC[]) {
    calls++;
    if(isW[r][c]) {
        or_=r;
        oc=c;
        return;
    }
    int bd=-1,bh=2000000000;
    for(int d=0;d<4;d++) {
        int nr,nc;
        if(!nb4(r,c,d,nr,nc,R,C,isRk,DR,DC))continue;
        if(h[nr][nc]<bh) {
            bh=h[nr][nc];
            bd=d;
        }
    }
    if(bd==-1||bh>=h[r][c]) {
        or_=r;
        oc=c;
        return;
    }
    int nr=r+DR[bd],nc=c+DC[bd],sr,sc;
    findSinkNoMem(nr,nc,sr,sc,calls,R,C,h,isW,isRk,DR,DC);
    or_=sr;
    oc=sc;
}
void buildMap4(long long ID,long long R,long long C,long long SM,long long KW,long long KB,
int &P4R,int &P4C,int h[][MAXC],bool isW[][MAXC],bool isRk[][MAXC],int rain[][MAXC]) {
    long long st;
    startPart(st,ID,4);
    P4R=(int)R;
    P4C=(int)C;
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) h[i][j]=(int)rnd(st,0,499);
    for(int rd=0;rd<SM;rd++) {
        int tmp[MAXR][MAXC];
        for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
            long long sm=h[i][j];
            int ct=1;
            if(i>0) {
                sm+=h[i-1][j];
                ct++;
            }
            if(j<P4C-1) {
                sm+=h[i][j+1];
                ct++;
            }
            if(i<P4R-1) {
                sm+=h[i+1][j];
                ct++;
            }
            if(j>0) {
                sm+=h[i][j-1];
                ct++;
            }
            tmp[i][j]=(int)(sm/ct);
        }
        for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) h[i][j]=tmp[i][j];
    }
    int cr=(int)rnd(st,0,P4R-1),cc=(int)rnd(st,0,P4C-1);
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) h[i][j]+=12*(int)(myAbs(i-cr)+myAbs(j-cc));
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        isW[i][j]=false;
        isRk[i][j]=false;
    }
    for(int k=0;k<KW;k++) {
        int r,c;
        do {
            r=(int)rnd(st,0,P4R-1);
            c=(int)rnd(st,0,P4C-1);
        }
        while(isW[r][c]||isRk[r][c]);
        isW[r][c]=true;
    }
    for(int k=0;k<KB;k++) {
        int r,c;
        do {
            r=(int)rnd(st,0,P4R-1);
            c=(int)rnd(st,0,P4C-1);
        }
        while(isW[r][c]||isRk[r][c]);
        isRk[r][c]=true;
    }
    int sr=(int)rnd(st,0,P4R-1),sc=(int)rnd(st,0,P4C-1),P=(int)rnd(st,60,120);
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        int v=P-6*(int)(myAbs(i-sr)+myAbs(j-sc));
        rain[i][j]=(v<0||isRk[i][j])?0:v;
    }
}
void computeBasins(int P4R,int P4C,int h[][MAXC],bool isW[][MAXC],bool isRk[][MAXC],int rain[][MAXC],
int skR[][MAXC],int skC[][MAXC],int basinId[][MAXC],int &nB,int bsSR[],int bsSC[],int bsH[],
bool bsW[],long long bsCells[],long long bsWater[],char bsName[],long long &cM,long long &cN,long long DIR) {
    int DR[4],DC[4];
    char AR[4];
    dirOrder(DIR,DR,DC,AR);
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        skR[i][j]=-1;
        skC[i][j]=-1;
        basinId[i][j]=-1;
    }
    cM=0;
    cN=0;
    int kR[1000],kC[1000],nk=0;
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        if(isRk[i][j])continue;
        int sr,sc;
        findSinkMem(i,j,sr,sc,cM,P4R,P4C,h,isW,isRk,skR,skC,DR,DC);
        if(sr==i&&sc==j) {
            kR[nk]=sr;
            kC[nk]=sc;
            nk++;
        }
    }
    nB=0;
    for(int k=0;k<nk;k++) {
        bool fd=false;
        for(int b=0;b<nB;b++) if(bsSR[b]==kR[k]&&bsSC[b]==kC[k]) {
            fd=true;
            break;
        }
        if(!fd) {
            bsSR[nB]=kR[k];
            bsSC[nB]=kC[k];
            bsH[nB]=h[kR[k]][kC[k]];
            bsW[nB]=isW[kR[k]][kC[k]];
            bsCells[nB]=0;
            bsWater[nB]=0;
            nB++;
        }
    }
    for(int i=0;i<nB-1;i++) {
        int b=i;
        for(int j=i+1;j<nB;j++) {
            bool sw=false;
            if(bsH[j]<bsH[b]) sw=true;
            else if(bsH[j]==bsH[b]) {
                if(bsSR[j]<bsSR[b]) sw=true;
                else if(bsSR[j]==bsSR[b]&&bsSC[j]<bsSC[b]) sw=true;
            }
            if(sw) b=j;
        }
        if(b!=i) {
            int t;
            t=bsSR[i];
            bsSR[i]=bsSR[b];
            bsSR[b]=t;
            t=bsSC[i];
            bsSC[i]=bsSC[b];
            bsSC[b]=t;
            t=bsH[i];
            bsH[i]=bsH[b];
            bsH[b]=t;
            bool tw=bsW[i];
            bsW[i]=bsW[b];
            bsW[b]=tw;
        }
    }
    for(int b=0;b<nB;b++) bsName[b]=(b<26)?(char)('A'+b):(char)('a'+(b-26));
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        if(isRk[i][j])continue;
        int sr=skR[i][j],sc=skC[i][j];
        for(int b=0;b<nB;b++) if(bsSR[b]==sr&&bsSC[b]==sc) {
            basinId[i][j]=b;
            break;
        }
    }
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        if(isRk[i][j])continue;
        int b=basinId[i][j];
        bsCells[b]++;
        bsWater[b]+=(long long)rain[i][j]*200;
    }
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        if(isRk[i][j])continue;
        int sr,sc;
        findSinkNoMem(i,j,sr,sc,cN,P4R,P4C,h,isW,isRk,DR,DC);
    }
}
long long sigP4(int P4R,int P4C,int h[][MAXC],bool isRk[][MAXC],int basinId[][MAXC],int nB,
int bsSR[],int bsSC[],long long bsCells[],long long bsWater[],char bsName[],long long cM,long long cN) {
    long long S=0;
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) addToSig(S,h[i][j]);
    for(int i=0;i<P4R;i++) for(int j=0;j<P4C;j++) {
        int v=isRk[i][j]?35:(int)(unsigned char)bsName[basinId[i][j]];
        addToSig(S,v);
    }
    for(int b=0;b<nB;b++) {
        addToSig(S,bsSR[b]);
        addToSig(S,bsSC[b]);
        addToSig(S,bsCells[b]);
        addToSig(S,bsWater[b]);
    }
    addToSig(S,cM);
    addToSig(S,cN);
    return S;
}
long long printP4(long long ID,long long R,long long C,long long SM,long long DIR,long long KW,long long KB,bool pr) {
    int P4R,P4C;
    int h[MAXR][MAXC];
    bool isW[MAXR][MAXC],isRk[MAXR][MAXC];
    int rain[MAXR][MAXC];
    int skR[MAXR][MAXC],skC[MAXR][MAXC],basinId[MAXR][MAXC];
    int nB;
    int bsSR[100],bsSC[100],bsH[100];
    bool bsW[100];
    long long bsCells[100],bsWater[100];
    char bsName[100];
    long long cM,cN;
    buildMap4(ID,R,C,SM,KW,KB,P4R,P4C,h,isW,isRk,rain);
    computeBasins(P4R,P4C,h,isW,isRk,rain,skR,skC,basinId,nB,bsSR,bsSC,bsH,bsW,bsCells,bsWater,bsName,cM,cN,DIR);
    if(pr) {
        int DR[4],DC[4];
        char AR[4];
        dirOrder(DIR,DR,DC,AR);
        cout<<"===== PART 4 =====\nHEIGHTS:\n";
        for(int i=0;i<P4R;i++) {
            for(int j=0;j<P4C;j++) cout<<setw(5)<<h[i][j];
            cout<<"\n";
        }
        cout<<"FLOW:\n";
        for(int i=0;i<P4R;i++) {
            for(int j=0;j<P4C;j++) {
                int d=flowDir(i,j,P4R,P4C,h,isW,isRk,DR,DC);
                char ch=isRk[i][j]?'#':isW[i][j]?'W':(d==-1?'o':AR[d]);
                cout<<ch;
            }
            cout<<"\n";
        }
        cout<<"BASINS:\n";
        for(int i=0;i<P4R;i++) {
            for(int j=0;j<P4C;j++) cout<<(isRk[i][j]?'#':bsName[basinId[i][j]]);
            cout<<"\n";
        }
        cout<<"BASIN TABLE:\n";
        for(int b=0;b<nB;b++) cout<<" "<<bsName[b]<<" sink("<<bsSR[b]<<","<<bsSC[b]<<") h="<<bsH[b]
        <<" "<<(bsW[b]?"WELL":"NATURAL")<<" cells="<<bsCells[b]<<" water="<<bsWater[b]<<"\n";
        cout<<"callsMem="<<cM<<" callsNoMem="<<cN<<"\n";
    }
    long long S=sigP4(P4R,P4C,h,isRk,basinId,nB,bsSR,bsSC,bsCells,bsWater,bsName,cM,cN);
    if(pr) cout<<"P4 SIGNATURE = "<<S<<"\n";
    return S;
}
// ============ PART 5 ============
void matMulMod(int X[][MAXN],int Y[][MAXN],int Z[][MAXN],int n,long long &mc) {
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) {
        long long s=0;
        for(int k=0;k<n;k++) {
            s+=(long long)X[i][k]*Y[k][j];
            s%=MOD5;
        }
        Z[i][j]=(int)s;
    }
    mc++;
}
void powerM1(int W[][MAXN],int A[][MAXN],int n,int K,long long &mc) {
    int tmp[MAXN][MAXN];
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) W[i][j]=A[i][j];
    mc=0;
    for(int s=1;s<K;s++) {
        matMulMod(W,A,tmp,n,mc);
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) W[i][j]=tmp[i][j];
    }
}
void powerRec(int M[][MAXN],int k,int R[][MAXN],int n,long long &mc) {
    if(k==1) {
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) R[i][j]=M[i][j];
        return;
    }
    int H[MAXN][MAXN],P[MAXN][MAXN];
    powerRec(M,k/2,H,n,mc);
    matMulMod(H,H,P,n,mc);
    if(k&1) {
        int Q[MAXN][MAXN];
        matMulMod(P,M,Q,n,mc);
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) R[i][j]=Q[i][j];
    }
    else for(int i=0;i<n;i++) for(int j=0;j<n;j++) R[i][j]=P[i][j];
}
long long det(int m[][MAXN],int s,long long &calls) {
    calls++;
    if(s==1) return m[0][0];
    long long tot=0;
    int sub[MAXN][MAXN];
    for(int col=0;col<s;col++) {
        for(int i=1;i<s;i++) {
            int cc=0;
            for(int j=0;j<s;j++) {
                if(j==col) continue;
                sub[i-1][cc++]=m[i][j];
            }
        }
        long long d=det(sub,s-1,calls);
        long long t=(long long)m[0][col]*d;
        if(col&1) tot-=t;
        else tot+=t;
    }
    return tot;
}
long long plansByDet(int A[][MAXN],int n,long long &dc) {
    int L[MAXN][MAXN];
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) L[i][j]=0;
    for(int i=0;i<n;i++) {
        int dg=0;
        for(int j=0;j<n;j++) if(A[i][j]) dg++;
        L[i][i]=dg;
        for(int j=0;j<n;j++) if(i!=j&&A[i][j]) L[i][j]=-1;
    }
    int M[MAXN][MAXN];
    int s=n-1;
    for(int i=0;i<s;i++) for(int j=0;j<s;j++) M[i][j]=L[i][j];
    dc=0;
    if(s==0) return 1;
    return det(M,s,dc);
}
void visitDFS(int u,bool vis[][MAXN],bool seen[],int n) {
    seen[u]=true;
    for(int v=0;v<n;v++) if(vis[u][v]&&!seen[v]) visitDFS(v,vis,seen,n);
}
bool isConn(const int idx[],int cnt,int pu[],int pv[],int n) {
    bool vis[MAXN][MAXN];
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) vis[i][j]=false;
    for(int t=0;t<cnt;t++) {
        int u=pu[idx[t]],v=pv[idx[t]];
        vis[u][v]=vis[v][u]=true;
    }
    bool sn[MAXN];
    for(int i=0;i<n;i++) sn[i]=false;
    visitDFS(0,vis,sn,n);
    for(int i=0;i<n;i++) if(!sn[i]) return false;
    return true;
}
void choosePipes(int st,int need,int cnt,int idx[],int np,int pu[],int pv[],int n,long long &gc,long long &pf) {
    if(cnt==need) {
        gc++;
        if(isConn(idx,cnt,pu,pv,n)) pf++;
        return;
    }
    for(int i=st;i<np;i++) {
        if(np-i<need-cnt) break;
        idx[cnt]=i;
        choosePipes(i+1,need,cnt+1,idx,np,pu,pv,n,gc,pf);
    }
}
void buildNetwork(long long ID,int &n,int &K,int A[][MAXN],int pu[],int pv[],int &np) {
    long long st;
    startPart(st,ID,5);
    n=(int)(6+(ID/7)%3);
    K=(int)(20+ID%11);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=0;
    for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) {
        long long r=rnd(st,1,100);
        if(r<=40) A[u][v]=A[v][u]=1;
    }
    for(int v=1;v<n;v++) {
        bool h=false;
        for(int u=0;u<v;u++) if(A[u][v]) {
            h=true;
            break;
        }
        if(!h) A[v-1][v]=A[v][v-1]=1;
    }
    np=0;
    for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(A[u][v]) {
        pu[np]=u;
        pv[np]=v;
        np++;
    }
}
long long sigP5(int n,int np,int pu[],int pv[],int W[][MAXN],long long m1,long long m2,long long pd,
long long dc,long long gc,long long pf) {
    long long S=0;
    addToSig(S,n);
    addToSig(S,np);
    for(int p=0;p<np;p++) {
        addToSig(S,pu[p]);
        addToSig(S,pv[p]);
    }
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) addToSig(S,W[i][j]);
    addToSig(S,m1);
    addToSig(S,m2);
    addToSig(S,pd);
    addToSig(S,dc);
    addToSig(S,gc);
    addToSig(S,pf);
    return S;
}
long long printP5(long long ID,bool pr) {
    int n,K,A[MAXN][MAXN],pu[MAXP],pv[MAXP],np;
    buildNetwork(ID,n,K,A,pu,pv,np);
    int W1[MAXN][MAXN],W2[MAXN][MAXN];
    long long m1,m2;
    powerM1(W1,A,n,K,m1);
    m2=0;
    powerRec(A,K,W2,n,m2);
    long long dc;
    long long pd=plansByDet(A,n,dc);
    long long gc=0,pf=0;
    int idx[MAXP];
    choosePipes(0,n-1,0,idx,np,pu,pv,n,gc,pf);
    if(pr) {
        cout<<"===== PART 5 =====\nNR="<<n<<" K="<<K<<" pipes="<<np<<"\n";
        cout<<"Pipe list:";
        for(int p=0;p<np;p++) cout<<" "<<(char)('A'+pu[p])<<(char)('A'+pv[p]);
        cout<<"\n";
        cout<<"Matrix A:\n   ";
        for(int j=0;j<n;j++) cout<<(char)('A'+j)<<" ";
        cout<<"\n";
        for(int i=0;i<n;i++) {
            cout<<(char)('A'+i)<<"  ";
            for(int j=0;j<n;j++) cout<<A[i][j]<<" ";
            cout<<"\n";
        }
        cout<<"Diagonal of A^2:";
        for(int i=0;i<n;i++) {
            int d=0;
            for(int k=0;k<n;k++) d+=A[i][k];
            cout<<" "<<d;
        }
        cout<<"\n";
        cout<<"Matrix W=A^"<<K<<":\n   ";
        for(int j=0;j<n;j++) cout<<(char)('A'+j)<<"     ";
        cout<<"\n";
        for(int i=0;i<n;i++) {
            cout<<(char)('A'+i)<<"  ";
            for(int j=0;j<n;j++) cout<<setw(6)<<W1[i][j]<<" ";
            cout<<"\n";
        }
        bool sm=true;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(W1[i][j]!=W2[i][j]) sm=false;
        cout<<"Methods agree: "<<(sm?"YES":"NO")<<"\nMultiplications: Method1="<<m1<<" Method2="<<m2<<"\n";
        cout<<"Plans by determinant="<<pd<<" (det calls="<<dc<<")\nPlans by groups="<<pf<<" (groups checked="<<gc<<")\n";
        cout<<(pd==pf?"PLANS MATCH":"PLANS DIFFER <-- BUG")<<"\n";
    }
    long long S=sigP5(n,np,pu,pv,W1,m1,m2,pd,dc,gc,pf);
    if(pr) cout<<"P5 SIGNATURE = "<<S<<"\n";
    return S;
}
// ============ PART 6 ============
void buildReport(long long ID,int P4R,int P4C,bool isRk[][MAXC],int basinId[][MAXC],char bsName[],
char report[],int &repLen) {
    repLen=0;
    char pre[20]="KAREZ";
    int k=6;
    long long id=ID;
    char dg[6];
    for(int i=5;i>=0;i--) {
        dg[i]=(char)('0'+id%10);
        id/=10;
    }
    for(int i=0;i<6;i++) pre[k++]=dg[i];
    pre[k++]=':';
    pre[k]='\0';
    for(int i=0;i<k;i++) report[repLen++]=pre[i];
    for(int i=0;i<P4R;i++) {
        if(i>0) report[repLen++]='/';
        int j=0;
        while(j<P4C) {
            char c=isRk[i][j]?'#':bsName[basinId[i][j]];
            int ct=1;
            while(j+ct<P4C) {
                char d=isRk[i][j+ct]?'#':bsName[basinId[i][j+ct]];
                if(d!=c) break;
                ct++;
            }
            if(ct>1) {
                char tmp[12];
                int t=0,cc=ct;
                while(cc>0) {
                    tmp[t++]=(char)('0'+cc%10);
                    cc/=10;
                }
                for(int x=t-1;x>=0;x--) report[repLen++]=tmp[x];
            }
            report[repLen++]=c;
            j+=ct;
        }
    }
    report[repLen]='\0';
}
long long hashReport(const char r[],int n) {
    long long h=0;
    for(int i=0;i<n;i++) h=(h*131+(long long)(unsigned char)r[i])%HASHMOD;
    return h;
}
void decodeRow(const char *row,int len,char out[],int &outLen) {
    outLen=0;
    int i=0;
    while(i<len && outLen<MAXC-1) {
        if(row[i]>='0'&&row[i]<='9') {
            int ct=0;
            while(i<len&&row[i]>='0'&&row[i]<='9') {
                ct=ct*10+(row[i]-'0');
                i++;
            }
            if(i<len) {
                for(int k=0;k<ct && outLen<MAXC-1;k++) out[outLen++]=row[i];
                i++;
            }
        }
        else {
            out[outLen++]=row[i];
            i++;
        }
    }
    out[outLen]='\0';
}
void computeSupply(long long N,int P4R,int P4C,bool isRk[][MAXC],int basinId[][MAXC],int nB,
long long bsWater[],char bsName[],long long dm[],int lr[],int lc[],long long got[],
char mb[],bool cut[]) {
    for(int i=0;i<N;i++) {
        int r=(int)((long long)lr[i]*P4R/100), c=(int)((long long)lc[i]*P4C/100);
        if(r>=P4R) r=P4R-1;
        if(c>=P4C) c=P4C-1;
        if(isRk[r][c]) {
            cut[i]=true;
            mb[i]='#';
            got[i]=0;
        }
        else {
            cut[i]=false;
            int b=basinId[r][c];
            mb[i]=bsName[b];
            got[i]=-1;
        }
    }
    for(int b=0;b<nB;b++) {
        long long td=0,tw=bsWater[b];
        int cnt=0;
        for(int i=0;i<N;i++) if(!cut[i]&&mb[i]==bsName[b]) {
            td+=dm[i];
            cnt++;
        }
        if(cnt==0) continue;
        if(td<=tw) {
            for(int i=0;i<N;i++) if(!cut[i]&&mb[i]==bsName[b]) got[i]=dm[i];
        }
        else {
            long long rem[MAXN];
            int ids[MAXN],m=0;
            for(int i=0;i<N;i++) if(!cut[i]&&mb[i]==bsName[b]) ids[m++]=i;
            for(int k=0;k<m;k++) {
                int i=ids[k];
                got[i]=(tw*dm[i])/td;
                rem[k]=(tw*dm[i])%td;
            }
            long long sb=0;
            for(int k=0;k<m;k++) sb+=got[ids[k]];
            long long L=tw-sb;
            for(int a=0;a<m-1;a++) {
                int bi=a;
                for(int c2=a+1;c2<m;c2++) if(rem[c2]>rem[bi]||(rem[c2]==rem[bi]&&ids[c2]<ids[bi])) bi=c2;
                if(bi!=a) {
                    int t=ids[a];
                    ids[a]=ids[bi];
                    ids[bi]=t;
                    long long tr=rem[a];
                    rem[a]=rem[bi];
                    rem[bi]=tr;
                }
            }
            for(long long k=0;k<L;k++) got[ids[k]]++;
        }
    }
}
long long sigP6(int repLen,int sms,long long hash,long long N,char mb[],long long got[],
long long dl,long long lw) {
    long long S=0;
    addToSig(S,repLen);
    addToSig(S,sms);
    addToSig(S,hash);
    for(int i=0;i<N;i++) {
        addToSig(S,(long long)(unsigned char)mb[i]);
        addToSig(S,got[i]);
    }
    addToSig(S,dl);
    addToSig(S,lw);
    return S;
}
long long printP6(long long ID,long long N,long long R,long long C,long long SM,long long DIR,
long long KW,long long KB,long long dm[],int lr[],int lc[],char l1[],char l2[],int nu[],bool pr) {
    int P4R,P4C;
    int h[MAXR][MAXC];
    bool isW[MAXR][MAXC],isRk[MAXR][MAXC];
    int rain[MAXR][MAXC];
    int skR[MAXR][MAXC],skC[MAXR][MAXC],basinId[MAXR][MAXC];
    int nB;
    int bsSR[100],bsSC[100],bsH[100];
    bool bsW[100];
    long long bsCells[100],bsWater[100];
    char bsName[100];
    long long cM,cN;
    buildMap4(ID,R,C,SM,KW,KB,P4R,P4C,h,isW,isRk,rain);
    computeBasins(P4R,P4C,h,isW,isRk,rain,skR,skC,basinId,nB,bsSR,bsSC,bsH,bsW,bsCells,bsWater,bsName,cM,cN,DIR);
    char report[5000];
    int repLen;
    buildReport(ID,P4R,P4C,isRk,basinId,bsName,report,repLen);
    int sms=(repLen+159)/160;
    long long hs=hashReport(report,repLen);
    bool ok=true;
    int i=0;
    while(report[i]&&report[i]!=':') i++;
    if(report[i]==':') i++;
    for(int r=0;r<P4R;r++) {
        int st=i;
        while(report[i]&&report[i]!='/') i++;
        int rl;
        char row[MAXC];
        decodeRow(report+st,i-st,row,rl);
        if(rl!=P4C) ok=false;
        for(int c=0;c<rl&&c<P4C;c++) {
            char e=isRk[r][c]?'#':bsName[basinId[r][c]];
            if(row[c]!=e) ok=false;
        }
        if(report[i]=='/') i++;
    }
    long long got[MAXN];
    char mb[MAXN];
    bool cut[MAXN];
    computeSupply(N,P4R,P4C,isRk,basinId,nB,bsWater,bsName,dm,lr,lc,got,mb,cut);
    long long dl=0,lw=0;
    int nCut=0;
    for(int k=0;k<N;k++) if(!cut[k]) dl+=got[k];
    else nCut++;
    for(int b=0;b<nB;b++) {
        long long u=0;
        for(int k=0;k<N;k++) if(!cut[k]&&mb[k]==bsName[b]) u+=got[k];
        lw+=bsWater[b]-u;
    }
    if(pr) {
        cout<<"===== PART 6 =====\nReport: "<<report<<"\n";
        cout<<"Length="<<repLen<<" SMS="<<sms<<" hash="<<hs<<"\n";
        cout<<"ROUND TRIP: "<<(ok?"OK":"FAILED")<<"\n";
        cout<<"No  Code   Basin Demand    Got     Percent\n";
        for(int k=0;k<N;k++) {
            char c[8];
            buildCode(l1[k],l2[k],nu[k],c);
            long long pct=cut[k]?0:got[k]*100/dm[k];
            cout<<setw(2)<<(k+1)<<"  "<<c<<"   "<<mb[k]<<"   "<<setw(6)<<dm[k]
            <<"  "<<setw(7)<<(cut[k]?0:got[k])<<"   "<<pct<<"%\n";
        }
        cout<<"Delivered="<<dl<<" cut off="<<nCut<<" water left="<<lw<<"\n";
    }
    long long S=sigP6(repLen,sms,hs,N,mb,got,dl,lw);
    if(pr) cout<<"P6 SIGNATURE = "<<S<<"\n";
    return S;
}
// ============ FINAL + HELPERS ============
void printFinal(long long p0,long long p1,long long p2,long long p3,long long p4,long long p5,long long p6) {
    long long S=0;
    addToSig(S,p0);
    addToSig(S,p1);
    addToSig(S,p2);
    addToSig(S,p3);
    addToSig(S,p4);
    addToSig(S,p5);
    addToSig(S,p6);
    cout<<"FINAL = "<<S<<"\n";
}
void printHelp() {
    cout<<"Commands: ID n | PARAMS | PEOPLE | SHARE | TANKER | MAP | PIPES | REPORT\n";
    cout<<"          FIND code | TESTMAP r c | TESTPIPES n m | ALL | SIGN | HELP | QUIT\n";
}
int findCode(long long N,char l1[],char l2[],int nu[],const char *code,int &comps) {
    comps=0;
    char w[8];
    myCpy(w,code);
    myUpper(w);
    if(myLen(w)!=6||w[2]!='-') return -1;
    for(int i=0;i<N;i++) {
        comps++;
        char h[8];
        buildCode(l1[i],l2[i],nu[i],h);
        if(myCmp(h,w)==0) return i;
    }
    return -1;
}
// ============ COMMAND HANDLERS ============
bool hID(char w[][101],int nw,bool &haveID,long long &ID,long long &N,long long &PCT,long long &VAR,
long long &M,long long &Q,long long &R,long long &C,long long &SM,long long &DIR,long long &KW,
long long &KB,long long &NR,long long &K,long long &D,char ty[],int tn[],long long sz[],
char l1[],char l2[],int nu[],int lr[],int lc[],long long dm[]) {
    if(nw<2) {
        cout<<"ERROR: missing value\n";
        return true;
    }
    long long v;
    if(!myToNum(w[1],v)) {
        cout<<"ERROR: bad number\n";
        return true;
    }
    if(v<0||v>999999) {
        cout<<"ERROR: ID must be from 0 to 999999\n";
        return true;
    }
    ID=v;
    haveID=true;
    computeParams(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K);
    buildMohallas(ID,N,ty,tn,sz,l1,l2,nu,lr,lc,dm,D);
    printP0(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,true);
    return true;
}
bool hFind(char w[][101],int nw,long long N,char l1[],char l2[],int nu[]) {
    if(nw<2) {
        cout<<"ERROR: missing value\n";
        return true;
    }
    int cc;
    int ix=findCode(N,l1,l2,nu,w[1],cc);
    if(ix<0) cout<<"FIND "<<w[1]<<": not found ("<<cc<<" comparisons)\n";
    else {
        char c[8];
        buildCode(l1[ix],l2[ix],nu[ix],c);
        cout<<"FIND "<<w[1]<<": mohalla "<<(ix+1)<<" "<<c<<" ("<<cc<<" comparisons)\n";
    }
    return true;
}
bool hTestMap(char w[][101],int nw,long long DIR) {
    if(nw<3) {
        cout<<"ERROR: missing value\n";
        return true;
    }
    long long rr,ccc;
    if(!myToNum(w[1],rr)||!myToNum(w[2],ccc)) {
        cout<<"ERROR: bad number\n";
        return true;
    }
    int TR=(int)rr,TC=(int)ccc;
    int h[MAXR][MAXC];
    bool isW[MAXR][MAXC],isRk[MAXR][MAXC];
    int rain[MAXR][MAXC];
    int skR[MAXR][MAXC],skC[MAXR][MAXC],basinId[MAXR][MAXC];
    int nB;
    int bsSR[100],bsSC[100],bsH[100];
    bool bsW[100];
    long long bsCells[100],bsWater[100];
    char bsName[100];
    long long cM,cN;
    for(int i=0;i<TR;i++) for(int j=0;j<TC;j++) {
        cin>>h[i][j];
        isW[i][j]=false;
        isRk[i][j]=false;
        rain[i][j]=0;
    }
    char tl[256];
    cin.getline(tl,256);
    computeBasins(TR,TC,h,isW,isRk,rain,skR,skC,basinId,nB,bsSR,bsSC,bsH,bsW,bsCells,bsWater,bsName,cM,cN,DIR);
    int DR[4],DC[4];
    char AR[4];
    dirOrder(DIR,DR,DC,AR);
    cout<<"TESTMAP FLOW:\n";
    for(int i=0;i<TR;i++) {
        for(int j=0;j<TC;j++) {
            int d=flowDir(i,j,TR,TC,h,isW,isRk,DR,DC);
            char ch=isRk[i][j]?'#':isW[i][j]?'W':(d==-1?'o':AR[d]);
            cout<<ch;
        }
        cout<<"\n";
    }
    cout<<"TESTMAP BASINS:\n";
    for(int i=0;i<TR;i++) {
        for(int j=0;j<TC;j++) cout<<(isRk[i][j]?'#':bsName[basinId[i][j]]);
        cout<<"\n";
    }
    cout<<"callsMem="<<cM<<" callsNoMem="<<cN<<"\n";
    return true;
}
bool hTestPipes(char w[][101],int nw) {
    if(nw<3) {
        cout<<"ERROR: missing value\n";
        return true;
    }
    long long nn,mm;
    if(!myToNum(w[1],nn)||!myToNum(w[2],mm)) {
        cout<<"ERROR: bad number\n";
        return true;
    }
    int n=(int)nn,m=(int)mm,A[MAXN][MAXN],pu[MAXP],pv[MAXP],np=0;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) A[i][j]=0;
    for(int t=0;t<m;t++) {
        char a,b;
        cin>>a>>b;
        int u=(a>='a'?a-32:a)-'A',v=(b>='a'?b-32:b)-'A';
        A[u][v]=A[v][u]=1;
    }
    char tl[256];
    cin.getline(tl,256);
    for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(A[u][v]) {
        pu[np]=u;
        pv[np]=v;
        np++;
    }
    long long dc;
    long long pd=plansByDet(A,n,dc);
    long long gc=0,pf=0;
    int idx[MAXP];
    choosePipes(0,n-1,0,idx,np,pu,pv,n,gc,pf);
    cout<<"TESTPIPES n="<<n<<" m="<<np<<" det="<<pd<<" (calls "<<dc<<") groups="<<pf<<" (checked "<<gc<<")\n";
    return true;
}
void hAll(long long ID,long long N,long long PCT,long long VAR,long long M,long long Q,long long R,
long long C,long long SM,long long DIR,long long KW,long long KB,long long NR,long long K,
long long D,char ty[],int tn[],long long sz[],char l1[],char l2[],int nu[],int lr[],int lc[],long long dm[]) {
    long long s0=printP0(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,true);
    long long s1=printP1(N,ty,tn,sz,l1,l2,nu,lr,lc,dm,D,true);
    long long s2=printP2(N,PCT,VAR,tn,dm,D,true);
    long long s3=printP3(ID,M,Q,true);
    long long s4=printP4(ID,R,C,SM,DIR,KW,KB,true);
    long long s5=printP5(ID,true);
    long long s6=printP6(ID,N,R,C,SM,DIR,KW,KB,dm,lr,lc,l1,l2,nu,true);
    printFinal(s0,s1,s2,s3,s4,s5,s6);
}
void hSign(long long ID,long long N,long long PCT,long long VAR,long long M,long long Q,long long R,
long long C,long long SM,long long DIR,long long KW,long long KB,long long NR,long long K,
long long D,char ty[],int tn[],long long sz[],char l1[],char l2[],int nu[],int lr[],int lc[],long long dm[]) {
    long long s0=printP0(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,false);
    long long s1=printP1(N,ty,tn,sz,l1,l2,nu,lr,lc,dm,D,false);
    long long s2=printP2(N,PCT,VAR,tn,dm,D,false);
    long long s3=printP3(ID,M,Q,false);
    long long s4=printP4(ID,R,C,SM,DIR,KW,KB,false);
    long long s5=printP5(ID,false);
    long long s6=printP6(ID,N,R,C,SM,DIR,KW,KB,dm,lr,lc,l1,l2,nu,false);
    cout<<"P0 = "<<s0<<"\nP1 = "<<s1<<"\nP2 = "<<s2<<"\nP3 = "<<s3<<"\n";
    cout<<"P4 = "<<s4<<"\nP5 = "<<s5<<"\nP6 = "<<s6<<"\n";
    printFinal(s0,s1,s2,s3,s4,s5,s6);
}
// ============ COMMAND LOOP ============
bool runCommand(char *line,bool &haveID,long long &ID,long long &N,long long &PCT,long long &VAR,
long long &M,long long &Q,long long &R,long long &C,long long &SM,long long &DIR,long long &KW,
long long &KB,long long &NR,long long &K,char ty[],int tn[],long long sz[],char l1[],char l2[],
int nu[],int lr[],int lc[],long long dm[],long long &D) {
    cout<<">> "<<line<<"\n";
    char w[8][101];
    int nw=mySplit(line,w,8);
    if(nw==0) return true;
    myUpper(w[0]);
    if(myCmp(w[0],"QUIT")==0) return false;
    if(myCmp(w[0],"HELP")==0) {
        printHelp();
        return true;
    }
    if(myCmp(w[0],"ID")==0) return hID(w,nw,haveID,ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,D,ty,tn,sz,l1,l2,nu,lr,lc,dm);
    if(!haveID) {
        cout<<"ERROR: give ID first\n";
        return true;
    }
    if(myCmp(w[0],"PARAMS")==0) {
        printP0(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,true);
        return true;
    }
    if(myCmp(w[0],"PEOPLE")==0) {
        printP1(N,ty,tn,sz,l1,l2,nu,lr,lc,dm,D,true);
        return true;
    }
    if(myCmp(w[0],"SHARE")==0) {
        printP2(N,PCT,VAR,tn,dm,D,true);
        return true;
    }
    if(myCmp(w[0],"TANKER")==0) {
        printP3(ID,M,Q,true);
        return true;
    }
    if(myCmp(w[0],"MAP")==0) {
        printP4(ID,R,C,SM,DIR,KW,KB,true);
        return true;
    }
    if(myCmp(w[0],"PIPES")==0) {
        printP5(ID,true);
        return true;
    }
    if(myCmp(w[0],"REPORT")==0) {
        printP6(ID,N,R,C,SM,DIR,KW,KB,dm,lr,lc,l1,l2,nu,true);
        return true;
    }
    if(myCmp(w[0],"FIND")==0) return hFind(w,nw,N,l1,l2,nu);
    if(myCmp(w[0],"TESTMAP")==0) return hTestMap(w,nw,DIR);
    if(myCmp(w[0],"TESTPIPES")==0) return hTestPipes(w,nw);
    if(myCmp(w[0],"ALL")==0) {
        hAll(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,D,ty,tn,sz,l1,l2,nu,lr,lc,dm);
        return true;
    }
    if(myCmp(w[0],"SIGN")==0) {
        hSign(ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,D,ty,tn,sz,l1,l2,nu,lr,lc,dm);
        return true;
    }
    cout<<"ERROR: unknown command\n";
    return true;
}
int main() {
    cout<<"KAREZ-26 by <YOUR FULL NAME>, CMS ID 604355\n";
    bool haveID=false;
    long long ID=0;
    long long N=0,PCT=0,VAR=0,M=0,Q=0,R=0,C=0,SM=0,DIR=0,KW=0,KB=0,NR=0,K=0;
    char ty[MAXN];
    int tn[MAXN];
    long long sz[MAXN];
    char l1[MAXN],l2[MAXN];
    int nu[MAXN],lr[MAXN],lc[MAXN];
    long long dm[MAXN],D=0;
    char line[101];
    bool go=true;
    while(go && cin.getline(line,101))
    go=runCommand(line,haveID,ID,N,PCT,VAR,M,Q,R,C,SM,DIR,KW,KB,NR,K,
    ty,tn,sz,l1,l2,nu,lr,lc,dm,D);
    return 0;
}
