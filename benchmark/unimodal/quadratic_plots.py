import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore

import sys
import os

parent_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
sys.path.append(parent_dir)

import plot_utils as pu

#Quadratic function
def quadratic_function(x):
    return 100 * x ** 2

quadratic_ground_truth = 0.0
quadratic_number_test_cases = 10

#pu.convergence_plot("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, "-100.000000")
#pu.convergence_plot("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, "55.555556")
pu.boxplot_time("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, eigenlm=False)
pu.boxplot_iterations("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, eigenlm=False)
pu.boxplot_final_values("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, eigenlm=False)
pu.boxplot_loss_values("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, eigenlm=False)
#pu.boxplot_flops_values("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases)
pu.heatmap("Quadratic", quadratic_function, quadratic_ground_truth, quadratic_number_test_cases, eigenlm=False)