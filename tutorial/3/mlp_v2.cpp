// ************************************************************************** //
//       Introduction to Algorithmic Differentiation - Tutorial 3             //
//                                                                            //
//                        First-Order Derivative Models                       //
//                                                                            //
// Copyright (C) 2025 Software and Tools for Computational Engineering (STCE) //
//               RWTH Aachen University - www.stce.rwth-aachen.de             //
// ************************************************************************** //

#include "mlp.h"
/* #include "mlp_tan_adj_im.h" */
#include <eigen3/Eigen/Dense>
#include <ad/ad.h>
/* #include <cassert> */
#include <iostream>
#include <limits>

/******************************************************************************
 * @brief Validate the differential invariant.
 *
 * @param[in] x_t Directional derivative x^(1) (seed).
 * @param[in] x_a Directional derivative x_(1) (harvested).
 * @param[in] y_t Directional derivative y^(1) (harvested).
 * @param[in] y_a Directional derivative y_(1) (seed).
 * @returns true if the invariant holds, false otherwise.
 ******************************************************************************/
template<typename T>
bool differential_invariant(Eigen::VectorX<T> x_t, Eigen::VectorX<T> x_a,
  Eigen::VectorX<T> y_t, Eigen::VectorX<T> y_a, int num_operations) {
  // TODO: Exercise 3
  T dot_x = x_t.dot(x_a);
  T dot_y = y_t.dot(y_a);
  T error_bound = num_operations*std::numeric_limits<float>::epsilon();
  if(abs((dot_x - dot_y) < error_bound)){
    return true;
  }
  else{return false;}
}

// mlp function augmentation tangent mode.
// Inputs: width, depth, x_v (input point), x_t(input vector element of the tangent space to x_v),
// p_v (coefficientes of the matrices and bias vectors see mlp.h), y_v (image point of mlp),
// y_t (output vector element of the tangent space to y_v. dFdx(x_v) x_t = y_t)
template<typename T>
void mlp_t_x(int width, int depth, const Eigen::VectorX<T> &x_v, Eigen::VectorX<T> &x_t,
  const Eigen::VectorX<T> &p_v, Eigen::VectorX<T> &y_v, Eigen::VectorX<T> &y_t){
  assert(x_v.size()==x_t.size());
  assert(y_v.size()==y_t.size());
  int n = x_v.size(), n_p = p_v.size(), m = y_v.size();
  Eigen::VectorX<ad::tangent_t<float>> x_type_t(n), p_type_t(n_p), y_type_t(m);
  // Initailizing x value and x tangent
  int counter = 0;
  while(counter<n){
    x_type_t(counter).value() = x_v(counter);
    x_type_t(counter).tangent() = x_t(counter);
    counter++;
  }
  counter = 0;
  // Initializing p value
  while(counter<n_p){
    p_type_t(counter).value() = p_v(counter);
    counter++;
  }
  counter = 0;
  // Function call x, p, and y tangent type.
  mlp(width, depth, x_type_t, p_type_t, y_type_t);
  //Obtain y values and y tangent
  while(counter<m){
    y_v(counter) = y_type_t(counter).value();
    y_t(counter) = y_type_t(counter).tangent();
    counter++;
  }
  counter = 0;
}

// mlp function augmentation adjoint mode.
// Inputs: width, depth, x_v (input point), x_a (output vector element of tangent space to x_v 
// x_a = y_a dFdx(x_v)), p_v (coefficients of matrices and biases), y_v (image point of mlp),
// y_a (input tangent vector element of tangent space to y_v)
template<typename T>
void mlp_a_x(int width, int depth, const Eigen::VectorX<T> &x_v, 
  Eigen::VectorX<T> &x_a, const Eigen::VectorX<T> &p_v,
  Eigen::VectorX<T> &y_v, Eigen::VectorX<T> &y_a){
  assert(x_v.size()==x_a.size());
  assert(y_v.size()==y_a.size());
  int n = x_v.size(), n_p = p_v.size(), m = y_v.size();
  // Initialize adjoint data type varaibles
  Eigen::VectorX<ad::adjoint_t<float>> x_type_a(n), p_type_a(n_p), y_type_a(m);
  int counter = 0;
  //Initialize x_type_a value and register input
  while(counter<n){
    x_type_a(counter).value() = x_v(counter);
    x_type_a(counter).register_input();
    counter++;
  }
  counter = 0;
  //Initialize p_type_a value
  while(counter<n_p){
    p_type_a(counter).value() = p_v(counter);
    counter++;
  }
  counter = 0;
  // Recordig the tape. Running the primal function with adjoint data types
  mlp(width, depth, x_type_a, p_type_a, y_type_a);
  // Harvest the image
  while(counter<m){
    y_v(counter) = y_type_a(counter).value();
    counter++;
  }
  counter = 0;
  // Allocate mem for the adjoint
  ad::adjoint_t<float>::tape::init_adjoints();
  while(counter<m){
    y_type_a(counter).adjoint() = y_a(counter);
    counter++;
  }
  counter = 0;
  // Reverse or backward pass.
  ad::adjoint_t<float>::tape::interpret();
  // Harvest x adjoint values
  while(counter<n){
    x_a(counter) = x_type_a(counter).adjoint();
    counter ++;
  }
  counter = 0;
  // Cleaning up the tape for subsequent function calls
  ad::adjoint_t<T>::tape::reset();
}

