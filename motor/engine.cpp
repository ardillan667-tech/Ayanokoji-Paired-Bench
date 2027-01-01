#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
using Clock=chrono::steady_clock;
struct Config {int id=414,rfp=100,lmr=100,nmp=0,order=0,q=0,root=0,fast=0,tt=0,net=0,history=1,iir=0,safe=0,staged=0,margin=0,ttage=0,evalblend=0,checkext=0,rootguard=0,algo=0,tactic=0,searchfix=0,orderfix=0;};
Config C;
// Experimental search controls. All defaults preserve the selected version.
int tuneNullDelta=0,tuneHistoryPct=100,baseLmr=100,baseRfp=100;
void configure(int v){C.id=v;switch(v){
 case 414: C.tt=1;break;
 case 415: C.lmr=82;C.rfp=85;C.iir=1;break;
 case 416: C.lmr=125;C.rfp=115;break;
 case 417: C.nmp=1;C.tt=1;break;
 case 418: C.fast=1;break;
 case 419: C.fast=2;C.lmr=90;break;
 case 420: C.order=1;break;
 case 421: C.order=2;C.tt=1;break;
 case 422: C.tt=2;C.rfp=90;break;
 case 423: C.root=1;C.iir=1;break;
 case 424: C.q=1;C.order=1;break;
 case 425: C.tt=2;C.lmr=85;C.nmp=1;C.root=1;C.order=1;C.iir=1;break;
 case 426: C.tt=1;C.root=1;C.net=1;C.order=2;break;
 case 427: C.tt=2;C.rfp=90;C.net=2;C.q=1;C.lmr=90;break;
 case 428: configure(425);C.safe=1;break;
 case 429: configure(425);C.staged=1;C.ttage=1;break;
 case 430: configure(425);C.margin=1;C.checkext=1;break;
 case 431: configure(425);C.evalblend=1;C.rootguard=1;break;
 case 432: configure(414);C.safe=1;C.staged=1;C.ttage=1;break;
 case 433: configure(420);C.margin=1;C.checkext=1;C.ttage=1;break;
 case 434: configure(425);C.safe=1;C.staged=1;C.ttage=1;C.rootguard=1;break;
 case 435: configure(425);C.safe=1;C.margin=1;C.checkext=1;C.evalblend=1;break;
 }}
constexpr int N=423,MATE=30000,INF=32000;
const int kn[]={-33,-31,-18,-14,14,18,31,33},bi[]={-17,-15,15,17},ro[]={-16,-1,1,16},ki[]={-17,-15,15,17,-16,-1,1,16};
const int val[]={0,100,320,335,510,950,20000},units[]={0,0,1,1,2,4,0},attackunit[]={0,0,2,2,3,4,0};
uint64_t zob[13][128],zt[16],ze[129],zs;double weights[846];int table[2][13][128],ww[2][34];
#ifndef AYA_NN_WIDTH
#define AYA_NN_WIDTH 48
#endif
static_assert(AYA_NN_WIDTH%16==0);
struct Pos{int8_t b[128]{};int c=1,r=15,ep=-1,hm=0,k[2]={4,116};uint64_t h=0,pk=0,bb[13]{},occ[2]{};int mg=0,eg=0,phase=0;alignas(32) int16_t acc[2][AYA_NN_WIDTH]{};};
struct Move{uint8_t a=0,b=0,s=0;int id() const{return a*128+b;} bool operator==(const Move&o)const{return a==o.a&&b==o.b&&s==o.s;}};
struct List{Move m[256];int n=0;void add(int a,int b,int s=0){m[n++]={(uint8_t)a,(uint8_t)b,(uint8_t)s};}};
int idx(int c){return c==1?0:1;} bool valid(int i){return !(i&136);}
string sq(int i){return string{char('a'+(i&7)),char('1'+(i>>4))};}
int coord(string s){return s[0]-'a'+16*(s[1]-'1');}
uint64_t rng(uint64_t &x){x+=0x9e3779b97f4a7c15ULL;auto z=x;z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;return z^(z>>31);}
using U=uint64_t;
U knightA[64],kingA[64],pawnA[2][64],rays[8][64],zone[64],fileBB[8],rankBB[8];
int d8[]={9,7,-7,-9,8,-8,1,-1};
inline int a64(int x){return (x>>4)*8+(x&7);}
inline int a88(int x){return (x>>3)*16+(x&7);}
inline U bit(int x){return 1ULL<<x;}
inline int pop(U&b){int x=__builtin_ctzll(b);b&=b-1;return x;}
inline int cnt(U b){return __builtin_popcountll(b);}
inline U rayOne(int h,int i,U occ){U r=rays[h][i],b=r&occ;if(b){int j=d8[h]>0?__builtin_ctzll(b):63-__builtin_clzll(b);r^=rays[h][j];}return r;}
inline U baSlow(int i,U o){return rayOne(0,i,o)|rayOne(1,i,o)|rayOne(2,i,o)|rayOne(3,i,o);}
inline U raSlow(int i,U o){return rayOne(4,i,o)|rayOne(5,i,o)|rayOne(6,i,o)|rayOne(7,i,o);}
U bmask[64],rmask[64];vector<U> btab[64],rtab[64];
inline U ba(int i,U o){return btab[i][_pext_u64(o,bmask[i])];}
inline U ra(int i,U o){return rtab[i][_pext_u64(o,rmask[i])];}
alignas(32) int16_t nw[4][768][AYA_NN_WIDTH],nb[AYA_NN_WIDTH],nv[AYA_NN_WIDTH];bool netOn=false;
inline int kb(int x,int k){int t=a64(x)^(k?56:0);int f=t%8;if(f>=4)f=7-f;return (f>=2)+2*(t/8>=2);}
inline int flip(int x){return (x&7)>=4?7:0;}
inline void nnchange(Pos&q,int k,int square,int piece,int sign){
 int c=k?-1:1,b=kb(q.k[k],k),i=(abs(piece)-1+6*(piece*c<0))*64+(a64(square)^(k?56:0)^flip(q.k[k]));
 auto a=(__m256i*)q.acc[k];auto w=(const __m256i*)nw[b][i];
 for(int j=0;j<AYA_NN_WIDTH/16;j++)a[j]=sign>0?_mm256_add_epi16(a[j],w[j]):_mm256_sub_epi16(a[j],w[j]);
}
void nnrefresh(Pos&p,int k){memcpy(p.acc[k],nb,sizeof nb);U b=p.occ[0]|p.occ[1];while(b){int i=a88(pop(b));nnchange(p,k,i,p.b[i],1);}}
int nnval(const Pos&p){__m256i sum=_mm256_setzero_si256(),zero=_mm256_setzero_si256(),maxv=_mm256_set1_epi16(255);auto x=(const __m256i*)p.acc[0],y=(const __m256i*)p.acc[1],w=(const __m256i*)nv;
 for(int j=0;j<AYA_NN_WIDTH/16;j++){auto a=_mm256_min_epi16(maxv,_mm256_max_epi16(zero,x[j])),b=_mm256_min_epi16(maxv,_mm256_max_epi16(zero,y[j]));a=_mm256_srli_epi16(_mm256_mullo_epi16(a,a),8);b=_mm256_srli_epi16(_mm256_mullo_epi16(b,b),8);sum=_mm256_add_epi32(sum,_mm256_madd_epi16(_mm256_sub_epi16(a,b),w[j]));}
 alignas(32) int out[8];_mm256_store_si256((__m256i*)out,sum);return int(accumulate(out,out+8,0LL)*100/65536);
}
void nnload(const string&name,const string&networkPath=""){const char* custom=getenv("AYA_NET");filesystem::path path;if(!networkPath.empty())path=networkPath;else if(custom)path=custom;else path=filesystem::path(name).parent_path()/(C.net==1?"train_v409_411/net_v411.txt":C.net==2?"train_v409_411/net_v413.txt":"train_v406_408/net_v408.txt");ifstream in(path);if(!in)throw runtime_error("network file missing: "+path.string());for(auto&bucket:nw)for(auto&row:bucket)for(auto&v:row)in>>v;for(auto&v:nb)in>>v;for(auto&v:nv)in>>v;if(!in)throw runtime_error("bad network: "+path.string());netOn=true;}
void initBB(){for(int i=0;i<64;i++){int a=a88(i);fileBB[i%8]|=bit(i);rankBB[i/8]|=bit(i);for(int d:kn)if(valid(a+d))knightA[i]|=bit(a64(a+d));for(int d:ki)if(valid(a+d))kingA[i]|=bit(a64(a+d));zone[i]=kingA[i]|bit(i);for(int c:{1,-1})for(int d:{15,17})if(valid(a+c*d))pawnA[idx(c)][i]|=bit(a64(a+c*d));int ds[]={17,15,-15,-17,16,-16,1,-1};for(int h=0;h<8;h++)for(int j=a+ds[h];valid(j);j+=ds[h])rays[h][i]|=bit(a64(j));}
 for(int i=0;i<64;i++){
 for(int h=0;h<8;h++){U r=rays[h][i];if(r){int edge=d8[h]>0?63-__builtin_clzll(r):__builtin_ctzll(r);r^=bit(edge);}if(h<4)bmask[i]|=r;else rmask[i]|=r;}
 btab[i].resize(1ULL<<cnt(bmask[i]));rtab[i].resize(1ULL<<cnt(rmask[i]));
 for(size_t j=0;j<btab[i].size();j++)btab[i][j]=baSlow(i,_pdep_u64(j,bmask[i]));
 for(size_t j=0;j<rtab[i].size();j++)rtab[i][j]=raSlow(i,_pdep_u64(j,rmask[i]));
 }}
