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

#Dem function
def dem_function(x0, x1):
    if (5*x0 + x1 > -5*x0 + x1):
        if (5*x0 + x1 > x0*x0 + x1*x1 + 4*x1):
            return 5*x0 + x1
        else:
            return x0*x0 + x1*x1 + 4*x1
        
    else:
        if (-5*x0 + x1 > x0*x0 + x1*x1 + 4*x1):
            return -5*x0 + x1
        else:
            return x0*x0 + x1*x1 + 4*x1
        


dem_ground_truth = -3
dem_number_test_cases = 10

pu.boxplot_time("Dem", dem_function, dem_ground_truth, dem_number_test_cases, eigenlm=False)
pu.boxplot_iterations("Dem", dem_function, dem_ground_truth, dem_number_test_cases, eigenlm=False)
pu.boxplot_final_values("Dem", dem_function, dem_ground_truth, dem_number_test_cases, eigenlm=False)
pu.boxplot_loss_values("Dem", dem_function, dem_ground_truth, dem_number_test_cases, eigenlm=False)
#pu.boxplot_flops_values("Dem", dem_function, dem_ground_truth, dem_number_test_cases)
pu.heatmap("Dem", dem_function, dem_ground_truth, dem_number_test_cases, eigenlm=False)