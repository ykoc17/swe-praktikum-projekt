splot [x_0=-10:10] [x_1=-10:10] (1*(sin(1)+x_0))**2+(2*(sin(2)+x_1))**2, "steps.plt" with lines
pause -1 "Close gnuplot window. "