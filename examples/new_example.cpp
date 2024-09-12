#include "derivativeObjective.hpp"

template<> void der_objective_t<double>::f(la::vector_t<SType<double>> &x, SOutType &y, const la::vector_t<double> &p) {
    y = x[0]*x[0];
}

int main() {
    la::vector_t<double> x_in(1); 
    x_in << 10;
    la::vector_t<double> p_in(1); 
    p_in << 0;

    std::cout << " x_in = " << x_in << std::endl;

    auto[discv, smoothv, dydx] = der_objective_t<double>::function_and_derivative(x_in, p_in, 10);

    std::cout << "discrete: " << discv << ", smooth: " << smoothv << ", dfdx: " << dydx << std::endl;
}