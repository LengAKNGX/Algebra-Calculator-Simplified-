#pragma once
#include "TermsList.h"

class FracTermsList{
    friend FracTermsList operator/(const FracTermsList& timesA,const FracTermsList &timesB);
    friend FracTermsList operator*(const FracTermsList& timesA,const FracTermsList &timesB);
    friend FracTermsList operator+(const FracTermsList& plusA,const FracTermsList& plusB);
    friend FracTermsList operator-(const FracTermsList& minusA,const FracTermsList& minusB);
    friend FracTermsList operator-(const FracTermsList& Obj);
    friend bool operator==(const FracTermsList& Obj1,const FracTermsList& Obj2);
    friend bool operator!=(const FracTermsList& Obj1,const FracTermsList& Obj2);
    friend std::ostream& operator<<(std::ostream& output,const FracTermsList& Obj);
    public:
    FracTermsList(const Termlist& above,const Termlist& down){
        AboveTerms=above;
        DownTerms=down;
        Normalize();
    }
    FracTermsList(const Termlist& Obj):AboveTerms(Obj),DownTerms(1){}
    bool isTermsList()const{
        return DownTerms.isOne();
    }
    bool isZero()const{
        return AboveTerms.isZero();
    }
    bool isOne()const{
        return AboveTerms.isOne() && DownTerms.isOne();
    }
    bool SameStructure(const FracTermsList& Obj)const{
        return AboveTerms==Obj.AboveTerms && DownTerms==Obj.DownTerms;
    }
    double DoubleStyle()const{
        return AboveTerms.DoubleStyle()/DownTerms.DoubleStyle();
    }
    private:
    FracNum CommonRationalFactor(const FracNum& A,const FracNum& B){
        long long commonDown=std::lcm(A.getDown(),B.getDown());
        long long aboveA=A.getAbove()*(commonDown/A.getDown());
        long long aboveB=B.getAbove()*(commonDown/B.getDown());
        return FracNum(std::gcd(aboveA,aboveB),commonDown);
    }
    void ReduceSingleTermDown(){
        if(DownTerms.termNum!=1)
            return;
        if(DownTerms[0].Term.isZero())
            throw std::runtime_error("divided by zero");
        AboveTerms=AboveTerms/DownTerms[0].Term;
        DownTerms=1;
    }
    void ReduceCommonRationalCoef(){
        FracNum aboveCoef=AboveTerms.CommonRationalCoef();
        FracNum downCoef=DownTerms.CommonRationalCoef();
        if(aboveCoef.isZero() || downCoef.isZero())
            return;
        FracNum commonCoef=CommonRationalFactor(aboveCoef,downCoef);
        if(commonCoef.isOne())
            return;
        AboveTerms.DivideCoef(commonCoef);
        DownTerms.DivideCoef(commonCoef);
    }
    void Normalize(){
        if(DownTerms.isZero())
            throw std::runtime_error("divided by zero");
        if(AboveTerms.isZero()){
            DownTerms=1;
            return;
        }
        ReduceSingleTermDown();
        if(AboveTerms.isZero()){
            DownTerms=1;
            return;
        }
        if(DownTerms.is_Ration_Sqrt()){
            Termlist tmpDown=DownTerms;
            AboveTerms=AboveTerms*tmpDown.Ration_Sqrt_Above_Coef();
            DownTerms=tmpDown.Ration_Sqrt_Down();
            ReduceSingleTermDown();
        }
        if(AboveTerms.isZero()){
            DownTerms=1;
            return;
        }
        ReduceCommonRationalCoef();
        ReduceSingleTermDown();
    }
    Termlist AboveTerms,DownTerms;
};

inline FracTermsList operator/(const FracTermsList& timesA,const FracTermsList &timesB){
    return FracTermsList(timesA.AboveTerms*timesB.DownTerms,timesA.DownTerms*timesB.AboveTerms);
}
inline FracTermsList operator/(const Termlist& timesA,const Termlist& timesB){
    return FracTermsList(timesA,timesB);
}
inline FracTermsList operator*(const FracTermsList& timesA,const FracTermsList &timesB){
    return FracTermsList(timesA.AboveTerms*timesB.AboveTerms,timesA.DownTerms*timesB.DownTerms);
}
inline FracTermsList operator+(const FracTermsList& plusA,const FracTermsList& plusB){
    return FracTermsList(plusA.AboveTerms*plusB.DownTerms+plusA.DownTerms*plusB.AboveTerms,plusA.DownTerms*plusB.DownTerms);
}
inline FracTermsList operator-(const FracTermsList& minusA,const FracTermsList& minusB){
    return FracTermsList(minusA.AboveTerms*minusB.DownTerms-minusA.DownTerms*minusB.AboveTerms,minusA.DownTerms*minusB.DownTerms);
}
inline FracTermsList operator-(const FracTermsList& Obj){
    return FracTermsList(-Obj.AboveTerms,Obj.DownTerms);
}
inline bool operator==(const FracTermsList& Obj1,const FracTermsList& Obj2){
    return Obj1.AboveTerms*Obj2.DownTerms==Obj2.AboveTerms*Obj1.DownTerms;
}
inline bool operator!=(const FracTermsList& Obj1,const FracTermsList& Obj2){
    return !(Obj1==Obj2);
}
inline std::ostream& operator<<(std::ostream& output,const FracTermsList& Obj){
    if(Obj.isTermsList()) return output<<Obj.AboveTerms;
    else return output<<"\\frac{"<<Obj.AboveTerms<<"}{"<<Obj.DownTerms<<'}';
}
