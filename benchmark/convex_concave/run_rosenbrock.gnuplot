set title "2D Rosenbrock Function Plot"
set xlabel "x0"
set ylabel "x1"
#splot [x_0=-20:20] [x_1=-20:20] 100 * (x_1-x_0*x_0) * (x_1-x_0*x_0) + (1-x_0) * (1-x_0), "steps_Sphere_GradientDescent.plt" with lines
#splot [x_0=-20:20] [x_1=-20:20] 100 * (x_1-x_0*x_0) * (x_1-x_0*x_0) + (1-x_0) * (1-x_0), "steps_Sphere_Adam.plt" with lines
splot [x_0=-20:20] [x_1=-20:20] 100 * (x_1-x_0*x_0) * (x_1-x_0*x_0) + (1-x_0) * (1-x_0), "steps_Sphere_GradientSampling.plt" with lines
#splot [x_0=-20:20] [x_1=-20:20] 100 * (x_1-x_0*x_0) * (x_1-x_0*x_0) + (1-x_0) * (1-x_0), "steps_Sphere_NelderMead.plt" with lines
pause -1 "Press Enter to close the Gnuplot window."