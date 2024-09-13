#include "quadratic.hpp"
#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"
#include "src/linearAlgebra.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;
  assert(argc==2);
  int nx=std::stoi(argv[1]);

  la::vector_t<T> x(nx); 
  x(0)=7.0;
  int np=nx;
  la::vector_t<T> p(np);
  p(0)=1.0;

std::cout << "Nelder Mead" << std::endl;

  neldermead_minimizer_t<T> minimizer1(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer1.run(x,p);
  std::cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << std::endl;
  minimizer1.plot("steps_gd.plt",0);

  x(0)=7.0;

std::cout << "Gradient Descent" << std::endl;
  gradientdescent_minimizer_t<T> minimizer(1e-3, true, std::numeric_limits<double>::max());
  x=minimizer.run(x,p);
  minimizer.plot("steps_gd.plt",0);

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y << endl;

  x(0)=7.0;

std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer2(1e-3, true, 10.0);
  minimizer2.set_params(0.1, 0.9, 0.999, 1e-8);
  //minimizer.set_size(np);
  x=minimizer2.run(x,p);
  minimizer2.plot("steps_adam.plt",0);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, std::numeric_limits<double>::max());
  cout << "x=" << x.transpose() << "\nf(x)=" << y2 << endl;
  
  return 0;
}  