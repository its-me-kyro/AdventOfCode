// 2023 Day 24 Part 2: Never Tell Me The Odds
// Original story: https://adventofcode.com/2023/day/24
// Problem: Find rock trajectory intersecting all hailstones.
// Approach: Subtract cross-product equations for pairs to linearize six unknowns; solve exactly and verify all times.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Signed base-1e9 arithmetic. Fraction-free equations avoid generic rational division.
class Z {
    static constexpr std::uint64_t base=1000000000;
    std::vector<std::uint32_t> digits;
    bool negative=false;
    void normalize(){while(!digits.empty()&&digits.back()==0)digits.pop_back();if(digits.empty())negative=false;}
    static int mag(const Z& a,const Z& b){
        if(a.digits.size()!=b.digits.size())return a.digits.size()<b.digits.size()?-1:1;
        for(std::size_t i=a.digits.size();i-->0;)if(a.digits[i]!=b.digits[i])return a.digits[i]<b.digits[i]?-1:1;
        return 0;
    }
    static Z add_mag(const Z& a,const Z& b){
        Z z;std::uint64_t carry=0;
        const auto n=std::max(a.digits.size(),b.digits.size());
        for(std::size_t i=0;i<n||carry;++i){
            std::uint64_t x=carry+(i<a.digits.size()?a.digits[i]:0ULL)+(i<b.digits.size()?b.digits[i]:0ULL);
            z.digits.push_back(static_cast<std::uint32_t>(x%base)); carry=x/base;
        }
        return z;
    }
    static Z sub_mag(const Z& a,const Z& b){
        Z z;std::int64_t borrow=0;
        for(std::size_t i=0;i<a.digits.size();++i){
            std::int64_t x=std::int64_t(a.digits[i])-borrow-(i<b.digits.size()?b.digits[i]:0U);
            borrow=x<0;if(borrow)x+=static_cast<std::int64_t>(base);
            z.digits.push_back(static_cast<std::uint32_t>(x));
        }
        z.normalize();return z;
    }
    Z mul_digit(std::uint32_t n) const{
        if(!n||digits.empty())return {};
        Z z;std::uint64_t carry=0;
        for(auto d:digits){auto x=std::uint64_t(d)*n+carry;z.digits.push_back(static_cast<std::uint32_t>(x%base));carry=x/base;}
        if(carry)z.digits.push_back(static_cast<std::uint32_t>(carry));
        return z;
    }
public:
    Z()=default;
    explicit Z(const std::string& s){
        if(s.empty())throw std::runtime_error("empty integer");
        const std::size_t first=s[0]=='-'||s[0]=='+'?1:0;
        if(first==s.size()||s.find_first_not_of("0123456789",first)!=std::string::npos)throw std::runtime_error("invalid integer");
        negative=s[0]=='-';
        for(std::size_t end=s.size();end>first;){
            auto start=end-first>9?end-9:first;
            digits.push_back(static_cast<std::uint32_t>(std::stoul(s.substr(start,end-start))));end=start;
        }
        normalize();
    }
    bool zero()const{return digits.empty();}
    bool neg()const{return negative;}
    friend Z operator-(Z a){if(!a.zero())a.negative=!a.negative;return a;}
    friend bool operator==(const Z& a,const Z& b){return a.negative==b.negative&&a.digits==b.digits;}
    friend bool operator!=(const Z& a,const Z& b){return !(a==b);}
    friend bool operator<(const Z& a,const Z& b){return a.negative!=b.negative?a.negative:a.negative?mag(a,b)>0:mag(a,b)<0;}
    friend Z operator+(const Z& a,const Z& b){
        if(a.negative==b.negative){Z z=add_mag(a,b);z.negative=a.negative;return z;}
        int cmp=mag(a,b);
        if(!cmp)return {};
        Z z=cmp>0?sub_mag(a,b):sub_mag(b,a);z.negative=cmp>0?a.negative:b.negative;return z;
    }
    friend Z operator-(const Z& a,const Z& b){return a+(-b);}
    friend Z operator*(const Z& a,const Z& b){
        if(a.zero()||b.zero())return {};
        Z z;z.digits.resize(a.digits.size()+b.digits.size());
        for(std::size_t i=0;i<a.digits.size();++i){
            std::uint64_t carry=0;
            for(std::size_t j=0;j<b.digits.size()||carry;++j){
                const auto k=i+j;
                const auto x=std::uint64_t(z.digits[k])+carry+
                    (j<b.digits.size()?std::uint64_t(a.digits[i])*b.digits[j]:0ULL);
                z.digits[k]=static_cast<std::uint32_t>(x%base);carry=x/base;
            }
        }
        z.negative=a.negative!=b.negative;z.normalize();return z;
    }
    friend Z exact_divide(const Z& a,const Z& b){
        if(b.zero())throw std::runtime_error("division by zero");
        Z q,rem; q.digits.resize(a.digits.size());
        for(std::size_t i=a.digits.size();i-->0;){
            rem.digits.insert(rem.digits.begin(),a.digits[i]);rem.normalize();
            std::uint32_t low=0,high=static_cast<std::uint32_t>(base-1);
            while(low<high){
                const auto mid=low+(high-low+1)/2;
                if(mag(b.mul_digit(mid),rem)<=0)low=mid;
                else high=mid-1;
            }
            q.digits[i]=low;rem=sub_mag(rem,b.mul_digit(low));
        }
        if(!rem.zero())throw std::runtime_error("non-integer rock position sum");
        q.negative=a.negative!=b.negative;q.normalize();return q;
    }
    friend std::ostream& operator<<(std::ostream& out,const Z& a){
        if(a.zero())return out<<0;
        if(a.negative)out<<'-';
        out<<a.digits.back(); const auto fill=out.fill('0');
        for(std::size_t i=a.digits.size()-1;i-->0;)out<<std::setw(9)<<a.digits[i];
        out.fill(fill);return out;
    }
};

