// A bounded, independent tactical verification. No selective forward pruning.
struct GuardAbort {};
struct GuardState {
 Clock::time_point end;long long nodes=0;
 void tick(){
  ++nodes;
  if((nodes&31)==0&&(Clock::now()>=end||stopSearch.load(memory_order_relaxed)||nodes>=60000))throw GuardAbort{};
 }
 void check(){if(Clock::now()>=end||stopSearch.load(memory_order_relaxed))throw GuardAbort{};}
};
int guardQ(const Pos&p,int a,int z,int ply,int left,GuardState &g){
 g.tick();bool check=atk(p,p.k[idx(p.c)],-p.c);
 int stand=eval(p);
 if(left<=0)return stand;
 if(!check){if(stand>=z)return stand;a=max(a,stand);}
 List l;gen(p,l,!check);bool legal=false;int best=check?-INF:stand;
 for(int i=0;i<l.n;i++){
  Pos q;if(!make(p,l.m[i],q))continue;legal=true;
  int v=-guardQ(q,-z,-a,ply+1,left-1,g);
  best=max(best,v);a=max(a,v);if(a>=z)break;
 }
 return check&&!legal?-MATE+ply:best;
}
int guardSearch(const Pos&p,int d,int a,int z,int ply,GuardState &g){
 g.tick();if(d<=0)return guardQ(p,a,z,ply,2,g);
 List l;gen(p,l);int best=-INF;bool legal=false;
 int ranks[256];
 for(int i=0;i<l.n;i++){
  Move m=l.m[i];int cap=m.s==8?1:abs(p.b[m.b]);
  ranks[i]=(cap?10000+val[cap]-abs(p.b[m.a]):0)+(m.s>=2&&m.s<=5?8000:0);
 }
 for(int i=0;i<l.n;i++){
  Move m=pick(l,ranks,i);Pos q;if(!make(p,m,q))continue;legal=true;
  int v=-guardSearch(q,d-1,-z,-a,ply+1,g);
  best=max(best,v);a=max(a,v);if(a>=z)break;
 }
 if(!legal)return atk(p,p.k[idx(p.c)],-p.c)?-MATE+ply:0;
 return best;
}
struct GuardResult {Move move;int depth=0,delta=0,score=0;long long nodes=0;};
GuardResult verifyRoot(const Pos&p,Move original,int ms){
 GuardResult out{original};
 if(ms<4)return out;
 GuardState g{Clock::now()+chrono::milliseconds(ms)};
 vector<pair<int,Move>> order;
 List l;gen(p,l);
 for(int i=0;i<l.n;i++){
  Pos q;if(!make(p,l.m[i],q))continue;
  order.push_back({l.m[i]==original?1000000:-eval(q),l.m[i]});
 }
 stable_sort(order.begin(),order.end(),[](auto&a,auto&b){return a.first>b.first;});
 if(order.empty()||!(order[0].second==original))return out;
 for(int d=2;d<=4;d++){
  try{
   g.check();Pos q;make(p,original,q);
   int originalScore=-guardSearch(q,d-1,-INF,INF,1,g);
   int best=originalScore;Move bm=original;
   for(size_t i=1;i<order.size();i++){
    g.check();make(p,order[i].second,q);
    int v=-guardSearch(q,d-1,-INF,-best,1,g);
    if(v>best){best=v;bm=order[i].second;}
   }
   out.depth=d;out.delta=best-originalScore;out.score=best;
   // A shallow disagreement is not enough to replace the main search.
   out.move=(d>=3&&out.delta>=120)?bm:original;
  }catch(GuardAbort&){break;}
 }
 out.nodes=g.nodes;return out;
}
