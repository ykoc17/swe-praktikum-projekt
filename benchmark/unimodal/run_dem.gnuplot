# Define the dem_function using ternary operators
dem_function(x0, x1) = (5*x0 + x1 > -5*x0 + x1) ? \
                       ((5*x0 + x1 > x0*x0 + x1*x1 + 4*x1) ? (5*x0 + x1) : (x0*x0 + x1*x1 + 4*x1)) : \
                       ((-5*x0 + x1 > x0*x0 + x1*x1 + 4*x1) ? (-5*x0 + x1) : (x0*x0 + x1*x1 + 4*x1))

# Set the range for x0 and x1
set xrange [-100:100]
set yrange [-100:100]

set title "DEM Function Plot"
set xlabel "x0"
set ylabel "x1"

# Plot the function
splot dem_function(x,y) title "DEM Function",\
    "steps_73.368378_80.094990_Dem_GradientDescent.plt" with lines title "Gradient Descent",\
    "steps_73.368378_80.094990_Dem_GradientSampling.plt" with lines title "Gradient Sampling",\
    "steps_73.368378_80.094990_Dem_Adam.plt" with lines title "Adam",\
    "steps_73.368378_80.094990_Dem_NelderMead.plt" with lines title "Nelder-Mead",\

# Pause to keep the Gnuplot window open
pause -1 "Press Enter to close the Gnuplot window."