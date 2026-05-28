#pragma once
#include "IrrationalTerm.h"
#include<sstream>
#include<string>
#include<algorithm>

class Termlist;
class FracTermsList;

class TermNode{
    friend class Termlist;
    friend Termlist operator+(const Termlist& plusA,const Termlist& plusB);
    friend Termlist operator-(const Termlist& plusA,const Termlist& plusB);
    friend Termlist operator*(const Termlist& timesA,const Termlist& timesB);
    friend std::ostream& operator<<(std::ostream& output,const Termlist& Obj);
    public:
    TermNode(const IraSingleTerm& Obj):Term(Obj){
        Next=nullptr;
    }
    private:
    TermNode *Next;
    IraSingleTerm Term;
};

class Termlist{
    friend Termlist operator+(const Termlist& plusA,const Termlist& plusB);
    friend Termlist operator-(const Termlist& plusA,const Termlist& plusB);
    friend Termlist operator*(const Termlist& timesA,const Termlist& timesB);
    friend FracTermsList operator/(const Termlist& timesA,const Termlist& timesB);
    friend std::ostream& operator<<(std::ostream& output,const Termlist& Obj);
    public:
    void SortIraPArt(){
        for(TermNode* i=startPtr;i!=nullptr;i=i->Next){
            for(TermNode* j=i->Next;j!=nullptr;j=j->Next){
                if(IraPartCmp(j->Term,i->Term))
                    std::swap(i->Term,j->Term);
            }
        }
    }
    bool isZero()const{
        return termNum==1 && (startPtr->Term.isZero());
    }
    Termlist(){
        startPtr=new TermNode((IraSingleTerm)0);
        termNum=1;
    }
    Termlist(const Termlist& Copy){
        termNum=Copy.termNum;
        if (Copy.startPtr==nullptr){
            startPtr=nullptr;
            return;
        }
        startPtr=new TermNode(Copy.startPtr->Term);
        TermNode* tempPtr=startPtr;
        TermNode* CopyPtr=Copy.startPtr->Next;
        while (CopyPtr!=nullptr){
            tempPtr->Next=new TermNode(CopyPtr->Term);
            tempPtr=tempPtr->Next;
            CopyPtr=CopyPtr->Next;
        }
        tempPtr->Next =nullptr;
        SortIraPArt();
    }
    Termlist(const IraSingleTerm& SingleTerm){
        startPtr=new TermNode(SingleTerm);
        termNum=1;
    }
    TermNode& operator[](long long index){
        if(index>=termNum || index<0)
            throw std::runtime_error("index overflow");
        TermNode *TempPtr=startPtr;
        for(long long i=0;i<index;i++){
            TempPtr=TempPtr->Next;
        }
        return *TempPtr;
    }
    void deleteIndex(long long index){
        if(index>=termNum || index<0)
            throw std::runtime_error("index overflow");
        TermNode *TempPtr=&(*this)[index];
        if(termNum==1 && (*this)[index].Term.isZero()) return;
        if(index==0)
            startPtr=TempPtr->Next;
        else
            (*this)[index-1].Next=TempPtr->Next;
        termNum--;
        delete TempPtr;
    }
    void plusTerm(const IraSingleTerm& plus){
        for(long long i=0;i<termNum;i++){
            if((*this)[i].Term|plus){
                (*this)[i].Term.Coef=(*this)[i].Term.Coef+plus.Coef;
                if((*this)[i].Term.isZero()){
                    (*this)[i].Term.setZero();
                    deleteIndex(i);
                }
                return;
            }else if((*this)[i].Term.isZero()){
                (*this)[i].Term=plus;
                if((*this)[i].Term.isZero()){
                    (*this)[i].Term.setZero();
                    deleteIndex(i);
                }
                return;
            }
        }
        (*this)[termNum-1].Next=new TermNode(plus);
        termNum++;
        SortIraPArt();
    }
    void minusTerm(const IraSingleTerm& minus){
        for(long long i=0;i<termNum;i++){
            if((*this)[i].Term|minus){
                (*this)[i].Term.Coef=(*this)[i].Term.Coef-minus.Coef;
                if((*this)[i].Term.isZero()){
                    (*this)[i].Term.setZero();
                    deleteIndex(i);
                }
                return;
            }else if((*this)[i].Term.isZero()){
                (*this)[i].Term=minus.Opposite();
                if((*this)[i].Term.isZero()){
                    (*this)[i].Term.setZero();
                    deleteIndex(i);
                }
                return;
            }
        }
        (*this)[termNum-1].Next=new TermNode(minus.Opposite());
        termNum++;
        SortIraPArt();
    }
    void timesTerm(const IraSingleTerm& times){
        if(times.isZero()){
            (*this)=Termlist((IraSingleTerm)0);
            return;
        }
        for(long long i=0;i<termNum;i++)
            (*this)[i].Term=(*this)[i].Term*times;
        SortIraPArt();
    }
    void clear(){
        termNum=0;
        TermNode* Temp=startPtr;
        TermNode* delTemp=Temp;
        while(Temp!=nullptr){
            Temp=Temp->Next;
            delete delTemp;
            delTemp=Temp;
        }
        startPtr=nullptr;
    }
    ~Termlist() {clear();}
    Termlist& operator=(const Termlist& other){
        if (this==&other)
            return *this;
        clear();
        termNum=other.termNum;
        if (other.startPtr==nullptr){
            startPtr=nullptr;
            return *this;
        }
        startPtr=new TermNode(other.startPtr->Term);
        TermNode* cur=startPtr;
        TermNode* src=other.startPtr->Next;
        while (src!=nullptr) {
            cur->Next=new TermNode(src->Term);
            cur=cur->Next;
            src=src->Next;
        }
        cur->Next=nullptr;
        return *this;
    }
    double DoubleStyle()const{
        double ans=0;
        Termlist tempList=(*this);
        for(long long i=0;i<termNum;i++)
            ans+=tempList[i].Term.DoubleStyle();
        return ans;
    }
    private:
    TermNode* startPtr;
    long long termNum;
};
inline Termlist operator+(const Termlist& plusA,const Termlist& plusB){
    Termlist Ans=plusA;
    Termlist PlusB_Copy=plusB;
    for(long long i=0;i<plusB.termNum;i++){
        Ans.plusTerm(PlusB_Copy[i].Term);
    }
    return Ans;
}
inline Termlist operator-(const Termlist& minusA,const Termlist& minusB){
    Termlist Ans=minusA;
    Termlist MinusB_Copy=minusB;
    for(long long i=0;i<minusB.termNum;i++){
        Ans.minusTerm(MinusB_Copy[i].Term);
    }
    return Ans;
}
inline Termlist operator*(const Termlist& timesA,const Termlist& timesB){
    Termlist Ans=Termlist((IraSingleTerm)0);
    Termlist TimesB_Copy=timesB;
    for(long long i=0;i<timesB.termNum;i++){
        Termlist TimesA_Copy=timesA;
        TimesA_Copy.timesTerm(TimesB_Copy[i].Term);
        Ans=Ans+TimesA_Copy;
    }
    return Ans;
}
inline std::ostream& operator<<(std::ostream& output,const Termlist& Obj){
    std::ostringstream oss;
    Termlist outputCopy=Obj;
    for(long long i=0;i<Obj.termNum;i++){
        if(i>0 && outputCopy[i].Term.isPositive())
            oss<<'+';
        oss<< outputCopy[i].Term;
    }
    std::string outFinal=oss.str();
    return output<<outFinal;
}
