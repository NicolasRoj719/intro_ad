#include <cmath>

double f1(double x){
 return((pow(x+1.0,2)) + 1.);
}

double f2(double x){
 return((pow(x-1.0,2)) - 1.);
}

double f(double x, double p = 0){
 if(x<p){return f1(x);}
 else{return f2(x);}
}

double sigmoid(double x, double p, double w){
 return(1.0 / (1. + exp(-(x-p)/w)));
}

double smooth_f(double x, double p, double w){
return(f2(x) * sigmoid(x, p, w) + f1(x) * (1. - sigmoid(x, p, w)));
}
