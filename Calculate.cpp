#include<iostream>
#include<cstdio>
#include<iomanip>
#include<sstream>
#include<cmath>
#include"Constant/FracTermsList.h"

int FailedTests=0;

template<class T>
std::string ToString(const T& value){
    std::ostringstream oss;
    oss<<value;
    return oss.str();
}

void PrintCase(const char* name,const Termlist& value){
    Termlist copy=value;
    std::cout<<std::left<<std::setw(28)<<name<<" = "<<copy
             <<" ~= "<<copy.DoubleStyle()<<'\n';
}

void PrintFracCase(const char* name,const FracTermsList& value){
    std::cout<<std::left<<std::setw(28)<<name
             <<" = "<<value<<" ~= "<<value.DoubleStyle()<<'\n';
}

void ExpectText(const char* name,const std::string& got,const std::string& expected){
    if(got!=expected){
        FailedTests++;
        std::cout<<"[FAIL] "<<name<<": got "<<got<<", expected "<<expected<<'\n';
    }else{
        std::cout<<"[PASS] "<<name<<'\n';
    }
}

void ExpectNear(const char* name,double got,double expected){
    if(std::fabs(got-expected)>1e-8){
        FailedTests++;
        std::cout<<"[FAIL] "<<name<<": got "<<got<<", expected "<<expected<<'\n';
    }else{
        std::cout<<"[PASS] "<<name<<'\n';
    }
}

void ExpectTrue(const char* name,bool value){
    if(!value){
        FailedTests++;
        std::cout<<"[FAIL] "<<name<<'\n';
    }else{
        std::cout<<"[PASS] "<<name<<'\n';
    }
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

    Termlist one(1);
    Termlist two(2);
    Termlist three(3);
    Termlist onePlusSqrt2=one+a;
    Termlist oneMinusSqrt2=one-a;
    Termlist threePlusSqrt2=three+a;
    Termlist twoMinusSqrt3=two-c;

    PrintCase("1 + sqrt2",onePlusSqrt2);
    PrintCase("1 - sqrt2",oneMinusSqrt2);
    PrintCase("3 + sqrt2",threePlusSqrt2);
    PrintCase("2 - sqrt3",twoMinusSqrt3);

    PrintFracCase("sqrt2 / sqrt3",a/c);
    PrintFracCase("(1 + sqrt2)/(1 - sqrt2)",onePlusSqrt2/oneMinusSqrt2);
    PrintFracCase("1/(3 + sqrt2)",one/threePlusSqrt2);
    PrintFracCase("(2 - sqrt3)/(1 + sqrt2)",twoMinusSqrt3/onePlusSqrt2);

    FracTermsList fracA=onePlusSqrt2/oneMinusSqrt2;
    FracTermsList fracB=one/threePlusSqrt2;
    PrintFracCase("fracA * fracB",fracA*fracB);
    PrintFracCase("fracA / fracB",fracA/fracB);
    PrintFracCase("fracA + fracB",fracA+fracB);
    PrintFracCase("fracA - fracB",fracA-fracB);

    std::cout<<"\nChecks\n";
    ExpectText("unary minus Termlist",ToString(-onePlusSqrt2),"-1-\\sqrt{2}");
    ExpectText("zero FracTermsList",ToString(FracTermsList(Termlist(0),onePlusSqrt2)),"0");
    ExpectText("rational coef reduction",ToString(FracTermsList(Termlist(2)+Termlist(IraSingleTerm(FracNum(2),FracNum(2),FracNum(1,2))),Termlist(4))),"\\frac{1}{2}+\\frac{1}{2}\\sqrt{2}");
    ExpectText("FracNumGcd integer",ToString(FracNumGcd(FracNum(6),FracNum(9))),"3");
    ExpectText("FracNumGcd fraction",ToString(FracNumGcd(FracNum(1,2),FracNum(1,3))),"\\frac{1}{6}");
    ExpectText("FracNumGcd mixed fraction",ToString(FracNumGcd(FracNum(3,4),FracNum(5,6))),"\\frac{1}{12}");
    ExpectText("FracNumGcd negative",ToString(FracNumGcd(FracNum(-6,5),FracNum(9,10))),"\\frac{3}{10}");
    ExpectText("rational coef reduction 2",ToString(FracTermsList(Termlist(IraSingleTerm(FracNum(3,4)))+Termlist(IraSingleTerm(FracNum(9,4),FracNum(2),FracNum(1,2))),Termlist(FracNum(3,2)))),"\\frac{1}{2}+\\frac{3}{2}\\sqrt{2}");
    ExpectTrue("FracTermsList equality",(onePlusSqrt2/oneMinusSqrt2)==FracTermsList(Termlist(-3)-b));
    ExpectTrue("FracTermsList cross equality",FracTermsList(Termlist(1),Termlist(2))==FracTermsList(Termlist(2),Termlist(4)));
    ExpectTrue("FracTermsList isOne",FracTermsList(onePlusSqrt2,onePlusSqrt2).isOne());
    ExpectNear("FracTermsList unary minus",(-fracB).DoubleStyle(),-fracB.DoubleStyle());

    if(FailedTests){
        std::cout<<FailedTests<<" checks failed\n";
        return 1;
    }
    std::cout<<"All checks passed\n";
    return 0;
}