using V=std::array<Z,3>;
struct Stone {V p,v;};
V cross(const V& a,const V& b){
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
std::uint64_t count(const std::vector<Stone>& hail,const Z& lo,const Z& hi){
    std::uint64_t answer=0;
    for(std::size_t i=0;i<hail.size();++i)for(std::size_t j=0;j<i;++j){
        const auto& p=hail[i].p;const auto& u=hail[i].v;const auto& q=hail[j].p;const auto& v=hail[j].v;
        Z den=u[0]*v[1]-u[1]*v[0];if(den.zero())continue;
        const Z dx=q[0]-p[0], dy=q[1]-p[1];
        Z a=dx*v[1]-dy*v[0],b=dx*u[1]-dy*u[0];
        if(den.neg()){den=-den;a=-a;b=-b;}
        if(a.neg()||b.neg())continue;
        const Z x=p[0]*den+u[0]*a,y=p[1]*den+u[1]*a, min=lo*den,max=hi*den;
        if(!(x<min||max<x||y<min||max<y))++answer;
    }
    return answer;
}
Z solve(const std::vector<Stone>& hail){
    if(hail.size()<3)throw std::runtime_error("not enough hailstones");
    using Row=std::array<Z,7>;
    const auto& p=hail.front().p;const auto& u=hail.front().v;const auto init=cross(p,u);
    std::array<Row,6> basis;std::array<bool,6> found{};int rank=0;
    for(std::size_t k=1;k<hail.size()&&rank<6;++k){
        const auto& q=hail[k].p;const auto& v=hail[k].v;const V rhs=cross(q,v);
        const Z dx=q[0]-p[0],dy=q[1]-p[1],dz=q[2]-p[2],a=v[0]-u[0],b=v[1]-u[1],c=v[2]-u[2];
        const Z zero;
        for(Row row:std::array<Row,3>{{Row{zero,c,-b,zero,-dz,dy,rhs[0]-init[0]},
                Row{-c,zero,a,dz,zero,-dx,rhs[1]-init[1]},Row{b,-a,zero,-dy,dx,zero,rhs[2]-init[2]}}}){
            bool inserted=false;
            for(int i=0;i<6;++i){
                if(row[i].zero())continue;
                if(!found[i]){basis[i]=row;found[i]=true;++rank;inserted=true;break;}
                const Z x=row[i],y=basis[i][i];row[i]=zero;
                for(int j=i+1;j<7;++j)row[j]=row[j]*y-basis[i][j]*x;
            }
            if(!inserted&&!row[6].zero())throw std::runtime_error("inconsistent hailstones");
        }
    }
    if(rank!=6)throw std::runtime_error("hailstones do not determine a unique rock");
    Z den("1");std::array<Z,6> num;
    for(int i=5;i>=0;--i){
        const auto& row=basis[i];Z rhs=row[6]*den;
        for(int j=i+1;j<6;++j)rhs=rhs-row[j]*num[j];
        for(int j=i+1;j<6;++j)num[j]=num[j]*row[i];
        num[i]=rhs;den=den*row[i];
    }
    for(const auto& stone:hail){
        V dp,dv;int ref=-1;
        for(int i=0;i<3;++i){
            dp[i]=stone.p[i]*den-num[i];dv[i]=num[i+3]-stone.v[i]*den;
            if(ref==-1&&!dv[i].zero())ref=i;
        }
        bool ok;
        if(ref<0)ok=dp[0].zero()&&dp[1].zero()&&dp[2].zero();
        else{
            ok=!(dp[ref]*dv[ref]).neg();
            for(int i=0;i<3;++i)if(dp[i]*dv[ref]!=dp[ref]*dv[i])ok=false;
        }
        if(!ok)throw std::runtime_error("rock does not collide with every hailstone in the future");
    }
    return exact_divide(num[0]+num[1]+num[2],den);
}
int main(int argc,char** argv){
    constexpr int part=2;
    Z lo("200000000000000"),hi("400000000000000");
    for(int i=1;i<argc;){
        if(i+1==argc)throw std::runtime_error("expected a bound");
        std::string option=argv[i++];Z v(argv[i++]);
        if(option=="--min")lo=v;
        else if(option=="--max")hi=v;
        else throw std::runtime_error("unexpected option");
    }
    if(hi<lo)throw std::runtime_error("test bounds are reversed");
    std::ifstream in("input.txt");if(!in)throw std::runtime_error("cannot read input.txt");
    std::regex number("[+-]?[0-9]+");std::vector<Stone> hail;std::string line;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
        std::vector<Z> values;
        for(std::sregex_iterator it(line.begin(),line.end(),number),end;it!=end;++it)values.emplace_back(it->str());
        if(values.size()!=6)throw std::runtime_error("expected a position and velocity");
        hail.push_back({{values[0],values[1],values[2]},{values[3],values[4],values[5]}});
    }
    if(part==1)std::cout<<count(hail,lo,hi)<<'\n';
    else std::cout<<solve(hail)<<'\n';
}
