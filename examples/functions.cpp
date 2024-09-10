#include <iostream>
#include "SType.hpp"


int main () {

	// hiermit ist das "Tape" alloziert und intiiert
	auto tape_ptr = tape::make_smart_tape_ptr();

	// input oder intermediary type (hiermit wird "gerechnet")
	SType<double> x = 0.1;

    set_smfactor(10); // hiermit ist man wieder im diskreten Fall
	
	// output type: hier werden Ergebnisse zugewiesen
	SOutType y; // immer auf 0 initialisiert


	SMOOTHING() {

		IF( x < 0)
		{
			y = -1*x; 
		} ELSE(){

			y = 1*x;
		}
				// dy/dx = 2x = 2*5 = 10

	} SMOOTHING_END()
	
	// den output-adjoint seeden
	y.seed(1.); // immer 1 (fuer euch)!

	BACKPROP();

	// smooth value
	double yval = value(y);
	// smooth derivative
	double dydx = derivative(x);

	std::cout << "hallo" << std::endl;
	std::cout << "y= " << yval << std::endl;
	std::cout << "dydx= " << dydx << std::endl;
    
}