void init(){initBB();uint64_t x=42;for(auto &a:zob)for(auto &b:a)b=rng(x);for(auto &a:zt)a=rng(x);for(auto &a:ze)a=rng(x);zs=rng(x);}
uint64_t poshash(const Pos&p){uint64_t h=zt[p.r]^ze[p.ep+1]^(p.c==1?zs:0);for(int i=0;i<128;i++){if(i&136){i+=7;continue;}if(p.b[i])h^=zob[p.b[i]+6][i];}return h;}
Pos fen(string f,bool hashOnly=false){Pos p;istringstream in(f);string board,t,cr,ep;in>>board>>t>>cr>>ep>>p.hm;int r=7,col=0;p.r=0;p.c=t=="w"?1:-1;string pcs=" pnbrqk";for(char x:board){if(x=='/'){r--;col=0;}else if(isdigit(x))col+=x-'0';else{int v=(int)pcs.find(tolower(x))*(isupper(x)?1:-1);int i=r*16+col++;p.b[i]=v;if(abs(v)==6)p.k[idx(v>0?1:-1)]=i;}}for(char x:cr){if(x=='K')p.r|=1;if(x=='Q')p.r|=2;if(x=='k')p.r|=4;if(x=='q')p.r|=8;}p.ep=ep=="-"?-1:coord(ep);if(p.ep>=0){bool cap=false;for(int d:{15,17}){int x=p.ep-p.c*d;if(valid(x)&&p.b[x]==p.c)cap=true;}if(!cap)p.ep=-1;}p.h=poshash(p);if(hashOnly)return p;for(int i=0;i<128;i++)if(valid(i)&&p.b[i]){int v=p.b[i];p.mg+=table[0][v+6][i];p.eg+=table[1][v+6][i];p.phase+=units[abs(v)];p.bb[v+6]|=bit(a64(i));p.occ[idx(v>0?1:-1)]|=bit(a64(i));if(abs(v)==1||abs(v)==6)p.pk^=zob[v+6][i];}if(netOn){nnrefresh(p,0);nnrefresh(p,1);}return p;}
inline bool atk(const Pos&p,int t,int c){int i=a64(t),k=idx(c);U o=p.occ[0]|p.occ[1];return (pawnA[1-k][i]&p.bb[6+c])||(knightA[i]&p.bb[6+2*c])||(kingA[i]&p.bb[6+6*c])||(ba(i,o)&(p.bb[6+3*c]|p.bb[6+5*c]))||(ra(i,o)&(p.bb[6+4*c]|p.bb[6+5*c]));}
void gen(const Pos&p,List&l,bool noisy=false,bool quietOnly=false){int c=p.c,k=idx(c);U o=p.occ[0]|p.occ[1],enemy=p.occ[1-k]&~p.bb[6-6*c],own=p.occ[k],allowed=quietOnly?~o:noisy?enemy:~(own|p.bb[6-6*c]);U a=p.bb[6+c];while(a){int i=pop(a),x=a88(i),j=x+16*c;bool promo=valid(j)&&(j>>4)==(c==1?7:0);if(valid(j)&&!p.b[j]){if(promo){if(!quietOnly)for(int t:{5,2,4,3})l.add(x,j,t);}else if(!noisy){l.add(x,j);if((x>>4)==(c==1?1:6)&&!p.b[j+16*c])l.add(x,j+16*c);}}U targets=quietOnly?0:pawnA[k][i]&enemy;while(targets){int y=a88(pop(targets));if((y>>4)==(c==1?7:0))for(int t:{5,2,4,3})l.add(x,y,t);else l.add(x,y);}if(!quietOnly&&p.ep>=0&&(pawnA[k][i]&bit(a64(p.ep))))l.add(x,p.ep,8);}
for(int t=2;t<=6;t++){a=p.bb[6+t*c];while(a){int i=pop(a),x=a88(i);U targets=(t==2?knightA[i]:t==3?ba(i,o):t==4?ra(i,o):t==5?ba(i,o)|ra(i,o):kingA[i])&allowed;while(targets)l.add(x,a88(pop(targets)));}}
if(!noisy){int b=c==1?0:112,i=b+4,mask=c==1?1:4;if(p.k[k]==i&&(p.r&(mask|mask*2))&&!atk(p,i,-c)){if((p.r&mask)&&p.b[b+7]==c*4&&!p.b[i+1]&&!p.b[i+2]&&!atk(p,i+1,-c)&&!atk(p,i+2,-c))l.add(i,i+2,9);if((p.r&(mask*2))&&p.b[b]==c*4&&!p.b[i-1]&&!p.b[i-2]&&!p.b[i-3]&&!atk(p,i-1,-c)&&!atk(p,i-2,-c))l.add(i,i-2,9);}}
}
bool make(const Pos&p,Move m,Pos&q){q=p;int c=p.c,i=m.a,j=m.b,t=p.b[i];q.h^=zt[q.r]^ze[q.ep+1]^(q.c==1?zs:0);auto set=[&](int x,int v){if(q.b[x]){if(netOn){nnchange(q,0,x,q.b[x],-1);nnchange(q,1,x,q.b[x],-1);}q.mg-=table[0][q.b[x]+6][x];q.eg-=table[1][q.b[x]+6][x];q.phase-=units[abs(q.b[x])];q.bb[q.b[x]+6]^=bit(a64(x));q.occ[idx(q.b[x]>0?1:-1)]^=bit(a64(x));q.h^=zob[q.b[x]+6][x];if(abs(q.b[x])==1||abs(q.b[x])==6)q.pk^=zob[q.b[x]+6][x];}q.b[x]=v;if(v){if(netOn){nnchange(q,0,x,v,1);nnchange(q,1,x,v,1);}q.mg+=table[0][v+6][x];q.eg+=table[1][v+6][x];q.phase+=units[abs(v)];q.bb[v+6]|=bit(a64(x));q.occ[idx(v>0?1:-1)]|=bit(a64(x));q.h^=zob[v+6][x];if(abs(v)==1||abs(v)==6)q.pk^=zob[v+6][x];}};set(j,m.s>=2&&m.s<=5?m.s*c:t);set(i,0);if(m.s==8)set(j-c*16,0);if(m.s==9){set(j>i?i+3:i-4,0);set(j>i?j-1:j+1,c*4);}if(abs(t)==6){q.k[idx(c)]=j;if(netOn&&(kb(i,idx(c))!=kb(j,idx(c))||flip(i)!=flip(j)))nnrefresh(q,idx(c));q.r&=c==1?12:3;}for(int v:{i,j}){if(v==0)q.r&=~2;if(v==7)q.r&=~1;if(v==112)q.r&=~8;if(v==119)q.r&=~4;}q.hm=(abs(t)==1||p.b[j]||m.s==8)?0:p.hm+1;q.ep=abs(t)==1&&abs(j-i)==32?(i+j)/2:-1;q.c=-c;if(q.ep>=0){bool cap=false;for(int d:{15,17}){int x=q.ep-q.c*d;if(valid(x)&&q.b[x]==q.c)cap=true;}if(!cap)q.ep=-1;}q.h^=zt[q.r]^ze[q.ep+1]^(q.c==1?zs:0);return !atk(q,q.k[idx(c)],-c);}
void load(string name){ifstream in(name);string s((istreambuf_iterator<char>(in)),{});auto i=s.find("\"weights\"");if(i==string::npos)throw runtime_error("model not found");i=s.find('[',i)+1;for(int j=0;j<846;j++){char*end;weights[j]=strtod(s.c_str()+i,&end);if(end==s.c_str()+i)throw runtime_error("bad model");i=end-s.c_str();while(i<s.size()&&(s[i]==','||isspace(s[i])))i++;}for(int st=0;st<2;st++){for(int x=-6;x<=6;x++)if(x)for(int i=0;i<128;i++)if(valid(i)){int t=abs(x),c=x>0?1:-1,j=c==1?i:i^112,a=(j>>4)*8+(j&7);table[st][x+6][i]=lround(16*c*(weights[st*N+(t-1)*64+a]+(t<6?weights[st*N+384+t-1]:0)));}for(int j=0;j<34;j++)ww[st][j]=lround(16*weights[st*N+389+j]);}}
struct PawnEntry{uint64_t h=0;int mg=0,eg=0;uint64_t passed[2]{};uint8_t files[2][8]{};};thread_local vector<PawnEntry> pcache(1<<16);
int eval_raw(const Pos&p){
 if(C.fast && (C.fast==1 || p.phase>=12)){
  int ph=min(24,p.phase);int score=(p.mg*ph+p.eg*(24-ph))/384;
  int b=bool(cnt(p.bb[9])>=2)-bool(cnt(p.bb[3])>=2);score+=ww[0][0]*b/16;
  for(int k=0;k<2;k++){int c=k?-1:1;U paw=p.bb[6+c],n=p.bb[6+2*c];U opp=p.bb[6-c],all=p.occ[0]|p.occ[1];while(n){int x=pop(n);score+=c*3*cnt(knightA[x]&~p.occ[k]);}while(paw){int x=pop(paw),f=x%8,rank=x/8;U front=k?(bit(rank*8)-1):(~0ULL<<min(63,(rank+1)*8));U files=fileBB[f]|(f?fileBB[f-1]:0)|(f<7?fileBB[f+1]:0);if(!(opp&front&files)){int rr=k?7-rank:rank;score+=c*(rr*rr*2);}}}
  return (score+(netOn?nnval(p):0))*p.c;
 }
 int mg=p.mg,eg=p.eg;int phase=p.phase,pa[2][16],np[2]={},bish[2]{},qu[2]{},pieces[2][32],npi[2]{},rr[2][10],nr[2]{};
 for(int k=0;k<2;k++){int c=k==0?1:-1;np[k]=cnt(p.bb[6+c]);bish[k]=cnt(p.bb[6+3*c]);qu[k]=cnt(p.bb[6+5*c]);U rook=p.bb[6+4*c];while(rook)rr[k][nr[k]++]=a88(pop(rook));U rest=p.occ[k]&~(p.bb[6+c]|p.bb[6+6*c]);while(rest)pieces[k][npi[k]++]=a88(pop(rest));}
 auto add=[&](int j,int v){mg+=ww[0][j]*v;eg+=ww[1][j]*v;};add(0,(bish[0]>=2)-(bish[1]>=2));
 auto &pe=pcache[p.pk&(pcache.size()-1)];if(pe.h!=p.pk){pe={};pe.h=p.pk;for(int k=0;k<2;k++){int c=k==0?1:-1;U paw=p.bb[6+c];int n=0;while(paw){int i=a88(pop(paw));pa[k][n++]=i;pe.files[k][i&7]++;}}auto &fi=pe.files;auto paAdd=[&](int j,int v){pe.mg+=ww[0][j]*v;pe.eg+=ww[1][j]*v;};
 for(int k=0;k<2;k++){int c=k==0?1:-1,opp=1-k,king=p.k[k],kf=king&7,kr=king>>4;auto of=fi[k];for(int f=0;f<8;f++)if(of[f]>1)paAdd(2,c*(of[f]-1));
 for(int a=0;a<np[k];a++){int i=pa[k][a],f=i&7,r=c==1?i>>4:7-(i>>4);if((f==0||!of[f-1])&&(f==7||!of[f+1]))paAdd(1,c);bool pass=true,con=false;for(int b=0;b<np[opp];b++){int j=pa[opp][b];if(abs(f-(j&7))<=1&&((j>>4)-(i>>4))*c>0){pass=false;break;}}if(pass){paAdd(3+min(5,max(0,r-1)),c);pe.passed[k]|=bit(a64(i));}for(int b=0;b<np[k];b++){int j=pa[k][b];if(abs(f-(j&7))==1&&abs((i>>4)-(j>>4))<=1){con=true;break;}}if(con)paAdd(9,c);if((f==3||f==4)&&(r==3||r==4))paAdd(19,c);paAdd(20,c*r);int d=((i>>4)-kr)*c;if(abs(f-kf)<=1&&(d==1||d==2))paAdd(12,c);}
 int missing=0,open=0,semi=0,storm=0;auto o=fi[opp];for(int f=max(0,kf-1);f<=min(7,kf+1);f++){bool shield=false;for(int a=0;a<np[k];a++){int i=pa[k][a],d=((i>>4)-kr)*c;if((i&7)==f&&(d==1||d==2))shield=true;}if(!shield)missing++;if(!of[f]){if(o[f])semi++;else open++;}for(int a=0;a<np[opp];a++){int j=pa[opp][a],d=((j>>4)-kr)*c;if((j&7)==f&&d>0&&d<=4)storm+=5-d;}}
 paAdd(24,c*missing);paAdd(25,c*open);paAdd(26,c*semi);paAdd(27,c*storm);
 }}
 auto &fi=pe.files;mg+=pe.mg;eg+=pe.eg;U occ=p.occ[0]|p.occ[1],all[2]{},dbl[2]{},by[2][7]{};
 for(int k=0;k<2;k++){int c=k==0?1:-1;for(int t:{1,6}){U a=p.bb[6+c*t];while(a){int x=pop(a);U b=t==1?pawnA[k][x]:kingA[x];dbl[k]|=all[k]&b;all[k]|=b;by[k][t]|=b;}}}
 for(int k=0;k<2;k++){int c=k==0?1:-1,opp=1-k,king=p.k[k],ek=p.k[opp],kf=king&7,kr=king>>4,ef=ek&7,er=ek>>4;auto of=fi[k];auto o=fi[opp];
 add(13,c*(14-abs(2*kr-7)-abs(2*kf-7))/2);int att=0,u=0;for(int a=0;a<npi[k];a++){int i=pieces[k][a],t=abs(p.b[i]),f=i&7;if(t==4&&!of[f])add(o[f]?11:10,c);int x=a64(i);U bb=t==2?knightA[x]:t==3?ba(x,occ):t==4?ra(x,occ):ba(x,occ)|ra(x,occ);dbl[k]|=all[k]&bb;all[k]|=bb;by[k][t]|=bb;U moves=bb&~p.occ[k];int mob=cnt(moves),press=cnt(moves&zone[a64(ek)]);add(12+t,c*mob);add(18,c*press);if(press){att++;u+=press*attackunit[t];}}
 add(21,c*att);add(22,c*u);add(23,c*min(20,u)*min(20,u));add(28,c*(qu[opp]&&(kf==3||kf==4)));int escape=0;for(int d:ki){int j=king+d;if(valid(j)&&!p.b[j])escape++;}add(29,c*escape);int home=k==0?0:112,minor=0;for(int a:{1,2,5,6})if(p.b[home+a]==c*(a==1||a==6?2:3))minor++;add(30,c*minor);add(31,c*(p.b[home+3]!=c*5&&qu[k])*minor);add(32,c*(qu[opp]&&kr!=(k==0?0:7)));bool con=false;if(nr[k]==2){int i=rr[k][0],j=rr[k][1],d=(i>>4)==(j>>4)?1:(i&7)==(j&7)?16:0;if(d){con=true;for(int a=i+d;a<j;a+=d)if(p.b[a])con=false;}}add(33,c*con);
 }
 if(phase<=1 && np[0]+np[1]==0)return 0;
 double ph=min(24,phase)/24.,sc=(mg*ph+eg*(1-ph))/16.;
 // Opposed passed pawns, dangerous advanced passers, and king activity.
 for(int k=0;k<2;k++){int c=k==0?1:-1,opp=1-k;U passed=pe.passed[k];while(passed){int i=a88(pop(passed)),f=i&7,r=c==1?i>>4:7-(i>>4);if(r<3)continue;int j=i+c*16;double bonus=(r-2)*(r-2)*(1.5+3.5*(1-ph));if(!p.b[j])bonus+=r>=5?12+9*(1-ph):4; if(atk(p,i,c))bonus+=r>=4?12:5;
 if(r>=5){int ek=p.k[opp],ok=p.k[k];int de=max(abs((ek&7)-f),abs((ek>>4)-(j>>4))),do_=max(abs((ok&7)-f),abs((ok>>4)-(j>>4)));bonus+=max(-3,min(4,de-do_))*5*(1-ph);}
 sc+=c*bonus;}}
 // Nonlinear king danger, safe checking squares and enemy pieces near the king.
 for(int k=0;k<2;k++){int c=k==0?1:-1,o=1-k,x=a64(p.k[k]);U ring=zone[x],weak=all[o]&~dbl[k]&(~all[k]|by[k][6]|by[k][5]),safe=~p.occ[o]&(~all[k]|(weak&dbl[o]));U b=ba(x,occ),r=ra(x,occ);
 int checks=cnt(knightA[x]&by[o][2]&safe)*18+cnt(b&by[o][3]&safe)*12+cnt(r&by[o][4]&safe)*20+cnt((b|r)&by[o][5]&safe)*24;
 int pressure=cnt(ring&all[o])*9+cnt(ring&weak)*13+cnt(ring&dbl[o])*8;
 int escape=cnt(kingA[x]&~all[o]&~p.occ[k]),attackers=0;for(int t=2;t<=5;t++)attackers+=bool(by[o][t]&ring);
 int d=checks+pressure+max(0,3-escape)*8+attackers*6;if(!qu[o])d=d*2/5;
 sc-=c*min(420,d*d/155)*(0.40+0.60*ph);
 }
 for(int k=0;k<2;k++){int c=k==0?1:-1,o=1-k;U undef=p.occ[k]&all[o]&~all[k];U minors=p.bb[6+c*2]|p.bb[6+c*3],maj=p.bb[6+c*4]|p.bb[6+c*5];sc-=c*(cnt(undef&minors)*22+cnt(undef&maj)*30+cnt(by[o][1]&minors)*12+cnt(by[o][1]&maj)*20);U safe=~by[o][1]&~p.occ[k];U n=p.bb[6+c*2];while(n){int x=pop(n);int mob=cnt(knightA[x]&safe);if(mob<3)sc-=c*(3-mob)*12;}U r=p.bb[6+c*4];while(r){int x=pop(r);if((c==1?x/8:7-x/8)==6)sc+=c*20;} }
 if(phase<4&&abs(sc)>500){int a=sc>0?1:-1,ek=p.k[idx(-a)];sc+=a*25*(abs((ek&7)-3.5)+abs((ek>>4)-3.5));}for(int k=0;k<2;k++){int c=k==0?1:-1,o=1-k;U minors=p.bb[6+2*c]|p.bb[6+3*c],rooks=p.bb[6+4*c],queens=p.bb[6+5*c];sc-=c*(cnt((by[o][1]|by[o][2]|by[o][3])&rooks)*14+cnt((by[o][1]|by[o][2]|by[o][3]|by[o][4])&queens)*18+cnt(dbl[o]&~dbl[k]&minors)*12);U safe=~by[o][1]&~p.occ[k];sc+=c*2*cnt((by[k][2]|by[k][3])&safe); }return int(round((sc+(netOn?nnval(p):0))*p.c));
}
struct EC{uint64_t h=0;int v=0;};thread_local vector<EC> ec(1<<18);int eval(const Pos&p){auto &e=ec[p.h&(ec.size()-1)];if(e.h==p.h)return e.v;return (e={p.h,eval_raw(p)}).v;}
struct TT{uint64_t h=0;int16_t v=0;int8_t d=0,flag=0;Move m;};struct AtomicTT{atomic<uint64_t> lock{0},data{0};};
constexpr size_t TT_SIZE=1<<21;
unique_ptr<AtomicTT[]> tt(new AtomicTT[TT_SIZE]);
atomic<unsigned> ttGeneration{0};
inline TT readTT(U h){int slots=C.ttage==2?4:C.ttage?2:1;size_t base=h&(TT_SIZE-slots);for(int i=0;i<slots;i++){auto&slot=tt[base+i];U d=slot.data.load(memory_order_relaxed),k=slot.lock.load(memory_order_relaxed);if((k^d)!=h)continue;return {h,(int16_t)d,(int8_t)(d>>16),(int8_t)(d>>24),{(uint8_t)(d>>32),(uint8_t)(d>>40),(uint8_t)(d>>48)}};}return {};}
inline void writeTT(TT x){if(C.ttage==2){size_t base=x.h&(TT_SIZE-4),ix=base;int worst=100000;unsigned gen=ttGeneration.load(memory_order_relaxed)&255;
 for(int i=0;i<4;i++){size_t j=base+i;U d=tt[j].data.load(memory_order_relaxed),k=tt[j].lock.load(memory_order_relaxed);
 if((k^d)==x.h){ix=j;int depth=(int8_t)(d>>16);int flag=(int8_t)(d>>24);if(x.m.a==x.m.b)x.m={(uint8_t)(d>>32),(uint8_t)(d>>40),(uint8_t)(d>>48)};if(depth>x.d+3&&x.flag!=0&&flag==0)return;break;}
 if(!d&&!k){ix=j;break;}int age=(gen-(unsigned)(d>>56))&255;int quality=(int8_t)(d>>16)-6*min(age,10)+((int8_t)(d>>24)==0?3:0);if(quality<worst){worst=quality;ix=j;}}
 U d=(uint16_t)x.v|((U)(uint8_t)x.d<<16)|((U)(uint8_t)x.flag<<24)|((U)x.m.a<<32)|((U)x.m.b<<40)|((U)x.m.s<<48)|((U)gen<<56);tt[ix].data.store(d,memory_order_relaxed);tt[ix].lock.store(x.h^d,memory_order_relaxed);return;}
 size_t ix=C.ttage?(x.h&(TT_SIZE-2)):(x.h&(TT_SIZE-1));if(C.ttage){U d0=tt[ix].data.load(memory_order_relaxed),d1=tt[ix+1].data.load(memory_order_relaxed),k0=tt[ix].lock.load(memory_order_relaxed),k1=tt[ix+1].lock.load(memory_order_relaxed);if((k0^d0)!=x.h&&((k1^d1)==x.h||((int8_t)(d0>>16)>(int8_t)(d1>>16))))ix++;}auto &slot=tt[ix];U d=(uint16_t)x.v|((U)(uint8_t)x.d<<16)|((U)(uint8_t)x.flag<<24)|((U)x.m.a<<32)|((U)x.m.b<<40)|((U)x.m.s<<48);slot.data.store(d,memory_order_relaxed);slot.lock.store(x.h^d,memory_order_relaxed);}
