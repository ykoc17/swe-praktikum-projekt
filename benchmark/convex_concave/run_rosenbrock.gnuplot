# Define the rosenbrock_function using ternary operators
rosenbrock_function(x0, x1) = 100 * (x1-x0*x0) * (x1-x0*x0) + (1-x0) * (1-x0)

# Set the range for x0 and x1
set xrange [-20:20]
set yrange [-20:20]

set title "2D Rosenbrock Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot rosenbrock_function(x,y) title "DEM Function",\
    "steps_7.110355_15.078101_Rosenbrock_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_7.110355_15.078101_Rosenbrock_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_7.110355_15.078101_Rosenbrock_Adam.plt" with lines title "Adam",\
    "steps_7.110355_15.078101_Rosenbrock_NelderMead.plt" with lines title "Nelder-Mead",\

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."