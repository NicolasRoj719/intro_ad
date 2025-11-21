#include <iostream>
#include <fstream>
#include <string>
//#include <cmath> included un funcs.h
/* #include "funcs.h" */
#include "finite_diff.h"
using namespace std;

//input:
//      Number of samples 
//      x value of the first and last sample, x_ini and x_last respectively.
//      arg_value_main contains the value of w which is a parameter of smooth_f (check funcs.h)
//      funct_or_deriv string to indicate if function or deravative values are to be plotted.

void plot(int const samples, double x_ini, double x_last, double w, string funct_or_deriv){
 //file name plot$FUNC or DERIV$$value of w$.dat
 string file_name("plot");
 file_name.append(funct_or_deriv).append(to_string(w)).append(".dat");
 //initialization of stream object.
 ofstream FunctionFile(file_name);
 //fixed step between x-values samples
 double step = (x_last - x_ini)/(samples - 1);
 // p is the value on the domain on which the discontinuity is located.
 double p = 0.;
 // initialize a counter for the while loop
 int counter = 0;
 double x;
 if(!funct_or_deriv.compare("FUNC")){
  while(counter < samples){
   x = x_ini + step*counter;
   // FunctionFile will have three columns x f(x) f_smooth(x)
   FunctionFile << x << ' '<< f(x) << ' ' << smooth_f(x,p,w) <<endl;
   counter++;
  }
 }
 else if(!funct_or_deriv.compare("DERIV")){
  while(counter < samples){
   x = x_ini + step*counter;
   // FunctionFile will have three columns x df_dx(x) df_smooth_dx(x)
   FunctionFile << x << ' '<< df_dx(x) << ' ' << dsmooth_f_dx(x,p,w) <<endl;
   counter++;
  }
 }
 FunctionFile.close();
}

double newton_rhapson(double x_0, double epsilon, double delta, int max_iter, string method){
 double x = x_0;
 double derivative_at_x;
 int counter = 0;
 double error= 10e10;
 double w = 0.1, p = 0.;
 /* double image_x = f(x); */
 double image_x = smooth_f(x,p,w);
 if(!method.compare("ANALYTICAL")){
  /* derivative_at_x = df_dx(x); */
  derivative_at_x = dsmooth_f_dx(x,p,w);
 }
 else{
  /* derivative_at_x= finite_diff(x,epsilon,method); */
  derivative_at_x= smoothed_function_finite_diff(x,w,epsilon,method,p);
 }
 while((counter<max_iter) && (delta<error)){
  x= x - image_x/derivative_at_x;
  /* image_x = f(x); */
  image_x = smooth_f(x,p,w);
  error = abs(image_x);
  counter++;
 }
 cout << "Newton Rhapson: \n" << "Number of iterations: " << counter << endl;
 cout << "Error: " << error << endl;
 cout << "Approximation to the root: " << x << endl;
 return(x);
}

int main(int argc, char* argv[]){
 //Function call plot
 /* plot(100,-3., 3., 1.,"FUNC"); */
 //Newton Rhapson 
 double root = newton_rhapson(0., 0.001, 1e-3, 500,"FORWARD");
 return 0;
}