void clearTT(){for(size_t i=0;i<TT_SIZE;i++){tt[i].lock.store(0,memory_order_relaxed);tt[i].data.store(0,memory_order_relaxed);}}


int reductions[64][256];thread_local int hist[2][16384],killers[128][2];thread_local int16_t cont[13][128][13][128];thread_local Move counterMoves[13][128];thread_local int prevPiece[128],prevTo[128],statStack[128];thread_local uint64_t path[128];vector<uint64_t> gameHist;thread_local int rootSide=1,drawBias=0;thread_local int corr[2][16384],pieceCorr[2][16384],capHist[2][7][128][7]; int drawval(const Pos&p){return p.c==rootSide?drawBias:-drawBias;} bool repetition(const Pos&p,int ply){if(p.hm>=100)return true;for(int i=ply-4;i>=0&&ply-i<=p.hm;i-=2)if(path[i]==p.h)return true;int n=0;for(int i=(int)gameHist.size()-1;i>=0&&ply+(int)gameHist.size()-i<=p.hm;i--)if(gameHist[i]==p.h&&++n>=2)return true;return false;} int ckey(const Pos&p){return p.pk&16383;} int pkey(const Pos&p){return ((C.algo&32)?(p.h^p.pk^zt[p.r]^ze[p.ep+1]^(p.c==1?zs:0)):(p.h^p.pk))&16383;}thread_local long long nodes=0;thread_local Clock::time_point deadline;atomic<bool> stopSearch{false};struct Abort{};
void tick(){if((++nodes&255)==0&&(stopSearch.load(memory_order_relaxed)||Clock::now()>=deadline))throw Abort();}
int see(const Pos&p,Move m){
 int target=a64(m.b),side=p.c,cap=m.s==8?1:abs(p.b[m.b]),piece=abs(p.b[m.a]);if(!cap&&!(m.s>=2&&m.s<=5))return 0;
 int gain[32],n=0;gain[0]=val[cap]+(m.s>=2&&m.s<=5?val[m.s]-100:0);U occ=(p.occ[0]|p.occ[1])&~bit(a64(m.a));if(m.s==8)occ&=~bit(a64(m.b-side*16));piece=m.s>=2&&m.s<=5?m.s:piece;
 for(int d=0;d<30;d++){side=-side;int k=idx(side);U ba0=ba(target,occ),ra0=ra(target,occ);U attack[7]={0,pawnA[1-k][target],knightA[target],ba0,ra0,ba0|ra0,kingA[target]};int t;U a=0;for(t=1;t<=6;t++){a=attack[t]&p.bb[6+side*t]&occ;if(a)break;}if(t>6)break;int x=__builtin_ctzll(a);occ&=~bit(x);if(t==6){int o=-side,ok=1-k;U b=ba(target,occ),r=ra(target,occ);if((pawnA[1-ok][target]&p.bb[6+o]&occ)||(knightA[target]&p.bb[6+2*o]&occ)||(b&(p.bb[6+3*o]|p.bb[6+5*o])&occ)||(r&(p.bb[6+4*o]|p.bb[6+5*o])&occ)||(kingA[target]&p.bb[6+6*o]&occ))break;}n++;gain[n]=val[piece]-gain[n-1];piece=t;if(t==6)break;}
 while(n>0){gain[n-1]=-max(-gain[n-1],gain[n]);n--;}return gain[0];}
