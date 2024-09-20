import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore
import math as m

import sys
import os

parent_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
sys.path.append(parent_dir)

import plot_utils as pu

#Sphere function
def sphere_function(x):
    return ((1*(m.sin(1)+x[0]))*(1*(m.sin(1)+x[0]))) + ((2*(m.sin(2)+x[1]))*(2*(m.sin(2)+x[1])))

x0 = -m.sin(1)
x1 = -m.sin(2)
sphere_ground_truth = (1*(m.sin(1)+x0))*(1*(m.sin(1)+x0)) + (2*(m.sin(2)+x1))*(2*(m.sin(2)+x1))
sphere_number_test_cases = 10

pu.boxplot_time("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.boxplot_iterations("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.boxplot_final_values("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.boxplot_loss_values("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.boxplot_flops_values("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.convergence_plot("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)
pu.heatmap("Sphere", sphere_function, sphere_ground_truth, sphere_number_test_cases)