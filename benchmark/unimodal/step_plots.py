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

#Step function
def step_function(x):
    x = np.asarray(x)  # Ensure x is a NumPy array
    y = np.zeros_like(x)
    
    mask1 = x < 4
    mask2 = (x >= 4) & (x <= 10)
    mask3 = x > 10
    
    y[mask1] = -x[mask1]
    y[mask2] = -0.3 * x[mask2] - 5
    y[mask3] = (x[mask3] - 12) * (x[mask3] - 12) - 10
    
    
    return y
        


step_ground_truth = -10
step_number_test_cases = 10

""" pu.convergence_plot("Step", step_function, step_ground_truth, step_number_test_cases, "20.808081")
pu.convergence_plot("Step", step_function, step_ground_truth, step_number_test_cases, "-3.434343")
pu.convergence_plot("Step", step_function, step_ground_truth, step_number_test_cases, "6.666667") """
pu.boxplot_time("Step", step_function, step_ground_truth, step_number_test_cases, eigenlm=False)
pu.boxplot_iterations("Step", step_function, step_ground_truth, step_number_test_cases, eigenlm=False)
pu.boxplot_final_values("Step", step_function, step_ground_truth, step_number_test_cases, eigenlm=False)
pu.boxplot_loss_values("Step", step_function, step_ground_truth, step_number_test_cases, eigenlm=False)
#pu.boxplot_flops_values("Step", step_function, step_ground_truth, step_number_test_cases)
pu.heatmap("Step", step_function, step_ground_truth, step_number_test_cases, eigenlm=False)