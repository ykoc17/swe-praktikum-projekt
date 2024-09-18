#include "dem.hpp"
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
  gradientdescent_minimizer_t<T> minimizer(true, false);
  minimizer.set_accuracy(1e-8).set_smfactor(0.5);
  x=minimizer.run(x,p);
  minimizer.plot("steps_gd.plt",0);

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "Opt-off: x=" << x.transpose() << "\nf(x)=" << y << endl;

  x(0)=1.0;
  x(1)=1.0;

std::cout << "\nGradient Descent" << std::endl;
  gradientdescent_minimizer_t<T> minimizer5(true, true);
  minimizer5.set_accuracy(1e-8).set_smfactor(0.5).set_sm_upper_bound(10).set_sm_lower_bound(1e-8).set_sm_update_factor(0.1);
  x=minimizer5.run(x,p);
  minimizer5.plot("steps_gd.plt",0);

  auto [y_disc5, y5, dydx5] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "Opt-on: x=" << x.transpose() << "\nf(x)=" << y5 << endl;

  x(0)=1.0;
  x(1)=1.0;

std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer2(true, false);
  minimizer2.set_accuracy(1e-8).set_smfactor(0.5);
  minimizer2.set_params(0.1, 0.9, 0.999, 1e-8);
  x=minimizer2.run(x,p);
  minimizer2.plot("steps_adam.plt",0);

  auto [y_disc2, y2, dydx2] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "Opt-off: x=" << x.transpose() << "\nf(x)=" << y2 << endl;

  x(0)=1.0;
  x(1)=1.0;

std::cout << "\nAdam" << std::endl;
  adam_minimizer_t<T> minimizer9(true, true);
  minimizer9.set_accuracy(1e-8).set_smfactor(0.5);
  minimizer9.set_params(0.1, 0.9, 0.999, 1e-8);
  x=minimizer9.run(x,p);
  minimizer9.plot("steps_adam.plt",0);

  auto [y_disc9, y9, dydx9] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "Opt-on: x=" << x.transpose() << "\nf(x)=" << y9 << endl;

/* std::cout << "Gradient Sampling" << endl;
  gradientsampling_minimizer_t<T> minimizer3(1e-5, false, 0.5);
  minimizer3.set_params(0.9, 0.99, 2.5, 0.6, 0.7);
  x = minimizer3.run(x,p);

  auto [y_disc3, y3, dydx3] = der_objective_t<T>::function_and_derivative(x, p, 0.5);
  cout << "x=" << x.transpose() << "\nf(x)=" << y3 << endl;
 */


  std::cout << "Right answer: x=[0,-3], f(x)=-3" << std::endl;
  
  return 0;
}  