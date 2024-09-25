# Define the schwefel_function using ternary operators
schwefel_function(x0, x1) = 418.9829 * 2 - (x0 * sin(sqrt(abs(x0))) + x1 * sin(sqrt(abs(x1))))

# Set the range for x0 and x1
set xrange [-500:500]
set yrange [-500:500]

set title "Schwefel Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot schwefel_function(x,y) title "Schwefel Function",\
    "steps_248.974702_232.459910_Schwefel_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_248.974702_232.459910_Schwefel_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_248.974702_232.459910_Schwefel_Adam.plt" with lines title "Adam",\
    "steps_248.974702_232.459910_Schwefel_NelderMead.plt" with lines title "Nelder-Mead"

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."