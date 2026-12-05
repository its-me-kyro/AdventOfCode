// 2022 Day 21 Part 2: Monkey Math
// Original story: https://adventofcode.com/2022/day/21
// Problem: Solve humn so root children are equal.
// Approach: Use symbolic linear/rational equations or invert operations along unique unknown path, verify equality.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=2;
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
using I=long long;
constexpr I MIN=std::numeric_limits<I>::min(),MAX=std::numeric_limits<I>::max();
I add(I a,I b){if((b>0&&a>MAX-b)||(b<0&&a<MIN-b))throw std::overflow_error("sum out of range");return a+b;}
I sub(I a,I b){if((b>0&&a<MIN+b)||(b<0&&a>MAX+b))throw std::overflow_error("difference out of range");return a-b;}
I mul(I a,I b){
 if(a&&b&&((a>0&&b>0&&a>MAX/b)||(a>0&&b<0&&b<MIN/a)||(a<0&&b>0&&a<MIN/b)||(a<0&&b<0&&a<MAX/b)))throw std::overflow_error("product out of range");
 return a*b;
}
I divide(I a,I b){if(!b||(a==MIN&&b==-1)||a%b)throw std::runtime_error("division is not exact or out of range");return a/b;}
struct Node{I v=0;char o=0;std::string a,b;};
std::map<std::string,Node> n;std::map<std::string,I> memo;std::map<std::string,bool> deps;std::optional<I> human;
I val(const std::string& k){
 if(k=="humn"&&human)return *human;
 if(auto i=memo.find(k);i!=memo.end())return i->second;
 const auto& x=n.at(k);I v=x.v;
 if(x.o){
  const I a=val(x.a),b=val(x.b);
  switch(x.o){case '+':v=add(a,b);break;case '-':v=sub(a,b);break;case '*':v=mul(a,b);break;case '/':v=divide(a,b);break;default:throw std::runtime_error("unknown operator");}
 }
 return memo[k]=v;
}
bool dep(const std::string& k){if(k=="humn")return true;if(auto i=deps.find(k);i!=deps.end())return i->second;const auto& x=n.at(k);return deps[k]=(x.o&&(dep(x.a)||dep(x.b)));}
I isolate(std::string k,I t){
 while(k!="humn"){
  const auto& x=n.at(k);bool left=dep(x.a);
  if(!x.o||left==dep(x.b))throw std::runtime_error("expected exactly one dependent operand");
  I c=val(left?x.b:x.a);
  switch(x.o){case '+':t=sub(t,c);break;case '-':t=left?add(t,c):sub(c,t);break;case '*':t=divide(t,c);break;
  case '/':if(left&&!c)throw std::runtime_error("zero divisor");t=left?mul(t,c):divide(c,t);break;default:throw std::runtime_error("unknown operator");}
  k=left?x.a:x.b;
 }
 return t;
}
int main(){
 std::ifstream f("input.txt");std::string line;
 while(std::getline(f,line)){
  auto p=line.find(':');std::istringstream is(line.substr(p+1));Node x;std::string first;is>>first;
  if(is>>x.o>>x.b)x.a=first;else{x.o=0;x.v=std::stoll(first);}
  n.emplace(line.substr(0,p),x);
 }
 if(PART==1)std::cout<<val("root")<<'\n';
 else {
  const auto& x=n.at("root");if(!x.o||dep(x.a)==dep(x.b))throw std::runtime_error("expected exactly one dependent root operand");
  human=dep(x.a)?isolate(x.a,val(x.b)):isolate(x.b,val(x.a));memo.clear();
  if(val(x.a)!=val(x.b))throw std::runtime_error("candidate does not satisfy root equality");
  std::cout<<*human<<'\n';
 }
}
