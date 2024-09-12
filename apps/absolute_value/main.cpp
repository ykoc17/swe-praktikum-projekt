#include "absolute_value.hpp"
#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/linearAlgebra.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
  using T=double;
  using namespace std;
  assert(argc==2);
  int nx=std::stoi(argv[1]);

  la::vector_t<T> x(nx); 
  x(0)=5.0;

  la::vector_t<T> p(0);

  gradientdescent_minimizer_t<T> minimizer(1e-7, true, 10.0);
  x=minimizer.run(x,p);
  minimizer.plot("steps.plt",0);

/*   adam_minimizer_t<T> minimizer(1e-7, false, 10.0);
  minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
  //minimizer.set_size(np);
  x=minimizer.run(x,p);
  minimizer.plot("steps.plt",0); */

  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, 10.0);
  cout << "x=" << x.transpose() << "\nf(x)=" << y << endl;
  
  return 0;
}  