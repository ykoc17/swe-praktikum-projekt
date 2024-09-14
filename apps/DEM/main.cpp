#include "dem.hpp"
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
  x(0)=1.0;
  x(1)=1.0;

  la::vector_t<T> p(0);

std::cout << "Nelder Mead" << std::endl;
  neldermead_minimizer_t<T> minimizer1(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer1.run(x,p);
  std::cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << std::endl;
  minimizer1.plot("steps_nm.plt",0);
  la::vector_t<T> x_nm = x;

  x(0)=1.0;
  x(1)=1.0;

std::cout << "\nGradient Descent" << std::endl;
  gradientdescent_minimizer_t<T> minimizer(1e-2, true, 0.5);
  x=minimizer.run(x,p);
  minimizer.plot("steps_gd.plt",0);

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y << endl;
  la::vector_t<T> x_gd = x;

  x(0)=1.0;
  x(1)=1.0;

std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer2(1e-2, true, 0.5);
  minimizer2.set_params(0.1, 0.9, 0.999, 1e-8);
  //minimizer.set_size(np);
  x=minimizer2.run(x,p);
  minimizer2.plot("steps_adam.plt",0);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y2 << endl;
  la::vector_t<T> x_adam = x;

  std::cout << "\nResults:" << std::endl;
  std::cout << "Nelder Mead" << std::endl;
  std::cout << "x=" << x_nm.transpose() << "\nf(x)=" << der_free_objective_t::function(x_nm,p) << std::endl;
  std::cout << "Gradient Descent" << std::endl;
  std::cout << "x=" << x_gd.transpose() << "\nf(x)=" << der_free_objective_t::function(x_gd,p) << std::endl;
  std::cout << "Adam" << std::endl;
  std::cout << "x=" << x_adam.transpose() << "\nf(x)=" << der_free_objective_t::function(x_adam,p) << std::endl;
  
  return 0;
}  