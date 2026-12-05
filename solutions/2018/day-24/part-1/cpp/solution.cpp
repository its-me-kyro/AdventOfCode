// 2018 Day 24 Part 1: Immune System Simulator 20XX
// Original story: https://adventofcode.com/2018/day/24
// Problem: Find winning army's remaining units.
// Approach: Simulate target selection by effective power and initiative; attack in initiative order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
using N=long long;
struct G{int side;N units,hp,attack;string type;int i;map<string,int> fx;};
int main(){
 ifstream in("input.txt");string line;vector<G> gs;int side=-1;
 const regex rule(R"(^(\d+) units each with (\d+) hit points(?: \(([^)]*)\))? with an attack that does (\d+) (\w+) damage at initiative (\d+)$)");
 const regex effect(R"((immune|weak) to ([^;]+))");const regex word("[a-z]+");
 while(getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty())continue;if(line.back()==':'){++side;continue;}
  smatch m;if(!regex_match(line,m,rule))throw runtime_error("bad group");
  G g{side,stoll(m[1]),stoll(m[2]),stoll(m[4]),m[5],stoi(m[6]),{}};const string effects=m[3];
  for(sregex_iterator i(effects.begin(),effects.end(),effect),e;i!=e;++i){const string names=(*i)[2];int f=(*i)[1]=="immune"?0:2;
   for(sregex_iterator j(names.begin(),names.end(),word);j!=e;++j)g.fx[j->str()]=f;
  }
  gs.push_back(std::move(g));
 }
 auto fight=[&](N boost)->pair<int,N>{
  vector<N> u,a;for(const auto&g:gs){u.push_back(g.units);a.push_back(g.attack+(g.side==0?boost:0));}
  const int n=gs.size();auto power=[&](int i){return u[i]*a[i];};
  auto damage=[&](int i,int j){const auto it=gs[j].fx.find(gs[i].type);return power(i)*(it==gs[j].fx.end()?1:it->second);};
  vector<int> order(n);iota(order.begin(),order.end(),0);
  while(true){
   array<N,2> left{};for(int i=0;i<n;i++)left.at(gs[i].side)+=u[i];
   if(!left[0]||!left[1])return left[0]?make_pair(0,left[0]):make_pair(1,left[1]);
   sort(order.begin(),order.end(),[&](int i,int j){return make_pair(power(i),gs[i].i)>make_pair(power(j),gs[j].i);});
   vector<int> target(n,-1);vector<bool> taken(n);
   for(int i:order)if(u[i]){tuple<N,N,int> best{0,0,0};for(int j=0;j<n;j++)if(u[j]&&gs[i].side!=gs[j].side&&!taken[j]){
    const N d=damage(i,j);const auto k=make_tuple(d,power(j),gs[j].i);
    if(d&&k>best){best=k;target[i]=j;}
   }if(target[i]>=0)taken[target[i]]=true;}
   sort(order.begin(),order.end(),[&](int i,int j){return gs[i].i>gs[j].i;});
   N kills=0;
   for(int i:order)if(target[i]>=0){int j=target[i];N k=min(u[j],damage(i,j)/gs[j].hp);u[j]-=k;kills+=k;}
   if(!kills)return {-1,-1};
  }
 };
 if(PART==1)cout<<fight(0).second<<'\n';
 else for(N boost=0;;boost++){auto [winner,n]=fight(boost);if(winner==0){cout<<n<<'\n';break;}}
}
