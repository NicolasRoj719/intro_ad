/* #include <iostream>  included in finite_diff file*/
#include <random>
#include <cmath>
#include "finite_diff.h"

using namespace std;

int main(int argc, char* argv[]){
  if(argc<5){
    cout<<"When executing test_finite_diff file the following argumnents " << 
     "are expected: \n" << 
     "method: {FORWARD, BACKWARD, CENTRAL}\n"<<
     "number of tests: any positive integer (e.g 35)\n"<<
     "epsilon: pertubation used in the finite difference implementation (e.g 0.01) \n"<<
     "a: lower bound used as a parameter to initialize the uniform probability density function. \n"<<
     "b: upper bound used as a parameter to initialize the uniform probabillity density function. \n";
  }
  else{
    string mode = argv[1];
    const int num_tests = *argv[2] - '0';
    const double epsilon = stod(argv[3]);
    const double a = stod(argv[4]);
    const double b = stod(argv[5]);

    default_random_engine generator;
    uniform_real_distribution<double> distribution(a,b);
    
    double x;

    // smooth function necessary parameters
    double p=0., w= 0.1;

    // max error obtained in all tests and current error variable.
    double max_error = -1., error= -1.;
    //counter for the while loop
    int counter = 0;
    while(counter<num_tests){
      x = distribution(generator);
      cout<<"value of x= " << x << endl;
      // function finite difference error calculation.
      /* error = abs(df_dx(x)-finite_diff(x,epsilon,mode)); */
      // smoothed function finite difference error calculation.
      error = abs(dsmooth_f_dx(x,p,w) - smoothed_function_finite_diff(x,w,epsilon,mode,p));
      if(error>max_error){max_error = error;}
      counter++;
    }
    cout<<"Maximum error obtained for finite difference implementation: \n"<<
     "mode: " << mode <<endl<<
     "epsilon: " << epsilon<<endl<<
     "number of tests: " << num_tests << endl <<
     "maximum error: " << max_error << endl;
  }
}
