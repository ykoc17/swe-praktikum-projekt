import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore
import cmath as m

import sys
import os

parent_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
sys.path.append(parent_dir)

import plot_utils as pu

#Schwefel
def schwefel_function(x):
    return 418.9829 * 2 - x[0]*m.sin(m.sqrt(abs(x[0]))) - x[1]*m.sin(m.sqrt(abs(x[1])))

schwefel_ground_truth = 0.0
schwefel_number_test_cases = 10

pu.boxplot_time("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.boxplot_iterations("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.boxplot_final_values("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.boxplot_loss_values("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.boxplot_flops_values("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.convergence_plot("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)
pu.heatmap("Schwefel", schwefel_function, schwefel_ground_truth, schwefel_number_test_cases)