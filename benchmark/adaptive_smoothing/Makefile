include ../Makefile.inc

# List of object files
OBJS_AS = as.o

# Target executables
TARGET_AS = as.exe

# Default target
all: as

# Link the object files to create the maxq executable
as: $(OBJS_AS)
	$(CPPC) $(OBJS_AS) -o $(TARGET_AS)

# Dependencies for maxq.o
as.o: ../../src/gradientDescent.hpp
as.o: ../../src/minimizer.hpp
as.o: ../../src/derivativeObjective.hpp
as.o: ../../src/derivativeFreeObjective.hpp
as.o: ../../src/neldermead.hpp
as.o: ../../src/derivativeFreeMinimizer.hpp
as.o: ../../src/derivativeMinimizer.hpp
as.o: ../../src/gradientSampling.hpp
as.o: ../../src/adam.hpp

# Clean target
clean:
	rm -f $(OBJS_AS) $(TARGET_AS) *.plt Makefile.bak *.out

.PHONY: all clean