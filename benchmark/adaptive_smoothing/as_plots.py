import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore
import math as m
import as_plot_utils as aspu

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
dem_number_test_cases = 1


aspu.as_boxplot_time("dem", dem_function, dem_ground_truth, dem_number_test_cases)
aspu.as_boxplot_iterations("dem", dem_function, dem_ground_truth, dem_number_test_cases)
aspu.as_boxplot_final_values("dem", dem_function, dem_ground_truth, dem_number_test_cases)
aspu.as_boxplot_loss_values("dem", dem_function, dem_ground_truth, dem_number_test_cases)
aspu.as_heatmap("dem", dem_function, dem_ground_truth, dem_number_test_cases)