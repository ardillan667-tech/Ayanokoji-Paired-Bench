constexpr int RF=26;
using RFVec=array<double,RF>;
bool rankEnabled=false;
RFVec rankWeights{};
int rootBase(const Pos&p,Move m,const Pos&q){
 return -eval(q)+(((C.tactic&16)||(C.orderfix&16))?
  ((p.b[m.b]||m.s)?clamp(see(p,m),-200,200)/2:0)+(atk(q,q.k[idx(q.c)],p.c)?35:0):0);
}
U movedAttacks(const Pos&q,int sq88,int piece){
 int s=a64(sq88),t=abs(piece),c=piece>0?1:-1;U occ=q.occ[0]|q.occ[1];
 if(t==1)return pawnA[idx(c)][s];
 if(t==2)return knightA[s];
 if(t==3)return ba(s,occ);
 if(t==4)return ra(s,occ);
 if(t==5)return ba(s,occ)|ra(s,occ);
 return kingA[s];
}
RFVec rankFeatures(const Pos&p,Move m,const Pos&q,int base){
 RFVec f{};int piece=abs(p.b[m.a]),cap=m.s==8?1:abs(p.b[m.b]);
 int se=(cap||m.s)?see(p,m):0;
 bool chk=atk(q,q.k[idx(q.c)],p.c),att=atk(q,m.b,q.c),def=atk(q,m.b,p.c);
 int x=a64(m.a),y=a64(m.b);
 auto center=[](int s){return 7.-abs(2*(s%8)-7)/2.-abs(2*(s/8)-7)/2.;};
 U attacks=movedAttacks(q,m.b,q.b[m.b]);
 f[0]=clamp(base,-800,800)/120.;f[1]=clamp(se,-500,500)/300.;
 f[2]=min(950,val[cap])/500.;f[3]=min(950,val[piece])/500.;
 f[4]=chk;f[5]=m.s>=2&&m.s<=5;f[6]=m.s==9||m.s==10;
 f[7]=att;f[8]=def;f[9]=att&&!def;
 f[10]=center(y)/7.;f[11]=(center(y)-center(x))/7.;
 f[12]=piece==1?((p.c==1?y/8:7-y/8)/6.):0.;
 f[13]=(piece==2||piece==3)&&((p.c==1?x/8:7-x/8)==0);
 f[14]=piece==5&&p.phase>=20;
 f[15]=cnt(attacks&zone[a64(q.k[idx(q.c)])])/4.;
 f[16]=bool(attacks&q.bb[6+5*q.c]);
 f[17]=bool(attacks&q.bb[6+4*q.c]);
 f[18]=cap&&se>=0;f[19]=cap&&se<0;
 for(int k=1;k<=5;k++)f[19+k]=piece==k;
 f[25]=p.phase/24.;
 return f;
}
int rankBonus(const Pos&p,Move m,const Pos&q,int base){
 RFVec f=rankFeatures(p,m,q,base);double v=0;
 for(int i=0;i<RF;i++)v+=f[i]*rankWeights[i];
 return clamp(int(round(v*120)),-120,120);
}
