// 2019 Day 23 Part 2: Category Six
// Original story: https://adventofcode.com/2019/day/23
// Problem: Find repeated NAT y value.
// Approach: Track true network idleness, inject last NAT packet into node zero, compare consecutive injected y values.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using I=std::int64_t;
constexpr I low=std::numeric_limits<I>::min(),high=std::numeric_limits<I>::max();
I add(I a,I b){
 if((b>0&&a>high-b)||(b<0&&a<low-b))throw std::overflow_error("Intcode addition");
 return a+b;
}
I mul(I a,I b){
 bool bad=a>0?(b>0?a>high/b:b<low/a):a<0?(b>0?a<low/b:b<0&&a<high/b):false;
 if(bad)throw std::overflow_error("Intcode multiplication");
 return a*b;
}
struct Packet{I addr,x,y;};
struct Turn{std::optional<Packet> packet;bool activity,waiting;};
class NIC{
 std::unordered_map<I,I> mem;
 I pc=0,base=0;
 I get(I a)const{
  if(a<0)throw std::invalid_argument("negative address");
  const auto f=mem.find(a);return f==mem.end()?0:f->second;
 }
 public:
 std::deque<I> queue;
 std::vector<I> partial;
 bool halted=false;
 NIC(const std::vector<I>& program,I address):queue{address}{
  for(std::size_t i=0;i<program.size();++i)if(program[i])mem[static_cast<I>(i)]=program[i];
 }
 Turn run(){
  bool activity=false,gave_idle=false;
  while(!halted){
   const I op=get(pc),opcode=op%100;if(op<0)throw std::invalid_argument("negative instruction");
   auto ref=[&](I i,bool write=false){
    const I factor=i==1?100:i==2?1000:10000,mode=op/factor%10;
    I v=get(add(pc,i));
    if(mode==2)v=add(v,base);
    else if(mode==1&&!write)v=add(pc,i);
    else if(mode!=0)throw std::invalid_argument("invalid parameter mode");
    if(v<0)throw std::invalid_argument("negative address");
    return v;
   };
   const auto load=[&](I i){return get(ref(i));};
   switch(opcode){
   case 1:case 2:case 7:case 8:{
    const I a=load(1),b=load(2);
    mem[ref(3,true)]=opcode==1?add(a,b):opcode==2?mul(a,b):opcode==7?a<b:a==b;
    pc=add(pc,4);break;
   }
   case 3:{
    I v=-1;
    if(!queue.empty()){v=queue.front();queue.pop_front();activity=true;}
    else if(gave_idle)return {std::nullopt,activity,true};
    else gave_idle=true;
    mem[ref(1,true)]=v;pc=add(pc,2);break;
   }
   case 4:{
    partial.push_back(load(1));activity=true;pc=add(pc,2);
    if(partial.size()==3){const Packet p{partial[0],partial[1],partial[2]};partial.clear();return {p,activity,false};}
    break;
   }
   case 5:case 6:pc=((load(1)!=0)==(opcode==5))?load(2):add(pc,3);break;
   case 9:base=add(base,load(1));pc=add(pc,2);break;
   case 99:halted=true;break;
   default:throw std::invalid_argument("unknown opcode");
   }
  }
  return {std::nullopt,activity,partial.empty()};
 }
};
int main(int argc,char** argv){
 int count=50;
 if(argc!=1){
  if(argc!=3||std::string(argv[1])!="--nodes")throw std::invalid_argument("expected --nodes N");
  std::size_t used=0;count=std::stoi(argv[2],&used);
  if(used!=std::string(argv[2]).size()||count<1||count>254)throw std::invalid_argument("expected 1–254 nodes");
 }
 std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input.txt");
 std::vector<I> program;std::string word;
 while(std::getline(in,word,','))program.push_back(std::stoll(word));
 std::vector<NIC> nodes;for(int i=0;i<count;++i)nodes.emplace_back(program,i);
 std::optional<Packet> latest;std::optional<I> last_y;
 for(;;){
  bool activity=false,all_waiting=true;
  for(auto& vm:nodes){
   const Turn t=vm.run();activity=activity||t.activity;all_waiting=all_waiting&&t.waiting;
   if(!t.packet)continue;
   const Packet p=*t.packet;
   if(p.addr==255){
    if(PART==1){std::cout<<p.y<<'\n';return 0;}
    latest=p;
   }else if(p.addr>=0&&p.addr<count&&!nodes[static_cast<std::size_t>(p.addr)].halted){
    auto& queue=nodes[static_cast<std::size_t>(p.addr)].queue;queue.push_back(p.x);queue.push_back(p.y);
   }else throw std::invalid_argument("invalid destination");
  }
  bool all_halted=true,empty=true;
  for(auto& vm:nodes){all_halted=all_halted&&vm.halted;empty=empty&&vm.queue.empty()&&vm.partial.empty();}
  if(all_halted)throw std::runtime_error("all nodes halted without answer");
  if(PART==2&&latest&&all_waiting&&!activity&&empty){
   if(last_y&&latest->y==*last_y){std::cout<<*last_y<<'\n';return 0;}
   if(nodes[0].halted)throw std::runtime_error("NAT cannot deliver to halted node");
   nodes[0].queue.push_back(latest->x);nodes[0].queue.push_back(latest->y);last_y=latest->y;
  }
 }
}
