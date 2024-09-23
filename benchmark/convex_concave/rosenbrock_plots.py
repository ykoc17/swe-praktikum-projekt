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

#Rosenbrock function
def rosenbrock_function(x0, x1):
    return 100 * (x1-x0*x0) * (x1-x0*x0) + (1-x0) * (1-x0)

rosenbrock_ground_truth = 0.0
rosenbrock_number_test_cases = 10

pu.boxplot_time("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)
pu.boxplot_iterations("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)
pu.boxplot_final_values("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)
pu.boxplot_loss_values("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)
#pu.boxplot_flops_values("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)
pu.heatmap("Rosenbrock", rosenbrock_function, rosenbrock_ground_truth, rosenbrock_number_test_cases, gs=False, eigenlm=False)