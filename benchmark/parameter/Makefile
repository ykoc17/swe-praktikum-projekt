include ../Makefile.inc

# List of object files
OBJS_ACKLEY = ackley.o
OBJS_STEP = step.o


# Target executables
TARGET_ACKLEY = ackley.exe
TARGET_STEP = step.exe

# Default target
all: ackley step

# Link the object files to create the ackley executable
ackley: $(OBJS_ACKLEY)
	$(CPPC) $(OBJS_ACKLEY) -o $(TARGET_ACKLEY) $(LIBS)

# Link the object files to create the step executable
step: $(OBJS_STEP)
	$(CPPC) $(OBJS_STEP) -o $(TARGET_STEP) $(LIBS)

# Dependencies for ackley.o
ackley.o: ../../src/gradientDescent.hpp
ackley.o: ../../src/minimizer.hpp
ackley.o: ../../src/derivativeObjective.hpp
ackley.o: ../../src/derivativeFreeObjective.hpp
ackley.o: ../../src/neldermead.hpp
ackley.o: ../../src/derivativeFreeMinimizer.hpp
ackley.o: ../../src/derivativeMinimizer.hpp
ackley.o: ../../src/gradientSampling.hpp
ackley.o: ../../src/adam.hpp

# Dependencies for step.o
step.o: ../../src/gradientDescent.hpp
step.o: ../../src/minimizer.hpp
step.o: ../../src/derivativeObjective.hpp
step.o: ../../src/derivativeFreeObjective.hpp
step.o: ../../src/neldermead.hpp
step.o: ../../src/derivativeFreeMinimizer.hpp
step.o: ../../src/derivativeMinimizer.hpp

# Clean target
clean:
	rm -f $(OBJS_ACKLEY) $(OBJS_STEP) $(TARGET_ACKLEY) $(TARGET_STEP) *.plt Makefile.bak *.out

.PHONY: all clean