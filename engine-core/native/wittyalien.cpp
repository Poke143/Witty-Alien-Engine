
// Witty Alien 0.5 - small original UCI chess engine (educational prototype)
// Board: 0x88 mailbox. Supports legal moves, castling, en-passant and promotion.
#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>

using namespace std;
static const string START_FEN="rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
static const int val[7]={0,100,320,330,500,900,20000};
struct Move { int from=-1,to=-1,promo=0; bool ep=false, castle=false; };
struct Undo { int captured=0, ep=-1, castle=0, half=0, full=1; };
struct Board { array<int,128> s{}; int side=1, castle=15, ep=-1, half=0, full=1; };
int color(int p){return p>0?1:(p<0?-1:0);} int type(int p){return abs(p);} bool ok(int x){return !(x&0x88);}
int sq(const string& a){if(a.size()<2)return -1; int f=a[0]-'a',r=a[1]-'1'; if(f<0||f>7||r<0||r>7)return -1; return r*16+f;}
string nameSq(int x){string z="a1";z[0]='a'+(x&7);z[1]='1'+(x>>4);return z;}
void setFen(Board& b,const string& fen){b=Board{};istringstream in(fen);string placement,turn,cast,eps;in>>placement>>turn>>cast>>eps>>b.half>>b.full;int r=7,f=0;for(char c:placement){if(c=='/'){r--;f=0;}else if(isdigit(c))f+=c-'0';else{int t=string(" pnbrqk").find(tolower(c)); if(t>0&&f<8&&r>=0)b.s[r*16+f]=(isupper(c)?1:-1)*t;f++;}}b.side=(turn=="b"?-1:1);b.castle=0;if(cast.find('K')!=string::npos)b.castle|=1;if(cast.find('Q')!=string::npos)b.castle|=2;if(cast.find('k')!=string::npos)b.castle|=4;if(cast.find('q')!=string::npos)b.castle|=8;b.ep=(eps!="-"?sq(eps):-1);}
int kingSq(const Board&b,int c){for(int i=0;i<128;i++)if(ok(i)&&b.s[i]==c*6)return i;return -1;}
bool attacked(const Board&b,int x,int by){
 for(int f:{-1,1}){int y=x-16*by-f;if(ok(y)&&b.s[y]==by*1)return true;}
 for(int d:{-33,-31,-18,-14,14,18,31,33}){int y=x+d;if(ok(y)&&b.s[y]==by*2)return true;}
 const int dirs[8]={-17,-16,-15,-1,1,15,16,17};
 for(int d:dirs){int y=x+d;int distance=1;while(ok(y)){int p=b.s[y];if(p){if(color(p)==by){int t=type(p);bool diag=(d==-17||d==-15||d==15||d==17);if(t==6||(distance==1&&t==1)||(diag&&(t==3||t==5))||(!diag&&(t==4||t==5)))return true;}break;}y+=d;distance++;}}
 return false;
}
void add(vector<Move>&m,int a,int z,int promo=0,bool ep=false,bool cs=false){m.push_back({a,z,promo,ep,cs});}
void pseudo(const Board&b,vector<Move>&m){m.clear();for(int a=0;a<128;a++){if(!ok(a)){a+=7;continue;}int p=b.s[a];if(!p||color(p)!=b.side)continue;int t=type(p),c=b.side;
 if(t==1){int step=16*c,z=a+step;if(ok(z)&&!b.s[z]){if((z>>4)==(c==1?7:0)){for(int q:{5,4,3,2})add(m,a,z,q);}else{add(m,a,z);int z2=z+step;if((a>>4)==(c==1?1:6)&&!b.s[z2])add(m,a,z2);}}for(int d:{15*c,17*c}){z=a+d;if(ok(z)){if(b.s[z]&&color(b.s[z])==-c){if((z>>4)==(c==1?7:0)){for(int q:{5,4,3,2})add(m,a,z,q);}else add(m,a,z);}else if(z==b.ep)add(m,a,z,0,true);}}}
 else {vector<int> dirs;if(t==2)dirs={-33,-31,-18,-14,14,18,31,33};if(t==3)dirs={-17,-15,15,17};if(t==4)dirs={-16,-1,1,16};if(t==5)dirs={-17,-16,-15,-1,1,15,16,17};if(t==6)dirs={-17,-16,-15,-1,1,15,16,17};for(int d:dirs){int z=a+d;while(ok(z)){if(!b.s[z])add(m,a,z);else{if(color(b.s[z])==-c)add(m,a,z);break;}if(t==2||t==6)break;z+=d;}}}
 }
 int c=b.side; int ks=c==1?4:116;if(b.s[ks]==c*6&&!attacked(b,ks,-c)){if((b.castle&(c==1?1:4))&&b.s[ks+1]==0&&b.s[ks+2]==0&&b.s[ks+3]==c*4&&!attacked(b,ks+1,-c)&&!attacked(b,ks+2,-c))add(m,ks,ks+2,0,false,true);if((b.castle&(c==1?2:8))&&b.s[ks-1]==0&&b.s[ks-2]==0&&b.s[ks-3]==0&&b.s[ks-4]==c*4&&!attacked(b,ks-1,-c)&&!attacked(b,ks-2,-c))add(m,ks,ks-2,0,false,true);}}
