#pragma once
#include<iostream>
#include<cstdio>
#include<numeric>
#include<stdexcept>
#include<cstdlib>
#include<cmath>

class FracNum{
    friend class IraSingleTerm;
    friend FracNum operator+(const FracNum &PlusA,const FracNum &PlusB);
    friend FracNum operator-(const FracNum &PlusA,const FracNum &PlusB);
    friend FracNum operator-(const FracNum &Obj);
    friend FracNum operator*(const FracNum &PlusA,const FracNum &PlusB);
    friend FracNum operator/(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator==(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator<(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator>(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator<=(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator>=(const FracNum &PlusA,const FracNum &PlusB);
    friend bool operator!=(const FracNum &PlusA,const FracNum &PlusB);
    friend std::ostream& operator<<(std::ostream& output,const FracNum &OutFrac);
    friend FracNum FracNumGcd(const FracNum& Obj1,const FracNum& Obj2);
    friend double getDoubleStyle(const FracNum &Obj);
    public:
    double DoubleStyle() const{
        return (double)above/(double)down *sign;
    }
    bool isZero()const{
        return !above;
    }
    bool isOne()const{
        return sign==1 && above==1 && down==1;
    }
    bool isInt()const{
        return (down==1);
    }
    FracNum (long long Above,long long Down){
        if(!Down)
            throw std::runtime_error("divide by zero");
        long long GCD=std::gcd(Above,Down);
        above=std::abs(Above/GCD);
        down=std::abs(Down/GCD);
        sign=((Above<0)^(Down<0)) ? -1:1;
        if(Above==0) sign=1;
    }
    FracNum (long long Above){
        above=std::abs(Above);
        down=1;
        sign=(Above>= 0)? 1:-1;
    }
    FracNum Inverse()const{
        return FracNum(down,above);
    }
    long long getDown()const{return down;}
    long long getAbove()const{return above;}
    long long getSignedAbove()const{return sign*above;}
    private:
    long long above,down;
    int sign;
};
inline FracNum operator+(const FracNum &PlusA,const FracNum &PlusB){
    long long AnsAbove,AnsDown;
    AnsDown=PlusA.down*PlusB.down;
    AnsAbove=PlusB.down*PlusA.above*PlusA.sign+PlusA.down*PlusB.above*PlusB.sign;
    FracNum Ans(AnsAbove,AnsDown);
    return Ans;
}
inline FracNum operator-(const FracNum &PlusA,const FracNum &PlusB){
    long long AnsAbove,AnsDown;
    AnsDown=PlusA.down*PlusB.down;
    AnsAbove=PlusB.down*PlusA.above*PlusA.sign-PlusA.down*PlusB.above*PlusB.sign;
    FracNum Ans(AnsAbove,AnsDown);
    return Ans;
}
inline FracNum operator*(const FracNum &PlusA,const FracNum &PlusB){
    long long AnsAbove,AnsDown;
    AnsDown=PlusA.down*PlusB.down;
    AnsAbove=PlusA.above*PlusB.above*PlusA.sign*PlusB.sign;
    FracNum Ans(AnsAbove,AnsDown);
    return Ans;
}
inline FracNum operator/(const FracNum &PlusA,const FracNum &PlusB){
    if(!PlusB.above)
        throw std::runtime_error("divide by zero");
    long long AnsAbove,AnsDown;
    AnsDown=PlusA.down*PlusB.above;
    AnsAbove=PlusA.above*PlusB.down*PlusA.sign*PlusB.sign;
    FracNum Ans(AnsAbove,AnsDown);
    return Ans;
}
inline bool operator==(const FracNum &PlusA,const FracNum &PlusB){
    return (PlusA.above==PlusB.above) && (PlusA.down==PlusB.down) && (PlusA.sign==PlusB.sign);
}
inline bool operator<(const FracNum &PlusA,const FracNum &PlusB){
    return (PlusA-PlusB).sign==-1;
}
inline bool operator>(const FracNum &PlusA,const FracNum &PlusB){
    return (PlusB-PlusA).sign==-1;
}
inline bool operator<=(const FracNum &PlusA,const FracNum &PlusB){
    return (PlusA<PlusB) || (PlusA==PlusB);
}
inline bool operator>=(const FracNum &PlusA,const FracNum &PlusB){
    return (PlusA>PlusB) || (PlusA==PlusB);
}
inline bool operator!=(const FracNum &PlusA,const FracNum &PlusB){
    return !(PlusA==PlusB);
}
inline std::ostream& operator<<(std::ostream& output,const FracNum &OutFrac){
    if(OutFrac.down==1)
        return output<<OutFrac.sign*OutFrac.above;
    if(!OutFrac.above)
        return output<<0;
    if(OutFrac.sign==-1)
        return output<<'-'<<"\\frac{"<<OutFrac.above<<"}{"<<OutFrac.down<<'}';
    return output<<"\\frac{"<<OutFrac.above<<"}{"<<OutFrac.down<<'}';
}
inline double getDoubleStyle(const FracNum &Obj){
    return (double)Obj.above/(double)Obj.down * Obj.sign;
}
inline FracNum operator-(const FracNum &Obj){
    return FracNum(-Obj.sign*Obj.above,Obj.down);
}
inline FracNum FracNumGcd(const FracNum& Obj1,const FracNum& Obj2){
    return FracNum(std::gcd(Obj1.above,Obj2.above),std::lcm(Obj1.down,Obj2.down));
}