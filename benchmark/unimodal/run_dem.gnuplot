# Define the dem_function using ternary operators
dem_function(x0, x1) = (5*x0 + x1 > -5*x0 + x1) ? \
                       ((5*x0 + x1 > x0*x0 + x1*x1 + 4*x1) ? (5*x0 + x1) : (x0*x0 + x1*x1 + 4*x1)) : \
                       ((-5*x0 + x1 > x0*x0 + x1*x1 + 4*x1) ? (-5*x0 + x1) : (x0*x0 + x1*x1 + 4*x1))

# Set the range for x0 and x1
set xrange [-20:20]
set yrange [-20:20]

set title "DEM Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
#splot dem_function(x, y), "steps_-12.502389_5.382817_Dem_GradientDescent.plt" with lines
#splot dem_function(x, y), "steps_-12.502389_5.382817_Dem_GradientSampling.plt" with lines
#splot dem_function(x, y), "steps_-12.502389_5.382817_Dem_Adam.plt" with lines
splot dem_function(x, y), "steps_-12.502389_5.382817_Dem_NelderMead.plt" with lines

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."