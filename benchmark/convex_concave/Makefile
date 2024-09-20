include ../Makefile.inc

# List of object files
OBJS_CC = convex_concave.o
OBJS_ROSENBROCK = rosenbrock.o

# Target executables
TARGET_CC = convex_concave.exe
TARGET_ROSENBROCK = rosenbrock.exe

# Default target
all: convex_concave rosenbrock

# Link the object files to create the maxq executable
convex_concave: $(OBJS_CC)
	$(CPPC) $(OBJS_CC) -o $(TARGET_CC)

# Link the object files to create the rosenbrock executable
rosenbrock: $(OBJS_ROSENBROCK)
	$(CPPC) $(OBJS_ROSENBROCK) -o $(TARGET_ROSENBROCK) $(LIBS)

# Dependencies for maxq.o
convex_concave.o: ../../src/gradientDescent.hpp
convex_concave.o: ../../src/minimizer.hpp
convex_concave.o: ../../src/derivativeObjective.hpp
convex_concave.o: ../../src/derivativeFreeObjective.hpp
convex_concave.o: ../../src/neldermead.hpp
convex_concave.o: ../../src/derivativeFreeMinimizer.hpp
convex_concave.o: ../../src/derivativeMinimizer.hpp
convex_concave.o: ../../src/gradientSampling.hpp
convex_concave.o: ../../src/adam.hpp

# Dependencies for rosenbrock.o
rosenbrock.o: ../../src/gradientDescent.hpp
rosenbrock.o: ../../src/minimizer.hpp
rosenbrock.o: ../../src/derivativeObjective.hpp
rosenbrock.o: ../../src/derivativeFreeObjective.hpp
rosenbrock.o: ../../src/neldermead.hpp
rosenbrock.o: ../../src/derivativeFreeMinimizer.hpp
rosenbrock.o: ../../src/derivativeMinimizer.hpp

# Clean target
clean:
	rm -f $(OBJS_CC) $(OBJS_ROSENBROCK) $(TARGET_CC) $(TARGET_ROSENBROCK) *.plt Makefile.bak *.out

.PHONY: all clean