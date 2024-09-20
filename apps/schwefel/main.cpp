#include "schwefel.hpp"
#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"
#include "src/linearAlgebra.hpp"
#include "src/gradientSampling.hpp"

#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;

  la::vector_t<T> x(2); 
  x(0)=300;
  x(1)=300;

  la::vector_t<T> p(0);

std::cout << "Nelder Mead" << std::endl;
  neldermead_minimizer_t<T> minimizer1(1.0, 0.5, 2.0, 1e-7, true);
  x=minimizer1.run(x,p,1000);
  std::cout << "x=" << x.transpose() << "\nf(x)=" << der_free_objective_t::function(x,p) << std::endl;
  minimizer1.plot("steps_nm.plt",0);
  la::vector_t<T> x_nm = x;

  x(0)=300;
  x(1)=300;

std::cout << "\nGradient Descent" << std::endl;
  gradientdescent_minimizer_t<T> minimizer(1e-2, true, 0.5);
  x=minimizer.run(x,p,1000);
  minimizer.plot("steps_gd.plt",0);

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y << endl;
  la::vector_t<T> x_gd = x;

  x(0)=300;
  x(1)=300;

std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer2(1e-2, true, 0.5);
  minimizer2.set_params(0.1, 0.9, 0.999, 1e-8);
  x=minimizer2.run(x,p,1000);
  minimizer2.plot("steps_adam.plt",0);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y2 << endl;
  la::vector_t<T> x_adam = x;

std::cout << "Gradient Sampling" << endl;
  gradientsampling_minimizer_t<T> minimizer3(1e-5, false, 0.5);
  minimizer3.set_params(0.8, 0.9, 0.1, 0.9, 0.9);
  x = minimizer3.run(x,p,1000);

  auto [y_disc3, y3, dydx3] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y3 << endl;
  la::vector_t<T> x_gs = x;


  std::cout << "\nResults:" << std::endl;
  std::cout << "Nelder Mead" << std::endl;
  std::cout << "x=" << x_nm.transpose() << "\nf(x)=" << der_free_objective_t::function(x_nm,p) << std::endl;
  std::cout << "Gradient Descent" << std::endl;
  std::cout << "x=" << x_gd.transpose() << "\nf(x)=" << y << std::endl;
  std::cout << "Adam" << std::endl;
  std::cout << "x=" << x_adam.transpose() << "\nf(x)=" << y2 << std::endl;
  std::cout << "Gradient Sampling" << std::endl;
  std::cout << "x=" << x_gs.transpose() << "\nf(x)=" << y3 << std::endl;
  std::cout << "Right answer: x=[420.9687,420.9687], f(x)=0" << std::endl;

  return 0;
}