# Set the title of the plot
set title "Steps and Absolute Value Function"

# Set the labels for the axes
set xlabel "X-axis"
set ylabel "Y-axis"

# Set the grid
set grid

# Set the style for the lines
set style line 1 lc rgb '#0060ad' lt 1 lw 2 pt 7 ps 0.8   # Blue line for data points
set style line 2 lc rgb '#dd181f' lt 1 lw 2               # Red line for absolute value function

# Extend the x range
set xrange [-10:10]

# Plot the data from steps.plt and the absolute value function
plot "steps.plt" using 1:2 with linespoints linestyle 1 title "Steps Data", \
     abs(x) with lines linestyle 2 title "Absolute Value Function"

pause -1 "Close gnuplot window. "