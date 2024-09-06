#include <iostream>
#include "SType.hpp"


int main () {

	// hiermit ist das "Tape" alloziert und intiiert
	auto tape_ptr = tape::make_smart_tape_ptr();

	// input oder intermediary type (hiermit wird "gerechnet")
	SType<double> x = 4.5;

    set_smfactor(std::numeric_limits<double>::max()); // hiermit ist man wieder im diskreten Fall
	
	// output type: hier werden Ergebnisse zugewiesen
	SOutType y; // immer auf 0 initialisiert

    // equivalent zur Funktion
    //      /  -x,    if x< 0
    // y = |    x,    if 0 < x < 5
    //      \   -2*x  if x > 5
	SMOOTHING() {

		IF( x < 5)
		{
            IF(x < 0 ) {
                y = -1*x; 

            } ELSE() {
                y = x; 
            }

		} ELSE(){

			y = -2*x;
		}
				// dy/dx = 2x = 2*5 = 10

	} SMOOTHING_END()
	
	// den output-adjoint seeden
	y.seed(1.); // immer 1 (fuer euch)!

	BACKPROP();

	double yval = value(y);
	double dydx = derivative(x);

	std::cout << "hallo" << std::endl;
	std::cout << "y= " << yval << std::endl;
	std::cout << "dydx= " << dydx << std::endl;
    
}
