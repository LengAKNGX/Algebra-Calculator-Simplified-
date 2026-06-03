#pragma once
#include"RationalTerm.h"
#include<cmath>

inline long long QuickPow(long long base,long long power){
    long long ans=1;
    while(power>0){
        if(power&1)
            ans*=base;
        base*=base;
        power>>=1;
    }
    return ans;
}

class IraSingleTerm{
    friend class Termlist;
    friend std::ostream& operator<<(std::ostream& output,const IraSingleTerm& IST);
    friend bool operator==(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2);
    friend bool operator!=(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2);
    friend IraSingleTerm operator-(const IraSingleTerm& Obj);
    friend IraSingleTerm operator*(const IraSingleTerm& timesA,const IraSingleTerm& timesB);
    friend IraSingleTerm operator/(const IraSingleTerm& timesA,const IraSingleTerm& timesB);
    friend bool operator|(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2);
    friend bool IraPartCmp(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2);
    public:
    IraSingleTerm(const FracNum& COE,const FracNum& BASE,const FracNum& POW)
    :Coef(COE),Base(BASE),Power(POW){
        if(COE==0){
            Base=Power=1;
            return;
        }
        if(Base==0){
            if(Power<=0)
                throw std::runtime_error("illegal base & power");
            Coef=0;
            Base=Power=1;
            return;
        }
        if(Power==0){
            if(Base==0)
                throw std::runtime_error("illegal base & power");
            Base=Power=1;
            return;
        }
        if(Power<0){
            Base=1/Base;
            Power=0-Power;
        }
        if(Base<0){
            if(Power.down%2==0)
                throw std::runtime_error("illegal base & power");
            else if(Power.above%2){
                Base=0-Base;
                Coef=0-Coef;
            }else Base=0-Base;
        }
        if(Base==1){
            Power=1;
            return;
        }
        long long tempPower=Power.above/Power.down;
        Power=Power-tempPower;
        Coef=Coef*FracNum(QuickPow(Base.above,tempPower),QuickPow(Base.down,tempPower));
        Base=FracNum(QuickPow(Base.above,Power.above),QuickPow(Base.down,Power.above));
        Power.above=1;
        Coef=Coef/Base.down;
        Base=Base.above*QuickPow(Base.down,Power.down-1);
        long long ModNum;
        for(long long i=2;(ModNum=QuickPow(i,Power.down))<=Base.above;){
            if(Base.above % ModNum==0){
                Coef=Coef*i;
                Base=Base/ModNum;
            }else if(i==2) i++;
            else i+=2;
        }
        if(Power==1){
            Coef=Coef*Base;
            Base=Power=1;
        }
        if(Base==1) Power=1;
    }
    IraSingleTerm(const FracNum& Obj)
        :Coef(Obj),Base(1),Power(1){}
    IraSingleTerm(const long long& Obj)
        :Coef(Obj),Base(1),Power(1){}
    bool hasIraPart()const{
        return !(Base==1 && Power==1);
    }
    bool isZero()const{
        return Coef==0;
    }
    bool isOne()const{
        return Coef.isOne() && !hasIraPart();
    }
    bool isNegative()const{
        return Coef<0;
    }
    bool isPositive()const{
        return Coef>0;
    }
    bool isSqrt()const{
        return (Power==FracNum(1,2));
    }
    void setZero(){
        Coef=0;
        Base=Power=1;
    }
    IraSingleTerm Opposite()const{
        IraSingleTerm Ans(*this);
        Ans.Coef=0-Ans.Coef;
        return Ans;
    }
    double DoubleStyle() const{
        return Coef.DoubleStyle() * std::pow(Base.DoubleStyle(), Power.DoubleStyle());
    }
    private:
    FracNum Coef,Base,Power;
};
inline bool IraPartCmp(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2){
    if(Obj1.Base!=Obj2.Base)
        return Obj1.Base<Obj2.Base;
    return Obj1.Power<Obj2.Power;
}
inline bool operator==(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2){
    return Obj1.Coef==Obj2.Coef && Obj1.Base==Obj2.Base && Obj1.Power==Obj2.Power;
}
inline bool operator!=(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2){
    return !(Obj1==Obj2);
}
inline IraSingleTerm operator-(const IraSingleTerm& Obj){
    return Obj.Opposite();
}
inline std::ostream& operator<<(std::ostream& output,const IraSingleTerm& IST){
    if(!IST.hasIraPart()) return output<<IST.Coef;
    if(IST.Coef==1){
        if(IST.Power==FracNum(1,2)) return output<<"\\sqrt{"<<IST.Base<<'}';
        return output<<"\\sqrt["<<1/IST.Power<<"]{"<<IST.Base<<'}';
    }
    if(IST.Coef==-1){
        if(IST.Power==FracNum(1,2)) return output<<"-\\sqrt{"<<IST.Base<<'}';
        return output<<"-\\sqrt["<<1/IST.Power<<"]{"<<IST.Base<<'}';
    } 
    if(IST.Power==FracNum(1,2)) return output<<IST.Coef<<"\\sqrt{"<<IST.Base<<'}';
    return output<<IST.Coef<<"\\sqrt["<<1/IST.Power<<"]{"<<IST.Base<<'}';
}
inline bool operator|(const IraSingleTerm& Obj1,const IraSingleTerm& Obj2){
    return (Obj1.Base==Obj2.Base)&&(Obj1.Power==Obj2.Power)&&(Obj1.Coef!=0)&&(Obj2.Coef!=0);
}
inline IraSingleTerm operator*(const IraSingleTerm& timesA,const IraSingleTerm& timesB){
    FracNum newCoef(timesA.Coef*timesB.Coef);
    long long tempLCM=std::lcm(timesA.Power.getDown(),timesB.Power.getDown());
    auto fracPow=[](FracNum base,long long power){
        FracNum ans(1);
        while(power>0){
            if(power&1)
                ans=ans*base;
            base=base*base;
            power>>=1;
        }
        return ans;
    };
    FracNum newBase=fracPow(timesA.Base,timesA.Power.getAbove()*(tempLCM/timesA.Power.getDown()))
                   *fracPow(timesB.Base,timesB.Power.getAbove()*(tempLCM/timesB.Power.getDown()));
    return IraSingleTerm(newCoef,newBase,FracNum(1,tempLCM));
}
inline IraSingleTerm operator/(const IraSingleTerm& timesA,const IraSingleTerm& timesB){
    if(timesB.isZero())
        throw std::runtime_error("divided by zero");
    IraSingleTerm newTimes(FracNum(1)/timesB.Coef,timesB.Base,FracNum(0)-timesB.Power);
    return timesA*newTimes;
}
