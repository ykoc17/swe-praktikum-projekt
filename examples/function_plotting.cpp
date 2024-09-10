#include <fstream>
#include <iostream>
#include "SType.hpp"


std::tuple<double, double> function_and_derivative(double x) {

    auto tape_ptr = tape::make_smart_tape_ptr();

    SType<double> sx = x;
    SOutType o; // output!

    set_smfactor(10);

    SMOOTHING()

        IF(sx < 3) {
            o = sx*sx;
        } ELSE() {
            o = -sx*sx;
        }

    SMOOTHING_END()

    o.seed(1);

    BACKPROP();

    // FALLS DER NICHT-GESMOOTHE WERT BENÖTIGT WIRD:    
    // double discrete_value;
    // BACKPROP_BEGIN();
    //     discrete_value = value(o);
    // BACKPROP_END();

    // value kommt vom Ergebnistyp
    // Ableitung kommt von den SType (oder STypes)
    return std::make_tuple(value(o), derivative(sx));

}

int main() {

    std::ofstream file("output.txt");

    // eintrag [0, 2, ...] sind f(x)
    // eintrag [1, 3, ...] sind df/dx
    for(double x = -5; x < 10; x+=0.001) {
        auto [y, dydx] = function_and_derivative(x);
        file << y << " " << dydx << " ";
    }
    

	
}
    

