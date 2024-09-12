#include "sphere.hpp"
#include "src/neldermead.hpp"
#include "src/linearAlgebra.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  std::cout << "Hello, World!" << std::endl;
  using T=double;
  using namespace std;
  assert(argc==2);
  int np=std::stoi(argv[1]), nx=np;

  la::vector_t<T> p(np);
  p(0)=1.0; p(1)=2.0;

  la::vector_t<T> x(nx); 
  x(0)=5.0; x(1)=-9.0;

  /* char method;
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
  else{return 0;} */

//Nelder Mead
  neldermead_minimizer_t<T> minimizer(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer.run(x,p);
  
  //x=minimizer.run(x,p);
  cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << endl;

  cout << "Right answer was: " << -sin(p(0)) << " " << -sin(p(1)) << endl;

  minimizer.plot("steps.plt",0,1);
  return 0;
}  