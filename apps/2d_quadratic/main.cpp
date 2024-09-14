#include "quadratic.hpp"
#include "src/gradientDescent.hpp"
#include "src/gradientSampling.hpp"
#include "src/nelderMead.hpp"
#include "src/adam.hpp"
#include "src/linearAlgebra.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;

  la::vector_t<T> x(2); 
  x(0)=2.0;
  x(1)=3.0;
  la::vector_t<T> p(6);
  p(0)=2.0;
  p(1)=1.0;
  p(2)=3.0;
  p(3)=1.0;
  p(4)=0.0;
  p(5)=0.0;

/* std::cout << "Nelder Mead" << std::endl;
  neldermead_minimizer_t<T> minimizer1(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer1.run(x,p);
  std::cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << std::endl;
  minimizer1.plot("steps_nm.plt",0);

  x(0)=2.0;
  x(1)=3.0; */

std::cout << "Gradient Descent" << std::endl;
  gradientdescent_minimizer_t<T> minimizer(1e-3, true, std::numeric_limits<double>::max());
  x=minimizer.run(x,p);
  minimizer.plot("steps_gd.plt",0);

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y << endl;

  x(0)=2.0;
  x(1)=3.0;

/* std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer2(1e-3, true, 10.0);
  minimizer2.set_params(0.1, 0.9, 0.999, 1e-8);
  x=minimizer2.run(x,p);
  minimizer2.plot("steps_adam.plt",0);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y2 << endl;

//GS
  cout << "Gradient Sampling" << endl;
  gradientsampling_minimizer_t<T> minimizer3(1e-5, false, std::numeric_limits<double>::max());
  minimizer3.set_params(0.9, 0.99, 2.5, 0.6, 0.7);
  x = minimizer3.run(x,p); */

  return 0;
}  