void make(Board&b,const Move&m,Undo&u){u={b.s[m.to],b.ep,b.castle,b.half,b.full};int p=b.s[m.from];b.s[m.from]=0;if(m.ep){b.s[m.to-16*b.side]=0;}b.s[m.to]=m.promo?b.side*m.promo:p;if(m.castle){if(m.to>m.from){b.s[m.from+1]=b.s[m.from+3];b.s[m.from+3]=0;}else{b.s[m.from-1]=b.s[m.from-4];b.s[m.from-4]=0;}}if(type(p)==6){if(b.side==1)b.castle&=~3;else b.castle&=~12;}if(m.from==0||m.to==0)b.castle&=~2;if(m.from==7||m.to==7)b.castle&=~1;if(m.from==112||m.to==112)b.castle&=~8;if(m.from==119||m.to==119)b.castle&=~4;b.ep=-1;if(type(p)==1&&abs(m.to-m.from)==32)b.ep=(m.from+m.to)/2;b.half=(type(p)==1||u.captured||m.ep)?0:b.half+1;if(b.side==-1)b.full++;b.side=-b.side;}
void unmake(Board&b,const Move&m,const Undo&u){b.side=-b.side;int p=b.s[m.to];if(m.promo)p=b.side*1;b.s[m.from]=p;b.s[m.to]=u.captured;if(m.ep)b.s[m.to-16*b.side]=-b.side*1;if(m.castle){if(m.to>m.from){b.s[m.from+3]=b.s[m.from+1];b.s[m.from+1]=0;}else{b.s[m.from-4]=b.s[m.from-1];b.s[m.from-1]=0;}}b.ep=u.ep;b.castle=u.castle;b.half=u.half;b.full=u.full;}
vector<Move> legal(Board&b){vector<Move>p,l;pseudo(b,p);int us=b.side;for(auto&m:p){Undo u;make(b,m,u);int k=kingSq(b,us);bool safe=k>=0&&!attacked(b,k,b.side);unmake(b,m,u);if(safe)l.push_back(m);}return l;}
int eval(const Board&b){int s=0;for(int x=0;x<128;x++){if(!ok(x))continue;int p=b.s[x];if(!p)continue;int t=type(p),c=color(p);int f=x&7,r=x>>4;int center=6-(abs(3-f)+abs(3-r));int bonus=(t==1?(c==1?r:7-r)*5:(t==2||t==3?center*4:0));s+=c*(val[t]+bonus);}return s*b.side;}
int nodes=0;int search(Board&b,int depth,int alpha,int beta){nodes++;if(depth<=0)return eval(b);auto ms=legal(b);if(ms.empty()){int k=kingSq(b,b.side);return (k>=0&&attacked(b,k,-b.side))?-30000+depth:0;}sort(ms.begin(),ms.end(),[&](const Move&a,const Move&z){return (b.s[a.to]?val[type(b.s[a.to])]*10:0)>(b.s[z.to]?val[type(b.s[z.to])]*10:0);});int best=-32000;for(auto&m:ms){Undo u;make(b,m,u);int score=-search(b,depth-1,-beta,-alpha);unmake(b,m,u);best=max(best,score);alpha=max(alpha,score);if(alpha>=beta)break;}return best;}
string uci(const Move&m){string s=nameSq(m.from)+nameSq(m.to);if(m.promo)s+=string(" pnbrqk")[m.promo];return s;}
Move parseMove(const string&s,const vector<Move>&ms){for(auto&m:ms)if(uci(m)==s)return m;return {};}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);Board b;setFen(b,START_FEN);string line;while(getline(cin,line)){istringstream in(line);string cmd;in>>cmd;if(cmd=="uci"){cout<<"id name Witty Alien 0.5\nid author OpenAI\nuciok\n"<<flush;}else if(cmd=="isready"){cout<<"readyok\n"<<flush;}else if(cmd=="ucinewgame"){setFen(b,START_FEN);}else if(cmd=="position"){string kind;in>>kind;if(kind=="startpos")setFen(b,START_FEN);else if(kind=="fen"){string fen,part;for(int i=0;i<6&&in>>part;i++){if(i)fen+=' ';fen+=part;}setFen(b,fen);}string tok;while(in>>tok){if(tok=="moves")continue;auto ms=legal(b);Move m=parseMove(tok,ms);if(m.from>=0){Undo u;make(b,m,u);}}}else if(cmd=="go"){int depth=3;string tok;while(in>>tok)if(tok=="depth")in>>depth;depth=max(1,min(depth,5));auto ms=legal(b);if(ms.empty()){cout<<"bestmove 0000\n"<<flush;continue;}Move best=ms[0];int bestScore=-32000;nodes=0;for(auto&m:ms){Undo u;make(b,m,u);int sc=-search(b,depth-1,-32000,32000);unmake(b,m,u);if(sc>bestScore){bestScore=sc;best=m;}}cout<<"info depth "<<depth<<" score cp "<<bestScore<<" nodes "<<nodes<<"\nbestmove "<<uci(best)<<"\n"<<flush;}else if(cmd=="stop"){ }else if(cmd=="quit")break;}}