inline int hscore(const Pos&p,Move m,int ply){int n=p.b[m.a]+6;return hist[idx(p.c)][m.id()]+cont[prevPiece[ply]][prevTo[ply]][n][m.b]/2+(ply>=2?cont[prevPiece[ply-1]][prevTo[ply-1]][n][m.b]/4:0)+(ply>=4?cont[prevPiece[ply-3]][prevTo[ply-3]][n][m.b]/8:0);}
inline void hupdate(const Pos&p,Move m,int ply,int bonus){for(int j=0;j<min(4,ply);j++){if(j==2)continue;int16_t &h=cont[prevPiece[ply-j]][prevTo[ply-j]][p.b[m.a]+6][m.b];int b=bonus/(j+1);h+=b-abs(b)*h/12000;}}
int order(const Pos&p,Move m,Move t,int ply){if(m==t)return 1000000;int v=abs(p.b[m.b]),a=abs(p.b[m.a]);if(m.s==8)v=1;int promo=m.s>=2&&m.s<=5?val[m.s]:0;if(v||promo){int base=val[v]>=val[a]||promo?20000:see(p,m)>=0?20000:-20000;return base+((C.orderfix&2)?8:12)*val[v]-val[a]+promo+capHist[idx(p.c)][a][m.b][v]/((C.orderfix&2)?1:((C.algo&16)?1:(C.order?2:8)));}if(m.id()==killers[ply][0])return 15000;if(m.id()==killers[ply][1])return 14000;if((C.orderfix&1)&&m==counterMoves[prevPiece[ply]][prevTo[ply]])return 13000;int n=p.b[m.a]+6;return hist[idx(p.c)][m.id()] *((C.orderfix&4)?50:(C.order==2?70:26))/256+cont[prevPiece[ply]][prevTo[ply]][n][m.b]*(C.order==1?150:101)/256+(ply>=2?cont[prevPiece[ply-1]][prevTo[ply-1]][n][m.b]*((C.orderfix&4)?65:15)/256:0)+(ply>=4?cont[prevPiece[ply-3]][prevTo[ply-3]][n][m.b]*((C.orderfix&4)?35:12)/256:0);}
void scoreMoves(const Pos&p,List&l,Move t,int ply,int*ranks){for(int i=0;i<l.n;i++)ranks[i]=order(p,l.m[i],t,ply);}
inline Move pick(List&l,int*ranks,int i){int k=i;for(int j=i+1;j<l.n;j++)if(ranks[j]>ranks[k])k=j;swap(ranks[i],ranks[k]);swap(l.m[i],l.m[k]);return l.m[i];}
int qs(const Pos&p,int a,int z,int ply,int qd=0){tick();if(repetition(p,ply))return drawval(p);path[ply]=p.h;bool check=atk(p,p.k[idx(p.c)],-p.c);TT qtt=readTT(p.h);bool hit=qtt.h==p.h;int old=a;if(hit&&qtt.d>=0&&z-a==1&&abs(qtt.v)<29000&&p.hm<80&&(qtt.flag==0||qtt.flag==1&&qtt.v>=z||qtt.flag==-1&&qtt.v<=a))return qtt.v;int raw=check?0:eval(p),v=raw;if(!check)v+=clamp((corr[idx(p.c)][ckey(p)]+pieceCorr[idx(p.c)][pkey(p)])/48,-100,100);int stand=v,qbest=check?-INF:v;if(ply>=110||qd>=20||qd>=((C.algo&4)?9:(C.q?6:7))&&!check)return check?eval(p):v;if(!check){if(v>=z){if((!(C.searchfix&128)||qd<4)&&(!hit||qtt.d<=0)){writeTT({p.h,(int16_t)v,0,1,(C.searchfix&4096)&&hit?qtt.m:Move{}});}return v;}a=max(a,v);}List l;gen(p,l,!check&&!(C.tactic&1&&qd==0));int ranks[256];scoreMoves(p,l,hit?qtt.m:Move{},ply,ranks);int n=0;Move bm{};for(int i=0;i<l.n;i++){Move m=pick(l,ranks,i);Pos q;if(!make(p,m,q))continue;bool gives=atk(q,q.k[idx(q.c)],p.c);if(!check&&!p.b[m.b]&&!m.s&&!gives)continue;n++;if(!check&&!m.s&&!gives){if(stand+val[abs(p.b[m.b])]+(C.q?95:140)+((C.searchfix&256)&&p.phase<10?100:0)+((C.searchfix&262144)?(p.phase<10?110:35):0)<a)continue;if((C.algo&4)?see(p,m)<-50:(val[abs(p.b[m.b])]<val[abs(p.b[m.a])]&&see(p,m)<(C.q?-25:-70)))continue;}prevPiece[ply+1]=p.b[m.a]+6;prevTo[ply+1]=m.b;v=-qs(q,-z,-a,ply+1,qd+1);if(v>=z){if((!(C.searchfix&128)||qd<4)&&(!hit||qtt.d<=0))writeTT({p.h,(int16_t)v,0,1,m});return v;}if(v>qbest)qbest=v;if(v>a){a=v;bm=m;}}if(check&&!n)return -MATE+ply;if((!(C.searchfix&128)||qd<4)&&(!hit||qtt.d<=0))writeTT({p.h,(int16_t)((C.searchfix&4)?qbest:a),0,(int8_t)(a<=old?-1:0),bm});return (C.searchfix&4)?qbest:a;}
int search(const Pos&p,int d,int a,int z,int ply,int ext=0,bool nullOK=true,Move excluded={},bool cutNode=false){if(d<=0)return qs(p,a,z,ply);tick();if(ply>=100)return eval(p);a=max(a,-MATE+ply);z=min(z,MATE-ply-1);if(a>=z)return a;if(repetition(p,ply))return drawval(p);path[ply]=p.h;
 bool check=atk(p,p.k[idx(p.c)],-p.c),pv=z-a>1;TT t=readTT(p.h);bool hit=t.h==p.h;bool skip=excluded.a!=excluded.b;int old=a;
 if(!skip&&hit&&(t.d>=d||(C.tt&&!C.safe&&!(C.searchfix&64)&&t.d>=d-1&&t.d>=3&&t.flag==1&&t.v>=z+160))&&abs(t.v)<29000&&!pv&&p.hm<80){if(t.flag==0||t.flag==1&&t.v>=z||t.flag==-1&&t.v<=a)return t.v;}
 int key=ckey(p),key2=pkey(p),raw=check?0:eval(p),staticE=raw+(corr[idx(p.c)][key]+pieceCorr[idx(p.c)][key2])/48;bool nonpawn=p.occ[idx(p.c)]&~(p.bb[6+p.c]|p.bb[6+6*p.c]);if(C.tt==2&&!check&&hit&&(!(C.searchfix&1)||t.d>=d-1)&&abs(t.v)<27000&&((t.flag==1&&t.v>staticE)||(t.flag==-1&&t.v<staticE)||t.flag==0))staticE=C.evalblend?(3*staticE+t.v)/4:(staticE+t.v)/2;
 statStack[ply]=check?32001:staticE;bool improving=ply>=2&&statStack[ply-2]!=32001&&staticE>statStack[ply-2];
 if(!skip&&!pv&&!check&&nonpawn&&abs(z)<27000&&d<=6&&staticE-(improving?75:105)*d*C.rfp/100-((C.searchfix&2)?((p.phase<10?55:15)+(!improving?35:0)):0)>=z)return (C.algo&8)?(staticE+z)/2:staticE;
 if(!skip&&!pv&&!check&&d<=2&&staticE+((C.tactic&4)?320:220)*d<a){int v=qs(p,a,z,ply);if(v<=a)return v;}
 if(!skip&&nullOK&&!pv&&d>=3&&!check&&abs(z)<28000&&staticE>=z-(C.nmp&&improving?30:0)+((C.searchfix&512)?(p.phase<10?100:25):0)&&nonpawn&&(!(C.algo&8)||p.phase>5||d>=6)){Pos q=p;q.c=-p.c;q.ep=-1;q.hm=0;q.h=p.h^zs^ze[p.ep+1]^ze[0];int red=max(1,3+d/(C.nmp?4:5)+min(C.nmp?3:2,max(0,(staticE-z)/(C.nmp?140:180)))+tuneNullDelta);prevPiece[ply+1]=0;prevTo[ply+1]=0;int v=-search(q,d-red,-z,-z+1,ply+1,ext,false);if(v>=z&&abs(v)<29000){if((d<(C.safe?7:8)&&p.phase>=((C.searchfix&131072)?14:((C.tactic&32)?12:(C.safe?9:5))))||search(p,max(1,d-red),z-1,z,ply,ext,false)>=z)return v;}}
 if(!skip&&!pv&&!check&&d>=5&&abs(z)<26000&&staticE>=z-350){
 int pb=z+160-(improving?35:0);if(!hit||t.d<d-3||t.v>=pb){
 List cl;gen(p,cl,true);int cr[256];scoreMoves(p,cl,hit?t.m:Move{},ply,cr);for(int ci=0;ci<min(cl.n,5);ci++){Move m=pick(cl,cr,ci);if(see(p,m)<max(0,pb-staticE-75))continue;Pos q;if(!make(p,m,q))continue;prevPiece[ply+1]=p.b[m.a]+6;prevTo[ply+1]=m.b;int v=-qs(q,-pb,-pb+1,ply+1);if(v>=pb)v=-search(q,d-4,-pb,-pb+1,ply+1,ext,false);if(v>=pb){if(!hit||t.d<=d-3)writeTT({p.h,(int16_t)v,(int8_t)(d-3),1,m});return v-(pb-z);}}
 }}
 if(!hit&&d>=5&&!pv&&!skip&&(!(C.searchfix&1024)||(!check&&d>=7)))d--;if(C.iir&&!hit&&pv&&!check&&!skip&&d>=7)d--;
 List l;int ranks[256];bool generated=false,quietGenerated=false,ttFirst=hit&&t.m.a!=t.m.b&&!(skip&&t.m==excluded);int n=0,best=-INF,quietCount=0;Move bm{};Move failed[256],failedCap[256];int nf=0,nfc=0;
 for(int i=-1;;i++){Move m;if(i==-1){if(!ttFirst)continue;m=t.m;}else{if(!generated){gen(p,l,!check&&(!pv||C.staged));scoreMoves(p,l,{},ply,ranks);generated=true;quietGenerated=check||(pv&&!C.staged);}if(!quietGenerated&&(i>=l.n||*max_element(ranks+i,ranks+l.n)<=15000)){int before=l.n;gen(p,l,false,true);for(int j=before;j<l.n;j++)ranks[j]=order(p,l.m[j],{},ply);quietGenerated=true;}if(i>=l.n)break;m=pick(l,ranks,i);if((ttFirst&&m==t.m)||(skip&&m==excluded))continue;}Pos q;if(!make(p,m,q))continue;n++;bool gives=atk(q,q.k[idx(q.c)],p.c),quiet=!p.b[m.b]&&!m.s;int extend=check&&(pv||(C.checkext&&d>=4))&&ext<3?1:0,v;
 if((C.tactic&2)&&!check&&gives&&ext<2&&d>=2&&(pv||n<=2)&&see(p,m)>=0)extend=max(extend,1);
 if(!skip&&ext<4&&d>=7&&hit&&m==t.m&&t.flag>=0&&t.d>=d-3&&abs(t.v)<27000){int sb=t.v-4*d;int s=search(p,(d-1)/2,sb-1,sb,ply,ext,false,m);if(s<sb)extend=max(extend,1+(s<sb-75&&!pv&&ext<3));statStack[ply]=check?32001:staticE;}
 if((C.tactic&64)&&ext<2&&d>=2&&(pv||((C.searchfix&2048)&&d<=5&&n<=2))&&(m.s>=2&&m.s<=5||(p.b[m.b]&&m.b==prevTo[ply]&&see(p,m)>=0)))extend=max(extend,1);
 int dd=d-1+extend;bool killer=m.id()==killers[ply][0]||m.id()==killers[ply][1];int h=hscore(p,m,ply);prevPiece[ply+1]=p.b[m.a]+6;prevTo[ply+1]=m.b;
 bool advanced=abs(p.b[m.a])==1&&((p.c==1?m.b>>4:7-(m.b>>4))>=5);if(quiet)quietCount++;
 if(n>1&&!skip&&!pv&&!check&&!gives&&best>-28000&&abs(a)<27000){
 if(quiet&&!killer&&!advanced&&d<=5&&quietCount>(improving?4+d*d*2:3+d*d)+(C.margin?d+2:0)&&(!(C.searchfix&16384)||h<1000))continue;
 if(quiet&&!killer&&!advanced&&d<=3&&staticE+(C.margin?180:150)*d+80<a&&h<3500)continue;
 if((C.algo&2)&&quiet&&!advanced&&!killer&&d<=4&&n>=4&&h<-1800*d&&staticE+120*d<a)continue;
 if(!quiet&&d<=3&&!m.s&&see(p,m)<-((C.tactic&4)?150:90)*d-((C.searchfix&8192)?(m.b==prevTo[ply]?100:40)+(p.phase<10?40:0):0))continue;
 }
 if(n==1)v=-search(q,dd,-z,-a,ply+1,ext+extend,true,{},!cutNode);
 else{int red=0;if(d>=3&&n>=3&&quiet&&!check&&!gives&&!killer){red=reductions[min(d,63)][min(n,255)]+(!pv);red-=h>2500;red-=h>6500;red+=h<-3500;red+=h<-7500;red-=advanced;red-=improving&&(pv||C.lmr<100);if(C.searchfix&32){red-=pv;red-=h>500;red+=!pv&&h<-1500;}if(C.searchfix&32768){red-=h>1200;red-=pv&&hit&&t.flag==0;red+=cutNode&&!pv&&h<-800;red-=staticE>old+100&&improving;}if(C.algo&1){red+=cutNode&&!pv;red-=pv;red-=hit&&t.flag==0;red+=!improving&&staticE+100<a&&h<1000;}red=max(0,min(dd-1,red));}if((C.searchfix&16)&&d>=4&&n>=5&&!quiet&&!check&&!gives&&!m.s&&see(p,m)<-100)red=max(0,min(dd-1,1+(!pv)));v=-search(q,dd-red,-a-1,-a,ply+1,ext+extend,true,{},true);if(red&&v>a)v=-search(q,dd,-a-1,-a,ply+1,ext+extend,true,{},!cutNode);if(v>a&&v<z)v=-search(q,dd,-z,-a,ply+1,ext+extend,true,{},!cutNode);}
 if(v>best){best=v;bm=m;}if(v>a)a=v;if(a>=z){if(quiet){if(C.orderfix&1)counterMoves[prevPiece[ply]][prevTo[ply]]=m;if(killers[ply][0]!=m.id()){killers[ply][1]=killers[ply][0];killers[ply][0]=m.id();}int bonus=(C.orderfix&8)?min(1800,24*d*d+100+clamp((best-z)/4,0,120)):(C.history==2?min(1600,24*d*d+80):min(2000,d*d*40));bonus=clamp(bonus*tuneHistoryPct/100,0,2400);int &h=hist[idx(p.c)][m.id()];h+=bonus-bonus*h/12000;hupdate(p,m,ply,bonus);for(int j=0;j<nf;j++){hupdate(p,failed[j],ply,-bonus);int &h=hist[idx(p.c)][failed[j].id()];h-=bonus+bonus*h/12000;}}else{int &ch=capHist[idx(p.c)][abs(p.b[m.a])][m.b][abs(p.b[m.b])];ch+=min(1800,d*d*30)-min(1800,d*d*30)*ch/10000;}if((C.algo&16)||(C.orderfix&32)){int malus=min(1000,d*d*18);for(int j=0;j<nfc;j++){Move f=failedCap[j];int &ch=capHist[idx(p.c)][abs(p.b[f.a])][f.b][abs(p.b[f.b])];ch-=malus+malus*ch/10000;}}break;}if(quiet)failed[nf++]=m;else if((C.algo&16)||(C.orderfix&32))failedCap[nfc++]=m;
 }
 if(!n)return skip?a:check?-MATE+ply:drawval(p);if(skip)return best;
 if(d>=3&&!check&&bm.a!=bm.b&&!p.b[bm.b]&&!bm.s&&abs(best)<28000&&(best>old&&best<z||best>=z&&best>staticE||best<=old&&best<staticE)){int &ch=corr[idx(p.c)][key];int target=clamp((best-raw)*20,-2400,2400);int strength=(C.searchfix&524288)&&!(best>old&&best<z)?max(1,min(d,8)/2):min(d,8);ch+=(target-ch)*strength/32;int &ch2=pieceCorr[idx(p.c)][key2];ch2+=(target-ch2)*strength/40;}if(!hit||d>=t.d-1||best>old&&best<z){writeTT({p.h,(int16_t)best,(int8_t)d,(int8_t)(best>=z?1:best<=old?-1:0),bm});}return best;
}
string moveStr(Move m){if(m.a==m.b)return "";string s=sq(m.a)+sq(m.b);if(m.s>=2&&m.s<=5)s+=" pnbrqk"[m.s];return s;}
#include "rank.inc"
struct Result{Move best;int score,depth;long long nodes;};
Result worker(Pos p,int ms,int tid,Clock::time_point stop){rootSide=p.c;drawBias=0;nodes=0;if(gameHist.empty()){memset(corr,0,sizeof corr);memset(pieceCorr,0,sizeof pieceCorr);memset(cont,0,sizeof cont);memset(capHist,0,sizeof capHist);memset(hist,0,sizeof hist);memset(counterMoves,0,sizeof counterMoves);}deadline=stop;memset(killers,0,sizeof killers);path[0]=p.h;List l;gen(p,l);vector<Move> root;vector<Pos> children;vector<Move> original;int rootIndex[16384]{};for(int i=0;i<l.n;i++){Pos q;if(make(p,l.m[i],q)){rootIndex[l.m[i].id()]=root.size();root.push_back(l.m[i]);original.push_back(l.m[i]);children.push_back(q);}}auto child=[&](Move m)->Pos{int ix=rootIndex[m.id()];if(original[ix]==m)return children[ix];for(int j=0;j<(int)children.size();j++)if(original[j]==m)return children[j];Pos q;make(p,m,q);return q;};if(root.empty())return {{},atk(p,p.k[idx(p.c)],-p.c)?-MATE:0,0,0};
if(tid>0&&root.size()>1)rotate(root.begin(),root.begin()+tid%root.size(),root.end());{TT t=readTT(p.h);vector<pair<int,Move>> scored;for(auto m:root){Pos q=child(m);int base=rootBase(p,m,q);scored.push_back({t.h==p.h&&m==t.m?1000000:base+(rankEnabled?rankBonus(p,m,q,base):0),m});}stable_sort(scored.begin(),scored.end(),[](auto&a,auto&b){return a.first>b.first;});for(size_t k=0;k<root.size();k++)root[k]=scored[k].second;}
Move best=root[0];int score=0,depth=0;for(int d=1+(tid%2);d<=40;d++){if(tid>0&&d>3&&(d+tid)%6==0)continue;int width=d>=5?clamp((C.root?48:24)+abs(score)/12,C.root?48:32,C.root?150:100):INF,lo=d>=5?max(-INF,score-width):-INF,hi=d>=5?min(INF,score+width):INF;Move verified=best;int vs=score,vd=depth;try{for(;;){int a=lo;Move bm=best;int mv=0,bv=-INF;vector<pair<int,Move>> ranked;for(Move m:root){Pos q=child(m);int v;prevPiece[1]=p.b[m.a]+6;prevTo[1]=m.b;if(!mv++)v=-search(q,d-1,-hi,-a,1);else{int red=C.rootguard!=3&&!(C.tactic&8)&&d>=5&&mv>=8&&!p.b[m.b]&&!m.s&&!atk(q,q.k[idx(q.c)],p.c)?1+(mv>=12&&d>=7):0;v=-search(q,d-1-red,-a-1,-a,1);if(red&&v>a)v=-search(q,d-1,-a-1,-a,1);if(v>a&&v<hi)v=-search(q,d-1,-hi,-a,1);}if(v>lo&&v<hi&&v>a&&mv>1&&bv>lo&&bv<hi){verified=m;vs=v;vd=d;}ranked.push_back({v,m});if(v>bv){bv=v;bm=m;}a=max(a,v);if(a>=hi)break;}if(bv<=lo&&lo>-INF){width*=2;lo=max(-INF,(C.searchfix&(8|65536))?min(score-width,bv-width/2):score-width);if(C.searchfix&65536)hi=min(INF,hi+width/4);continue;}if(bv>=hi&&hi<INF){if(C.root&&!C.rootguard&&bm.a!=bm.b){verified=bm;vs=bv;vd=d;}rotate(root.begin(),find(root.begin(),root.end(),bm),find(root.begin(),root.end(),bm)+1);width*=2;hi=min(INF,(C.searchfix&8)?max(score+width,bv+width/4):score+width);continue;}score=bv;best=bm;depth=d;writeTT({p.h,(int16_t)score,(int8_t)d,0,best});stable_sort(ranked.begin(),ranked.end(),[](auto&a,auto&b){return a.first>b.first;});if(ranked.size()==root.size())for(int i=0;i<(int)root.size();i++)root[i]=ranked[i].second;else rotate(root.begin(),find(root.begin(),root.end(),best),find(root.begin(),root.end(),best)+1);break;}if(abs(score)>29000)break;}catch(Abort&){if(vd>depth&&C.rootguard!=2&&(!(C.orderfix&64)||vs>score-80)){best=verified;score=vs;depth=vd;}break;}if(Clock::now()>=deadline)break;}
 return {best,score,depth,nodes};
}
int workers=3;
struct Pool{
 mutex mu;condition_variable cv,done;int epoch=0,finished=0;bool quit=false;Pos pos;int ms;Clock::time_point stop;vector<thread> ts;vector<Result> results;
 Pool(int n):results(n){for(int i=0;i<n;i++)ts.emplace_back([&,i]{int e=0;for(;;){unique_lock<mutex> lk(mu);cv.wait(lk,[&]{return quit||epoch!=e;});if(quit)return;e=epoch;Pos p=pos;int m=ms;auto st=stop;lk.unlock();auto r=worker(p,m,i,st);lk.lock();results[i]=r;if(++finished==(int)results.size())done.notify_one();}});}
 ~Pool(){ {lock_guard<mutex> lk(mu);quit=true;}cv.notify_all();for(auto&t:ts)t.join();}
 vector<Result> run(Pos p,int m){unique_lock<mutex> lk(mu);pos=p;ms=m;finished=0;stop=Clock::now()+chrono::milliseconds(m);++epoch;cv.notify_all();done.wait(lk,[&]{return finished==(int)results.size();});return results;}
};
unique_ptr<Pool> searchPool;
Result searchBest(Pos p,int ms){
 if(C.ttage==2)ttGeneration.fetch_add(1,memory_order_relaxed);
 if(workers>1&&(!searchPool||(int)searchPool->results.size()!=workers)){searchPool.reset();searchPool=make_unique<Pool>(workers);}
 if(gameHist.empty())for(size_t i=0;i<TT_SIZE;i++){tt[i].lock.store(0,memory_order_relaxed);tt[i].data.store(0,memory_order_relaxed);}
 auto results=workers==1?vector<Result>{worker(p,ms,0,Clock::now()+chrono::milliseconds(ms))}:searchPool->run(p,ms);
 if(results.empty())return {{},0,0,0};
 int mn=INF;for(auto x:results)mn=min(mn,x.score);
 map<int,int> votes;long long total=0;
 for(auto x:results){if(x.best.a!=x.best.b)votes[x.best.id()]+=(max(1,x.score-mn+20))*max(1,x.depth);total+=x.nodes;}
 Result best=results[0];best.nodes=total;
 for(auto x:results)if((x.depth>best.depth&&x.best==best.best)||(x.best.a!=x.best.b&&(votes[x.best.id()]>votes[best.best.id()]||(abs(x.score)>29000&&x.score>best.score)))){long long n=best.nodes;best=x;best.nodes=n;}
 return best;
}
void go(Pos p,int ms){stopSearch.store(false,memory_order_relaxed);Result best=searchBest(p,ms);cout<<"{\"best\":\""<<moveStr(best.best)<<"\",\"score\":"<<best.score<<",\"depth\":"<<best.depth<<",\"nodes\":"<<best.nodes<<",\"threads\":"<<workers<<",\"static\":"<<eval(p)<<"}"<<endl;}

