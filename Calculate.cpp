#include<iostream>
#include<cstdio>
#include<iomanip>
#include"TermsList.h"

void PrintCase(const char* name,const Termlist& value){
    Termlist copy=value;
    std::cout<<std::left<<std::setw(28)<<name<<" = "<<copy
             <<" ~= "<<copy.DoubleStyle()<<'\n';
}

int main(){
    std::cout<<std::fixed<<std::setprecision(8);

    IraSingleTerm sqrt2(FracNum(1),FracNum(2),FracNum(1,2));
    IraSingleTerm twoSqrt2(FracNum(2),FracNum(2),FracNum(1,2));
    IraSingleTerm sqrt3(FracNum(1),FracNum(3),FracNum(1,2));
    IraSingleTerm cbrt2(FracNum(1),FracNum(2),FracNum(1,3));
    IraSingleTerm rationalFive(FracNum(5));
    IraSingleTerm negativeRoot(FracNum(1),FracNum(-8),FracNum(1,3));

    Termlist a(sqrt2);
    Termlist b(twoSqrt2);
    Termlist c(sqrt3);
    Termlist d(cbrt2);
    Termlist e(rationalFive);
    Termlist f(negativeRoot);

    PrintCase("sqrt2",a);
    PrintCase("2sqrt2",b);
    PrintCase("sqrt3",c);
    PrintCase("cbrt2",d);
    PrintCase("5",e);
    PrintCase("cbrt(-8)",f);

    PrintCase("sqrt2 + 2sqrt2",a+b);
    PrintCase("sqrt2 + sqrt3 + cbrt2",a+c+d);
    PrintCase("sqrt2 - 2sqrt2",a-b);
    PrintCase("(sqrt2 + sqrt3)^2",(a+c)*(a+c));
    PrintCase("5 * (sqrt2 + cbrt2)",e*(a+d));
    PrintCase("(sqrt2 + 2sqrt2) - 3sqrt2",(a+b)-Termlist(IraSingleTerm(FracNum(3),FracNum(2),FracNum(1,2))));
    system("pause");
    return 0;
}
