# Define the rastrigin_function using ternary operators
rastrigin_function(x0, x1) = 20 + x0**2 + x1**2 - 10 * (cos(2 * pi * x0) + cos(2 * pi * x1))

# Set the range for x0 and x1
set xrange [-3:3]
set yrange [-3:3]

set title "Rastrigin Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot rastrigin_function(x,y) title "Rastrigin Function",\
    "steps_0.060801_-2.444975_Rastrigin_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_0.060801_-2.444975_Rastrigin_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_0.060801_-2.444975_Rastrigin_Adam.plt" with lines title "Adam",\
    "steps_0.060801_-2.444975_Rastrigin_NelderMead.plt" with lines title "Nelder-Mead"
# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."