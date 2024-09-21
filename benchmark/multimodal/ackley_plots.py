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

#Ackley
def ackley_function(x):
    return -20 * m.exp(-0.2*m.sqrt(0.5*(x(0)*x(0)+x(1)*x(1)))) - m.exp(0.5*(m.cos(2*m.pi*x(0))+m.cos(2*m.pi*x(1)))) + m.e + 20

ackley_ground_truth = 0.0
ackley_number_test_cases = 10

pu.boxplot_time("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.boxplot_iterations("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.boxplot_final_values("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.boxplot_loss_values("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.boxplot_flops_values("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.convergence_plot("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)
pu.heatmap("Ackley", ackley_function, ackley_ground_truth, ackley_number_test_cases)