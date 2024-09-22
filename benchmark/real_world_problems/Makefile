include ../Makefile.inc

# List of object files
OBJS_LR = rl.o

# Target executables
TARGET_LR = rl.exe

# Default target
all: rl

# Link the object files to create the maxq executable
rl: $(OBJS_LR)
	$(CPPC) $(OBJS_LR) -o $(TARGET_LR)

# Dependencies for maxq.o
rl.o: ../../src/gradientDescent.hpp
rl.o: ../../src/minimizer.hpp
rl.o: ../../src/derivativeObjective.hpp
rl.o: ../../src/derivativeFreeObjective.hpp
rl.o: ../../src/neldermead.hpp
rl.o: ../../src/derivativeFreeMinimizer.hpp
rl.o: ../../src/derivativeMinimizer.hpp
rl.o: ../../src/gradientSampling.hpp
rl.o: ../../src/adam.hpp

# Clean target
clean:
	rm -f $(OBJS_LR) $(TARGET_LR) *.plt Makefile.bak *.out

.PHONY: all clean