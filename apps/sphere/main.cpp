#include "sphere.hpp"
#include "src/neldermead.hpp"
#include "src/linearAlgebra.hpp"
#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/gradientSampling.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;

  la::vector_t<T> p(2);
  p(0)=1.0; p(1)=2.0;

  la::vector_t<T> x(2); 
  x(0)=5.0; x(1)=-9.0;

 //Nelder Mead
  cout << "Nelder Mead" << endl;
  neldermead_minimizer_t<T> minimizer(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer.run(x,p);
  
  //x=minimizer.run(x,p);
  cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << endl;

  cout << "Right answer was: " << -sin(p(0)) << " " << -sin(p(1)) << endl;

  minimizer.plot("steps_nm.plt",0,1); 

 
  x(0)=5.0; x(1)=-9.0;

//Gradient Descent
  cout << "Gradient Descent" << endl;
  gradientdescent_minimizer_t<T> minimizer1(1e-7, true, std::numeric_limits<double>::max());
  x=minimizer1.run(x,p);

  auto [y_disc1, y1, dydx1] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y1 << endl;
  cout << "Right answer was: " << -sin(p(0)) << " " << -sin(p(1)) << endl;

  minimizer1.plot("steps_gd.plt",0,1);



   x(0)=5.0; x(1)=-9.0;



//Adam
  cout << "Adam" << endl;
  adam_minimizer_t<T> minimizer2(1e-7, true, std::numeric_limits<double>::max());
  minimizer2.set_params(0.001, 0.9, 0.999, 1e-8);
  x=minimizer2.run(x,p);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y2 << endl;
  cout << "Right answer was: " << -sin(p(0)) << " " << -sin(p(1)) << endl;
  
  minimizer2.plot("steps_adam.plt",0,1);

/* //GS
  cout << "Gradient Sampling" << endl;
  gradientsampling_minimizer_t<T> minimizer3(1e-5, false, std::numeric_limits<double>::max());
  minimizer3.set_params(0.9, 0.99, 2.5, 0.6, 0.7);
  x = minimizer3.run(x,p);
  auto [y_disc3, y3, dydx3] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y3 << endl;
  cout << "Right answer was: " << -sin(p(0)) << " " << -sin(p(1)) << endl; */

  return 0;
}  