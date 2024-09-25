# Define the sphere_function using ternary operators
sphere_function(x0, x1) = (1*(sin(1)+x0))**2+(2*(sin(2)+x1))**2

# Set the range for x0 and x1
set xrange [-20:20]
set yrange [-20:20]

set title "Sphere Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot sphere_function(x,y) title "Sphere Function",\
    "steps_15.555556_15.555556_Sphere_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_15.555556_15.555556_Sphere_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_15.555556_15.555556_Sphere_Adam.plt" with lines title "Adam",\
    "steps_15.555556_15.555556_Sphere_NelderMead.plt" with lines title "Nelder-Mead",\

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."