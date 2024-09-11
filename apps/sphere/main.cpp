/*
#include "sphere.hpp"
#include "cppNum/convexObjective/gradientDescent.hpp"
#include "cppNum/convexObjective/adam.hpp"
#include "cppNum/linearAlgebra.hpp"
#include "cppNum/derivative.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;
  assert(argc==2);
  int np=std::stoi(argv[1]), nx=np;
  la::vector_t<T> p=la::vector_t<T>::Random(np); 
  la::vector_t<T> x=la::vector_t<T>::Random(nx); 
  char method;
  cout << "choose method: y for grandientDescent, n for Adam" << endl;
  cin >> method;
  if(method=='y') {
    co::gradientdescent_minimizer_t<T> minimizer(1e-7);
    x=minimizer.run(x,p);
    }
  else if(method=='n') {
    co::adam_minimizer_t<T> minimizer(1e-7); //converges slowly with 1e-7
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
    //minimizer.set_size(np);
    x=minimizer.run(x,p);
    }
  else{return 0;}
  
  //x=minimizer.run(x,p);
  cout << "x=" << x.transpose() << "\nf(x)=" << co::objective_t::f(x,p) << endl
    << "||dfdx||=" << derivative_t::dfdx<co::objective_t>(x,p).norm() << endl
    << "spd(ddfdxx)=" << !(derivative_t::ddfdxx<co::objective_t>(x,p).llt().info()) << endl;
  return 0;
}  
 */

#include <iostream>
int main() {
  std::cout << "Hello, World!" << std::endl;
  return 0;
}