const string START_FEN="rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
filesystem::path programDir;
filesystem::path modelPath;
string selectedVersion="V1220";
unordered_map<uint64_t,string> openingBook;
bool validFenInput(const string&text);
void uciOut(const string&s);
void loadOpeningBook(){
 openingBook.clear();
 if(selectedVersion!="V1234"&&selectedVersion!="V1235"&&selectedVersion!="V1236"&&selectedVersion!="V1237"&&selectedVersion!="V1238"&&selectedVersion!="V1241"&&selectedVersion!="V1242"&&selectedVersion!="V1243"&&selectedVersion!="V1244"&&selectedVersion!="V1245"&&selectedVersion!="V1250"&&selectedVersion!="V1261"&&selectedVersion!="V1262"&&selectedVersion!="V1263"&&selectedVersion!="V1264"&&selectedVersion!="V1265")return;
 ifstream in(programDir/(selectedVersion=="V1236"?"opening_book_v1236.tsv":(selectedVersion=="V1235"||selectedVersion=="V1237"||selectedVersion=="V1238"||selectedVersion=="V1241"||selectedVersion=="V1242"||selectedVersion=="V1243"||selectedVersion=="V1244"||selectedVersion=="V1245"||selectedVersion=="V1250"||selectedVersion=="V1261"||selectedVersion=="V1262"||selectedVersion=="V1263"||selectedVersion=="V1264"||selectedVersion=="V1265")?"opening_book_v1235.tsv":"opening_book.tsv"));
 if(!in){uciOut("info string opening book missing; using search");return;}
 string line;
 while(getline(in,line)){
  auto tab=line.find('\t');if(tab==string::npos)continue;
  string f=line.substr(0,tab),m=line.substr(tab+1);
  if(!validFenInput(f)||m.size()<4||m.size()>5)continue;
  openingBook[fen(f,true).h]=m;
 }
 // Only the learned versions overlay teacher-verified positions.
 if(selectedVersion=="V1261"||selectedVersion=="V1262"||selectedVersion=="V1263"||selectedVersion=="V1264"){
  auto overlay=[&](const char*name){
   ifstream file(programDir/name);string line;
   while(getline(file,line)){
    auto tab=line.find('\t');if(tab==string::npos)continue;
    string f=line.substr(0,tab),m=line.substr(tab+1);
    if(validFenInput(f)&&m.size()>=4&&m.size()<=5)openingBook[fen(f,true).h]=m;
   }
  };
  if(selectedVersion=="V1263"||selectedVersion=="V1264")overlay("policy_gated.tsv");
  else {
   overlay("policy_opening.tsv");
   if(selectedVersion=="V1262")overlay("policy_tactical.tsv");
  }
 }
}
mutex uciOutputMutex;
thread uciSearchThread;
atomic<bool> uciSearching{false};
void uciOut(const string&s){lock_guard<mutex>lk(uciOutputMutex);cout<<s<<endl;cout.flush();}
string lowerAscii(string s){for(char&c:s)c=(char)tolower((unsigned char)c);return s;}
void stopAndJoin(){if(uciSearchThread.joinable()){stopSearch.store(true,memory_order_relaxed);uciSearchThread.join();}uciSearching.store(false,memory_order_relaxed);}
void setConfigValue(const string&k,int n){
 if(k=="rfp")C.rfp=n;if(k=="lmr")C.lmr=n;if(k=="nmp")C.nmp=n;if(k=="order")C.order=n;if(k=="q")C.q=n;if(k=="root")C.root=n;if(k=="fast")C.fast=n;if(k=="tt")C.tt=n;if(k=="net")C.net=n;if(k=="history")C.history=n;if(k=="iir")C.iir=n;if(k=="safe")C.safe=n;if(k=="staged")C.staged=n;if(k=="margin")C.margin=n;if(k=="ttage")C.ttage=n;if(k=="evalblend")C.evalblend=n;if(k=="checkext")C.checkext=n;if(k=="rootguard")C.rootguard=n;if(k=="tactic")C.tactic=n;if(k=="searchfix")C.searchfix=n;if(k=="orderfix")C.orderfix=n;if(k=="algo")C.algo=n;
}
bool loadConfigFile(const filesystem::path&path){ifstream in(path);if(!in)return false;string k;int n;while(in>>k>>n)setConfigValue(k,n);return true;}
void resetSearchConfig(){C=Config{};configure(425);}
filesystem::path versionConfigPath(const string&v){filesystem::path p=programDir/(v+".txt");if(filesystem::exists(p))return p;p=programDir/"configs"/(v+".txt");if(filesystem::exists(p))return p;return programDir/"aya"/"train"/"configs"/(v+".txt");}
filesystem::path versionNetPath(const string&v){filesystem::path p=programDir/(v+"_best.txt");if(filesystem::exists(p))return p;p=programDir/"models"/(v+"_best.txt");if(filesystem::exists(p))return p;return programDir/"aya"/"train"/(v+"_best.txt");}
bool validVersion(const string&v){if(v.size()<2||v[0]!='V')return false;for(size_t i=1;i<v.size();i++)if(!isdigit((unsigned char)v[i]))return false;return true;}
bool loadVersion(const string&v){
 if(!validVersion(v))return false;
 auto cfg=versionConfigPath(v),net=versionNetPath(v);
 if(!filesystem::exists(cfg)||!filesystem::exists(net))return false;
 resetSearchConfig();loadConfigFile(cfg);
 baseLmr=C.lmr;baseRfp=C.rfp;tuneNullDelta=0;tuneHistoryPct=100;
 for(int d=1;d<64;d++)for(int n=1;n<256;n++)reductions[d][n]=1+int(log(double(d))*log(double(n))/(2.20*C.lmr/100.0));
 load(modelPath.string());nnload(modelPath.string(),net.string());
 selectedVersion=v;rankEnabled=false;rankWeights.fill(0.);
 if(v=="V1265"){
  ifstream f(programDir/"rank_weights.txt");
  for(auto &w:rankWeights)if(!(f>>w))throw runtime_error("rank_weights.txt missing or invalid");
  rankEnabled=true;
 }
 loadOpeningBook();searchPool.reset();clearTT();return true;
}
bool validFenInput(const string&text){
 istringstream in(text);vector<string> f;string t;while(in>>t)f.push_back(t);if(f.size()!=6)return false;
 int kings[2]={0,0},pieces=0,rankSquares=0,ranks=1;
 for(char c:f[0]){if(c=='/'){if(rankSquares!=8||ranks>=8)return false;ranks++;rankSquares=0;continue;}if(c>='1'&&c<='8'){rankSquares+=c-'0';if(rankSquares>8)return false;continue;}if(string("pnbrqkPNBRQK").find(c)==string::npos)return false;rankSquares++;pieces++;if(rankSquares>8)return false;if(c=='k')kings[1]++;if(c=='K')kings[0]++;}
 if(ranks!=8||rankSquares!=8||pieces>32||kings[0]!=1||kings[1]!=1)return false;
 if(f[1]!="w"&&f[1]!="b")return false;
 if(f[2]!="-"){set<char>seen;for(char c:f[2]){if(string("KQkq").find(c)==string::npos||!seen.insert(c).second)return false;}}
 if(f[3]!="-"){if(f[3].size()!=2||f[3][0]<'a'||f[3][0]>'h'||(f[1]=="w"?f[3][1]!='6':f[3][1]!='3'))return false;}
 try{size_t n=0;int hm=stoi(f[4],&n);if(n!=f[4].size()||hm<0)return false;n=0;int fm=stoi(f[5],&n);if(n!=f[5].size()||fm<1)return false;}catch(...){return false;}
 return true;
}
bool parseUciMove(const Pos&p,const string&s,Move&out){
 if(s.size()!=4&&s.size()!=5)return false;
 if(s.size()==5&&string("qrbn").find((char)tolower((unsigned char)s[4]))==string::npos)return false;
 List l;gen(p,l);
 for(int i=0;i<l.n;i++){Move m=l.m[i];Pos q;if(make(p,m,q)&&moveStr(m)==lowerAscii(s)){out=m;return true;}}
 return false;
}
bool setPosition(const string&line,Pos&current,string&error){
 istringstream in(line);string command,kind;in>>command>>kind;
 Pos p;vector<uint64_t>hist;vector<string>moves;string token;
 if(kind=="startpos")p=fen(START_FEN);
 else if(kind=="fen"){
  vector<string>fields(6);for(auto&field:fields)if(!(in>>field)){error="position fen needs six FEN fields";return false;}
  string f;for(auto&field:fields){if(!f.empty())f+=' ';f+=field;}
  if(!validFenInput(f)){error="invalid FEN";return false;}
  p=fen(f);
 }else{error="position must start with startpos or fen";return false;}
 if(in>>token){if(token!="moves"){error="expected moves after position";return false;}while(in>>token)moves.push_back(token);}
 for(const string&mstr:moves){Move m;if(!parseUciMove(p,mstr,m)){error="illegal UCI move "+mstr;return false;}hist.push_back(p.h);Pos q;if(!make(p,m,q)){error="illegal UCI move "+mstr;return false;}p=q;}
 current=p;gameHist=move(hist);return true;
}
int goBudgetMs(const string&line,int side){
 istringstream in(line);string token;in>>token;long long wtime=-1,btime=-1,winc=0,binc=0,movetime=-1,movestogo=0;
 while(in>>token){long long value;if(token=="wtime"&&in>>value)wtime=value;else if(token=="btime"&&in>>value)btime=value;else if(token=="winc"&&in>>value)winc=value;else if(token=="binc"&&in>>value)binc=value;else if(token=="movetime"&&in>>value)movetime=value;else if(token=="movestogo"&&in>>value)movestogo=value;}
 if(movetime>=0){long long safety=min(300LL,max(5LL,movetime/25));return (int)clamp(movetime-safety,1LL,300000LL);}
 long long remain=side==1?wtime:btime,inc=side==1?winc:binc;
 if(remain<0)return 1000;
 remain=max(0LL,remain);long long reserve=min(remain/4,max(30LL,min(1200LL,remain/35)));
 long long usable=max(1LL,remain-reserve);long long moves=movestogo>0?clamp(movestogo,1LL,80LL):30LL;
 long long budget=usable/moves+(3*max(0LL,inc))/4;budget=min(budget,max(1LL,usable/4));
 return (int)clamp(budget,1LL,300000LL);
}
#include "guard.inc"
void handleGo(const string&line,const Pos&position){
 stopAndJoin();stopSearch.store(false,memory_order_relaxed);Pos p=position;
 if(selectedVersion=="V1234"||selectedVersion=="V1235"||selectedVersion=="V1236"||selectedVersion=="V1237"||selectedVersion=="V1238"||selectedVersion=="V1241"||selectedVersion=="V1242"||selectedVersion=="V1243"||selectedVersion=="V1244"||selectedVersion=="V1245"||selectedVersion=="V1250"||selectedVersion=="V1261"||selectedVersion=="V1262"||selectedVersion=="V1263"||selectedVersion=="V1264"||selectedVersion=="V1265"){
  auto it=openingBook.find(p.h);Move m;
  if(it!=openingBook.end()&&parseUciMove(p,it->second,m)){
   uciOut("info string opening book");uciOut("bestmove "+it->second);return;
  }
 }
 int budget=goBudgetMs(line,p.c);
 int guardMs=selectedVersion=="V1264"&&budget>=20?clamp(budget/4,4,150):0;
 uciSearching.store(true,memory_order_relaxed);
 uciSearchThread=thread([p,budget,guardMs](){auto start=Clock::now();Result r;try{r=searchBest(p,max(1,budget-guardMs));}catch(...){r={{},0,0,0};}
 bool bestLegal=false,anyLegal=false;Move firstLegal{};List l;gen(p,l);for(int i=0;i<l.n;i++){Pos q;if(make(p,l.m[i],q)){if(!anyLegal)firstLegal=l.m[i];anyLegal=true;if(l.m[i]==r.best)bestLegal=true;}}
  if(!anyLegal){uciOut("bestmove 0000");uciSearching.store(false,memory_order_relaxed);return;}
  if(!bestLegal)r.best=firstLegal;
  if(guardMs&&!stopSearch.load(memory_order_relaxed)){
   auto g=verifyRoot(p,r.best,guardMs);
   bool changed=!(g.move==r.best);
   if(changed){r.best=g.move;r.score=g.score;r.depth=g.depth;}
   uciOut("info string guard depth "+to_string(g.depth)+" delta "+to_string(g.delta)+" changed "+to_string(changed)+" nodes "+to_string(g.nodes));
  }
  auto elapsed=max(1LL,(long long)chrono::duration_cast<chrono::milliseconds>(Clock::now()-start).count());
  if(abs(r.score)>=29000){int mate=max(1,(MATE-abs(r.score)+1)/2);if(r.score<0)mate=-mate;uciOut("info depth "+to_string(r.depth)+" score mate "+to_string(mate)+" nodes "+to_string(r.nodes)+" time "+to_string(elapsed));}
  else uciOut("info depth "+to_string(r.depth)+" score cp "+to_string(r.score)+" nodes "+to_string(r.nodes)+" time "+to_string(elapsed));
  string best=moveStr(r.best);if(best.empty())best="0000";uciOut("bestmove "+best);uciSearching.store(false,memory_order_relaxed);
 });
}
void setOption(const string&line){
 size_t n=line.find("name ");if(n==string::npos)return;n+=5;size_t v=line.find(" value ",n);string name=lowerAscii(line.substr(n,v==string::npos?string::npos:v-n));string value=v==string::npos?"":line.substr(v+7);
 while(!name.empty()&&isspace((unsigned char)name.back()))name.pop_back();while(!value.empty()&&isspace((unsigned char)value.front()))value.erase(value.begin());while(!value.empty()&&isspace((unsigned char)value.back()))value.pop_back();
 if(name=="threads"){try{int n=stoi(value);stopAndJoin();workers=clamp(n,1,16);searchPool.reset();}catch(...){}}
 else if(name=="version"){stopAndJoin();try{if(!loadVersion(value))uciOut("info string unknown or incomplete model "+value);}catch(const exception&e){uciOut(string("info string model load failed: ")+e.what());}}
 else if(name=="searchtuning"){
  stopAndJoin();istringstream in(value);int l,r,n,h;string extra;
  if((in>>l>>r>>n>>h)&&!(in>>extra)&&l>=-15&&l<=15&&r>=-20&&r<=20&&n>=-1&&n<=1&&h>=75&&h<=125&&baseLmr+l>=50&&baseRfp+r>=50){
   C.lmr=baseLmr+l;C.rfp=baseRfp+r;tuneNullDelta=n;tuneHistoryPct=h;
   for(int d=1;d<64;d++)for(int k=1;k<256;k++)reductions[d][k]=1+int(log(double(d))*log(double(k))/(2.20*C.lmr/100.0));
   searchPool.reset();clearTT();
  }else uciOut("info string invalid SearchTuning");
 }
 else if(name=="rankweights"){
  stopAndJoin();istringstream input(value);RFVec next{};bool ok=selectedVersion=="V1265";
  for(double &w:next)if(!(input>>w)||!isfinite(w)||abs(w)>10)ok=false;
  string extra;if(input>>extra)ok=false;
  if(ok){rankWeights=next;rankEnabled=true;clearTT();}
  else uciOut("info string invalid RankWeights");
 }
 else if(name=="onlinenet"){stopAndJoin();try{if(value.empty())throw runtime_error("empty path");nnload(modelPath.string(),value);clearTT();}catch(const exception&e){uciOut(string("info string online net failed: ")+e.what());}}
}
void uciLoop(){
 Pos current=fen(START_FEN);string line;
 while(getline(cin,line)){
  istringstream in(line);string cmd;in>>cmd;cmd=lowerAscii(cmd);if(cmd.empty())continue;
  if(cmd=="uci"){uciOut("id name Ayanokoji UCI "+selectedVersion);uciOut("id author Ayanokoji project");uciOut("option name Threads type spin default 1 min 1 max 16");uciOut("option name Version type string default V1220");uciOut("option name OnlineNet type string default <empty>");uciOut("option name RankWeights type string default <empty>");uciOut("option name SearchTuning type string default 0 0 0 100");uciOut("uciok");}
  else if(cmd=="isready")uciOut("readyok");
  else if(cmd=="setoption")setOption(line);
  else if(cmd=="ucinewgame"){stopAndJoin();gameHist.clear();clearTT();}
  else if(cmd=="position"){stopAndJoin();string error;if(!setPosition(line,current,error))uciOut("info string position rejected: "+error);}
  else if(cmd=="go")handleGo(line,current);
  else if(cmd=="stop")stopAndJoin();
  else if(cmd=="ponderhit"){}
  else if(cmd=="quit"){stopAndJoin();break;}
 }
 stopAndJoin();
}
uint64_t perft(const Pos&p,int d){if(!d)return 1;List l;gen(p,l);List staged;gen(p,staged,true);gen(p,staged,false,true);auto packed=[](Move m){return (int(m.a)<<16)|(int(m.b)<<8)|m.s;};vector<int> a,b;for(int i=0;i<l.n;i++)a.push_back(packed(l.m[i]));for(int i=0;i<staged.n;i++)b.push_back(packed(staged.m[i]));sort(a.begin(),a.end());sort(b.begin(),b.end());if(a!=b)throw runtime_error("staged generation mismatch");uint64_t n=0;for(int i=0;i<l.n;i++){Pos q;if(make(p,l.m[i],q)){if(netOn){Pos ref=q;nnrefresh(ref,0);nnrefresh(ref,1);if(memcmp(q.acc,ref.acc,sizeof q.acc))throw runtime_error("incremental accumulator mismatch");}n+=perft(q,d-1);}}return n;}
int main(int argc,char**argv){
 if(argc>1&&string(argv[1])=="--rankdata"){
  try{
   programDir=filesystem::absolute(argv[0]).parent_path();
   modelPath=programDir/"model_v5_tuned.json";
   resetSearchConfig();init();if(!loadVersion("V1250"))throw runtime_error("V1250 missing");
   string line;cout<<setprecision(7);
   while(getline(cin,line)){
    if(!validFenInput(line)){cout<<"[]\n";continue;}
    Pos p=fen(line);List l;gen(p,l);bool first=true;cout<<"[";
    for(int i=0;i<l.n;i++){
     Move m=l.m[i];Pos q;if(!make(p,m,q))continue;
     int base=rootBase(p,m,q);auto f=rankFeatures(p,m,q,base);
     if(!first)cout<<",";first=false;cout<<"[\""<<moveStr(m)<<"\","<<base;
     for(double v:f)cout<<","<<v;
     cout<<"]";
    }cout<<"]\n";
   }return 0;
  }catch(const exception&e){cerr<<e.what()<<endl;return 2;}
 }

 bool uciMode=false;for(int i=1;i<argc;i++)if(string(argv[i])=="--uci"||string(argv[i])=="--perft")uciMode=true;
 filesystem::path exePath=filesystem::absolute(argv[0]);if(exePath.stem()=="aya_uci")uciMode=true;
 if(uciMode){
  try{
   programDir=filesystem::absolute(argv[0]).parent_path();if(programDir.empty())programDir=filesystem::current_path();
   modelPath=programDir/"model_v5_tuned.json";if(!filesystem::exists(modelPath))throw runtime_error("model_v5_tuned.json missing beside executable");
   resetSearchConfig();workers=1;init();for(int d=1;d<64;d++)for(int n=1;n<256;n++)reductions[d][n]=1+int(log(double(d))*log(double(n))/(2.20*C.lmr/100.0));
   if(!loadVersion("V1265"))throw runtime_error("V1265 network/config not found beside executable");
   if(argc>=4&&string(argv[1])=="--perft"){string testFen=argv[2];int depth=atoi(argv[3]);if(depth<0||depth>8)throw runtime_error("perft depth must be 0..8");if(!validFenInput(testFen))throw runtime_error("invalid perft FEN");cout<<perft(fen(testFen),depth)<<endl;return 0;}
   uciLoop();return 0;
  }catch(const exception&e){cerr<<"Ayanokoji UCI startup error: "<<e.what()<<endl;return 2;}
 }
 if(auto v=getenv("AYA_VARIANT"))configure(atoi(v));if(auto f=getenv("AYA_CONFIG")){ifstream in(f);string k;int n;while(in>>k>>n){
if(k=="rfp")C.rfp=n;
if(k=="lmr")C.lmr=n;
if(k=="nmp")C.nmp=n;
if(k=="order")C.order=n;
if(k=="q")C.q=n;
if(k=="root")C.root=n;
if(k=="fast")C.fast=n;
if(k=="tt")C.tt=n;
if(k=="net")C.net=n;
if(k=="history")C.history=n;
if(k=="iir")C.iir=n;
if(k=="safe")C.safe=n;
if(k=="staged")C.staged=n;
if(k=="margin")C.margin=n;
if(k=="ttage")C.ttage=n;
if(k=="evalblend")C.evalblend=n;
if(k=="checkext")C.checkext=n;
if(k=="rootguard")C.rootguard=n;
if(k=="tactic")C.tactic=n;
if(k=="searchfix")C.searchfix=n;
if(k=="orderfix")C.orderfix=n;
if(k=="algo")C.algo=n;
}}if(auto t=getenv("AYA_THREADS"))workers=clamp(atoi(t),1,12);init();for(int d=1;d<64;d++)for(int n=1;n<256;n++)reductions[d][n]=1+int(log(double(d))*log(double(n))/(2.20*C.lmr/100.0));string model=argc>1?argv[1]:"model_v2.json";load(model);nnload(model);if(argc>2&&string(argv[2])=="--gpu-label"){string f;while(getline(cin,f)){auto p=fen(f);cout<<eval_raw(p)*p.c-nnval(p)<<" "<<nnval(p)<<endl;}return 0;}if(argc>4&&string(argv[4])=="perft"){cout<<perft(fen(argv[2]),atoi(argv[3]))<<endl;return 0;}if(argc>2){go(fen(argv[2]),argc>3?atoi(argv[3]):1000);return 0;}string l;while(getline(cin,l)){if(l.empty())continue;size_t i=l.find('|');try{gameHist.clear();size_t j=i==string::npos?string::npos:l.find('|',i+1);if(j!=string::npos){istringstream h(l.substr(j+1));string f;while(getline(h,f,';'))if(!f.empty())gameHist.push_back(fen(f,true).h);}go(fen(l.substr(0,i)),i==string::npos?1000:stoi(l.substr(i+1)));}catch(exception&e){cout<<"{\"error\":\""<<e.what()<<"\"}"<<endl;}}}
