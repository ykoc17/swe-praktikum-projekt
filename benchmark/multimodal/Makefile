include ../Makefile.inc

# List of object files
OBJS_RASTRIGIN = rastrigin.o
OBJS_ACKLEY = ackley.o
OBJS_SCHWEFEL = schwefel.o


# Target executables
TARGET_RASTRIGIN = rastrigin.exe
TARGET_ACKLEY = ackley.exe
TARGET_SCHWEFEL = schwefel.exe


# Default target
all: rastrigin ackley schwefel

# Link the object files to create the maxq executable
rastrigin: $(OBJS_RASTRIGIN)
	$(CPPC) $(OBJS_RASTRIGIN) -o $(TARGET_RASTRIGIN) $(LIBS)

ackley: $(OBJS_ACKLEY)
	$(CPPC) $(OBJS_ACKLEY) -o $(TARGET_ACKLEY) $(LIBS)

schwefel: $(OBJS_SCHWEFEL)
	$(CPPC) $(OBJS_SCHWEFEL) -o $(TARGET_SCHWEFEL) $(LIBS)


# Dependencies for rastrigin.o
rastrigin.o: ../../src/gradientDescent.hpp
rastrigin.o: ../../src/minimizer.hpp
rastrigin.o: ../../src/derivativeObjective.hpp
rastrigin.o: ../../src/derivativeFreeObjective.hpp
rastrigin.o: ../../src/neldermead.hpp
rastrigin.o: ../../src/derivativeFreeMinimizer.hpp
rastrigin.o: ../../src/derivativeMinimizer.hpp
rastrigin.o: ../../src/gradientSampling.hpp
rastrigin.o: ../../src/adam.hpp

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

# Dependencies for schwefel.o
schwefel.o: ../../src/gradientDescent.hpp
schwefel.o: ../../src/minimizer.hpp
schwefel.o: ../../src/derivativeObjective.hpp
schwefel.o: ../../src/derivativeFreeObjective.hpp
schwefel.o: ../../src/neldermead.hpp
schwefel.o: ../../src/derivativeFreeMinimizer.hpp
schwefel.o: ../../src/derivativeMinimizer.hpp
schwefel.o: ../../src/gradientSampling.hpp
schwefel.o: ../../src/adam.hpp

# Clean target
clean:
	rm -f $(OBJS_RASTRIGIN) $(OBJS_ACKLEY) $(OBJS_SCHWEFEL)  $(TARGET_RASTRIGIN) $(TARGET_ACKLEY) $(TARGET_SCHWEFEL) *.plt Makefile.bak *.out

.PHONY: all clean