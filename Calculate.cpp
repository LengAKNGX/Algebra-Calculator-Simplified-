#include<iostream>
#include<cstdio>
#include"TermsList.h"
//FracNum (long long Above,long long Down);
//FracNum (long long Above);
//IraSingleTerm(const FracNum& COE,const FracNum& BASE,const FracNum& POW);
//IraSingleTerm(const FracNum& Obj);
//TermNode(const IraSingleTerm& Obj);
//Termlist();
//Termlist(const Termlist& Copy);
//Termlist(const IraSingleTerm& SingleTerm);
int main(){
    IraSingleTerm A(FracNum(1,2),FracNum(-3),FracNum(5,3));
    IraSingleTerm B(FracNum(-2,-23),FracNum(6,11),FracNum(2,5));
    IraSingleTerm C(FracNum(-2,-23),FracNum(6,11),FracNum(3,5));
    Termlist a(A);
    Termlist b(B);
    Termlist c(C);

    Termlist d=a+a;
    d=d-a;
    d=d-a;
    d=d-a;
    d=d+c-b+a+b-c;
    std::cout<<d;
    return 0;
}