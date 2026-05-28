#pragma once
#include "TermsList.h"

class FracTermsList{
    public:
    FracTermsList(const Termlist& above,const Termlist& down){
        if(down.isZero())
            throw std::runtime_error("divided by zero");
        AboveTerms=above;
        DownTerms=down;
    }
    double DoubleStyle()const{
        return AboveTerms.DoubleStyle()/DownTerms.DoubleStyle();
    }
    private:
    Termlist AboveTerms,DownTerms;
};

inline FracTermsList operator/(const Termlist& timesA,const Termlist& timesB){
    return FracTermsList(timesA,timesB);
}