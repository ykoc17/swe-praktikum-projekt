#include <iostream>
#include "ad.hpp"

using adjoint_t = ad::adjoint_t<double>;
using adjoint = ad::adjoint<double>;

int main() {

    adjoint::global_tape = adjoint::tape_t::create(); // create an adjoint-tape
    // R^n -> R 

    adjoint_t a = 2;
    adjoint_t b = 3;

    // define which are the inputs
    adjoint::global_tape->register_variable(a);
    adjoint::global_tape->register_variable(b);

    // c = f(a,b)
    adjoint_t c = a*b;
    // adjoint_t c = a*b*b*exp(a);
    
    // "seeding"
    ad::derivative(c) = 1.0;

    // trigger backpropagation
    adjoint::global_tape->interpret_adjoint(); // chain rule, backprop

    std::cout << ad::value(c) << std::endl; // ad::value() is the value
    std::cout << "dc/dc = " << ad::derivative(c) << std::endl; // ad::derivative() is the adjoint
    std::cout << "dc/da = " << ad::derivative(a) << std::endl; // ad::derivative() is the adjoint
    std::cout << "dc/db = " << ad::derivative(b) << std::endl; // ad::derivative() is the adjoint


}