int main() {
  int n, m, width, depth;
  std::cout << "n=";
  std::cin >> n;
  assert(n > 0);
  std::cout << "m=";
  std::cin >> m;
  assert(m > 0);
  std::cout << "width=";
  std::cin >> width;
  assert(width > 0);
  std::cout << "depth=";
  std::cin >> depth;
  assert(depth > 0);
  int n_p = width * (n + 1 + (width + 1) * (depth - 1) + m) + m;
  int num_operations = (2*n + 1) + (2*width + 1) * (width*(depth-1) + m);

  // dummy input data
  const Eigen::VectorX<float> x_v = Eigen::VectorX<float>::Random(n);
  // Initialize x adjoint
  Eigen::VectorX<float> x_a(n);
  // dummy parameters (i.e. weights)
  const Eigen::VectorX<float> p_v = Eigen::VectorX<float>::Random(n_p);
  // Allocate p tangent
  Eigen::VectorX<float> p_t(n_p);
  // Allocate p adjoint
  Eigen::VectorX<float> p_a = Eigen::VectorX<float>::Zero(n_p);
  // Allocate y
  Eigen::VectorX<float> y_v(m);
  // Initialize y Adjoint
  /* Eigen::VectorX<float> y_a = Eigen::VectorX<float>::Zero(m); */ 
  // Allocate y tangent
  Eigen::VectorX<float> y_t(m);
  // Allocate dFdx
  /* Eigen::MatrixX<float> dFdx_t(m,n); */
  Eigen::MatrixX<float> dFdx_a(m,n);
  // Allocate dFdp
  Eigen::MatrixX<float> dFdp_t(m, n_p);
  Eigen::MatrixX<float> dFdp_a(m,n_p);
  
  // Tangent
  // Accumulate jacobian
  // Initialize x tangent to zero.
  Eigen::VectorX<float> x_t = Eigen::VectorX<float>::Zero(n);
  // Allocate dFdx
  Eigen::MatrixX<float> dFdx_t(m,n);
  int counter = 0;
  while(counter<n){
    x_t(counter) = 1.;
    mlp_t_x(width, depth, x_v, x_t, p_v, y_v, y_t);
    x_t(counter) = 0.;
    dFdx_t.col(counter) = y_t;
    counter++;
  }
  counter = 0;

  /* mlp_t_x(width, depth, x_v, x_t, p_v, y_v, y_t); */
 
  // Adjoint 
  // Accumulate the jacobian dFdx using adjoint mode.
  // Initialize y Adjoint
  Eigen::VectorX<float> y_a = Eigen::VectorX<float>::Zero(m);
  /* int counter = 0; */
  while(counter<m){
    y_a(counter) = 1.;
    mlp_a_x(width, depth, x_v, x_a, p_v, y_v, y_a);
    y_a(counter) = 0;
    dFdx_a.row(counter) = x_a;
    counter++;
  }
  counter = 0;

  // Differential invariant function call
  // Initialize random x_t and y_a
  x_t = Eigen::VectorX<float>::Random(n);
  y_a = Eigen::VectorX<float>::Random(m);
  // Run mlp_t_x and mlp_a_x to obtain y_t and x_a respectively.
  mlp_t_x(width,depth,x_v,x_t,p_v,y_v,y_t);
  mlp_a_x(width,depth,x_v,x_a,p_v,y_v,y_a);
  // Differential invariance
  bool is_differential_invariant = differential_invariant(x_t,x_a,y_t,y_a, num_operations);

  //printing calculated values
  std::cout<< "Input point: \n"<< x_v << std::endl;
  std::cout<< "Output point: \n"<< y_v<< std::endl;
  std::cout<< "x tangent: \n"<< x_t << std::endl;
  std::cout<< "y tangent: \n"<< y_t << std::endl;
  std::cout<< "Jacobian matrix with respect to x at input point in tangent mode: \n"<<dFdx_t<<std::endl;
  std::cout<<"Adjoint vector y_a: \n"<<y_a<<std::endl;
  std::cout<<"Jacobian matrix with respect to x at input point in adjoint mode: \n"<<dFdx_a<<std::endl;
  std::cout<<"Adjoint vector x_a: \n"<<x_a<<std::endl;
  // print true as true and false as false instead of 1 and 0.
  std::cout<< std::boolalpha;
  std::cout<< "Is differential invariant? \n";
  std::cout<<is_differential_invariant<<std::endl;

  return 0;
}
