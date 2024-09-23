set title "2D Sphere Function Plot"
set xlabel "x0"
set ylabel "x1"
splot [x_0=-20:20] [x_1=-20:20] (1*(sin(1)+x_0))**2+(2*(sin(2)+x_1))**2, "steps_-17.171717_-17.171717_Sphere_GradientDescent.plt" with lines
#splot [x_0=-20:20] [x_1=-20:20] (1*(sin(1)+x_0))**2+(2*(sin(2)+x_1))**2, "steps_-17.171717_-17.171717_Sphere_Adam.plt" with lines
#splot [x_0=-20:20] [x_1=-20:20] (1*(sin(1)+x_0))**2+(2*(sin(2)+x_1))**2, "steps_-17.171717_-17.171717_Sphere_GradientSampling.plt" with lines
#splot [x_0=-20:20] [x_1=-20:20] (1*(sin(1)+x_0))**2+(2*(sin(2)+x_1))**2, "steps_-17.171717_-17.171717_Sphere_NelderMead.plt" with lines
pause -1 "Press Enter to close the Gnuplot window."