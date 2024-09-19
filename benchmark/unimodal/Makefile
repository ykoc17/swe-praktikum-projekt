include ../Makefile.inc

# List of object files
OBJS_MAXQ = maxq.o
OBJS_DEM = dem.o
OBJS_GRIEWANK = griewank.o
OBJS_ROSENBROCK = rosenbrock.o
OBJS_QUADRATIC = quadratic.o
OBJS_STEP = step.o
OBJS_SPHERE = sphere.o

# Target executables
TARGET_MAXQ = maxq.exe
TARGET_DEM = dem.exe
TARGET_GRIEWANK = griewank.exe
TARGET_ROSENBROCK = rosenbrock.exe
TARGET_QUADRATIC = quadratic.exe
TARGET_STEP = step.exe
TARGET_SPHERE = sphere.exe

# Default target
all: maxq dem griewank rosenbrock quadratic step sphere

# Link the object files to create the maxq executable
maxq: $(OBJS_MAXQ)
	$(CPPC) $(OBJS_MAXQ) -o $(TARGET_MAXQ) $(LIBS)

# Link the object files to create the dem executable
dem: $(OBJS_DEM)
	$(CPPC) $(OBJS_DEM) -o $(TARGET_DEM) $(LIBS)

# Link the object files to create the griewank executable
griewank: $(OBJS_GRIEWANK)
	$(CPPC) $(OBJS_GRIEWANK) -o $(TARGET_GRIEWANK) $(LIBS)

# Link the object files to create the rosenbrock executable
rosenbrock: $(OBJS_ROSENBROCK)
	$(CPPC) $(OBJS_ROSENBROCK) -o $(TARGET_ROSENBROCK) $(LIBS)

# Link the object files to create the quadratic executable
quadratic: $(OBJS_QUADRATIC)
	$(CPPC) $(OBJS_QUADRATIC) -o $(TARGET_QUADRATIC) $(LIBS)

# Link the object files to create the step executable
step: $(OBJS_STEP)
	$(CPPC) $(OBJS_STEP) -o $(TARGET_STEP) $(LIBS)

# Link the object files to create the sphere executable
sphere: $(OBJS_SPHERE)
	$(CPPC) $(OBJS_SPHERE) -o $(TARGET_SPHERE) $(LIBS)

# Dependencies for maxq.o
maxq.o: ../../src/gradientDescent.hpp
maxq.o: ../../src/minimizer.hpp
maxq.o: ../../src/derivativeObjective.hpp
maxq.o: ../../src/derivativeFreeObjective.hpp
maxq.o: ../../src/neldermead.hpp
maxq.o: ../../src/derivativeFreeMinimizer.hpp
maxq.o: ../../src/derivativeMinimizer.hpp
maxq.o: ../../src/gradientSampling.hpp
maxq.o: ../../src/adam.hpp

# Dependencies for dem.o
dem.o: ../../src/gradientDescent.hpp
dem.o: ../../src/minimizer.hpp
dem.o: ../../src/derivativeObjective.hpp
dem.o: ../../src/derivativeFreeObjective.hpp
dem.o: ../../src/neldermead.hpp
dem.o: ../../src/derivativeFreeMinimizer.hpp
dem.o: ../../src/derivativeMinimizer.hpp
dem.o: ../../src/gradientSampling.hpp
dem.o: ../../src/adam.hpp

# Dependencies for griewank.o
griewank.o: ../../src/gradientDescent.hpp
griewank.o: ../../src/minimizer.hpp
griewank.o: ../../src/derivativeObjective.hpp
griewank.o: ../../src/derivativeFreeObjective.hpp
griewank.o: ../../src/neldermead.hpp
griewank.o: ../../src/derivativeFreeMinimizer.hpp
griewank.o: ../../src/derivativeMinimizer.hpp

# Dependencies for rosenbrock.o
rosenbrock.o: ../../src/gradientDescent.hpp
rosenbrock.o: ../../src/minimizer.hpp
rosenbrock.o: ../../src/derivativeObjective.hpp
rosenbrock.o: ../../src/derivativeFreeObjective.hpp
rosenbrock.o: ../../src/neldermead.hpp
rosenbrock.o: ../../src/derivativeFreeMinimizer.hpp
rosenbrock.o: ../../src/derivativeMinimizer.hpp

# Dependencies for quadratic.o
quadratic.o: ../../src/gradientDescent.hpp
quadratic.o: ../../src/minimizer.hpp
quadratic.o: ../../src/derivativeObjective.hpp
quadratic.o: ../../src/derivativeFreeObjective.hpp
quadratic.o: ../../src/neldermead.hpp
quadratic.o: ../../src/derivativeFreeMinimizer.hpp
quadratic.o: ../../src/derivativeMinimizer.hpp

# Dependencies for step.o
step.o: ../../src/gradientDescent.hpp
step.o: ../../src/minimizer.hpp
step.o: ../../src/derivativeObjective.hpp
step.o: ../../src/derivativeFreeObjective.hpp
step.o: ../../src/neldermead.hpp
step.o: ../../src/derivativeFreeMinimizer.hpp
step.o: ../../src/derivativeMinimizer.hpp

# Dependencies for sphere.o
sphere.o: ../../src/gradientDescent.hpp
sphere.o: ../../src/minimizer.hpp
sphere.o: ../../src/derivativeObjective.hpp
sphere.o: ../../src/derivativeFreeObjective.hpp
sphere.o: ../../src/neldermead.hpp
sphere.o: ../../src/derivativeFreeMinimizer.hpp
sphere.o: ../../src/derivativeMinimizer.hpp

# Clean target
clean:
	rm -f $(OBJS_MAXQ) $(OBJS_DEM) $(OBJS_GRIEWANK) $(OBJS_ROSENBROCK) $(OBJS_QUADRATIC) $(OBJS_STEP) $(OBJS_SPHERE) $(TARGET_MAXQ) $(TARGET_DEM) $(TARGET_GRIEWANK) $(TARGET_ROSENBROCK) $(TARGET_QUADRATIC) $(TARGET_STEP) $(TARGET_SPHERE) *.plt Makefile.bak *.out

.PHONY: all clean