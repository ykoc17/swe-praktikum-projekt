include ../Makefile.inc

# List of object files
OBJS_CC = convex_concave.o

# Target executables
TARGET_CC = convex_concave.exe

# Default target
all: convex_concave

# Link the object files to create the maxq executable
convex_concave: $(OBJS_CC)
	$(CPPC) $(OBJS_CC) -o $(TARGET_CC)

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

# Clean target
clean:
	rm -f $(OBJS_CC) $(TARGET_CC) *.plt Makefile.bak *.out

.PHONY: all clean