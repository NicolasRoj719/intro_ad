#include <string>
#include <iostream>
#include "funcs.h"
using namespace std;
// Finite difference implementation for f
double finite_diff(double x, double epsilon, string mode){
  if(!mode.compare("FORWARD")){
   return((f(x+epsilon) - f(x))/epsilon);
  }
  else if(!mode.compare("BACKWARD")){
   return((f(x) - f(x-epsilon))/epsilon);
  }
  else if(!mode.compare("CENTRAL")){
   return((f(x+epsilon) - f(x-epsilon))/(2 * epsilon));
  }
  else{
   cout<<"Choose one of the following methods: \n"<< 
    "FORWARD\n" << 
    "BACKWARD\n"<<
    "CENTRAL\n";
   return 0.;
  }
}

// Finite difference implementation for smooth f
double smoothed_function_finite_diff(double x, double w, double epsilon, string mode, double p= 0.){
  if(!mode.compare("FORWARD")){
   return((smooth_f(x+epsilon, p, w) - smooth_f(x, p, w))/epsilon);
  }
  else if(!mode.compare("BACKWARD")){
   return((smooth_f(x, p, w) - smooth_f(x-epsilon, p, w))/epsilon);
  }
  else if(!mode.compare("CENTRAL")){
   return((smooth_f(x+epsilon, p, w) - smooth_f(x-epsilon, p, w))/(2 * epsilon));
  }
  else{
   cout<<"Choose one of the following methods: \n"
   << "FORWARD\n" <<
   "BACKWARD\n"<<
   "CENTRAL\n";
   return 0.;
  }
}

// Analytical derivatives
double df1_dx(double x){
 return(2 * (x + 1.));
}

double df2_dx(double x){
 return(2 * (x - 1.));
}
// Piecewise derivative
double df_dx(double x, double p = 0.){
 if(x<p){return df1_dx(x);}
 else{return df2_dx(x);}
}

double dsigmoid_dx(double x, double p, double w){
  return((1./w) * pow(sigmoid(x,p,w),2) * exp(-(x-p)/w));
}
// Analytical derivative of smooth f.
double dsmooth_f_dx(double x, double p, double w){
  return((df2_dx(x) - df1_dx(x)) * sigmoid(x, p, w) + (f2(x) - f1(x)) * dsigmoid_dx(x,p,w) + df1_dx(x));
}
