# Define the ackley_function using ternary operators
ackley_function(x0, x1) = -20 * exp(-0.2 * sqrt(0.5 * (x0**2 + x1**2))) - exp(0.5 * (cos(2 * pi * x0) + cos(2 * pi * x1))) + exp(1) + 20

# Set the range for x0 and x1
set xrange [-10:10]
set yrange [-10:10]

set title "Ackley Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot ackley_function(x,y) title "Ackley Function",\
    "steps_4.280965_0.809051_Ackley_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_4.280965_0.809051_Ackley_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_4.280965_0.809051_Ackley_Adam.plt" with lines title "Adam",\
    "steps_4.280965_0.809051_Ackley_NelderMead.plt" with lines title "Nelder-Mead"

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."