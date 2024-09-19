include ../Makefile.inc

# List of object files
OBJS_LR = logistic_regression.o

# Target executables
TARGET_LR = logistic_regression.exe

# Default target
all: logistic_regression

# Link the object files to create the maxq executable
logistic_regression: $(OBJS_LR)
	$(CPPC) $(OBJS_LR) -o $(TARGET_LR)

# Dependencies for maxq.o
logistic_regression.o: ../../src/gradientDescent.hpp
logistic_regression.o: ../../src/minimizer.hpp
logistic_regression.o: ../../src/derivativeObjective.hpp
logistic_regression.o: ../../src/derivativeFreeObjective.hpp
logistic_regression.o: ../../src/neldermead.hpp
logistic_regression.o: ../../src/derivativeFreeMinimizer.hpp
logistic_regression.o: ../../src/derivativeMinimizer.hpp
logistic_regression.o: ../../src/gradientSampling.hpp
logistic_regression.o: ../../src/adam.hpp

# Clean target
clean:
	rm -f $(OBJS_LR) $(TARGET_LR) *.plt Makefile.bak *.out

.PHONY: all clean