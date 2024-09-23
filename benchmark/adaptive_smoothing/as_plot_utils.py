import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore

import sys
import os

parent_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
sys.path.append(parent_dir)

import plot_utils as pu

############################################################################################################
# Time
def as_boxplot_time(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Read the time values from the files
    if gd:
        gd_times = pu.read_values_from_file("time_" + objective_name + "_GradientDescent_asoff_son.plt")
    if a:
        a_times = pu.read_values_from_file("time_" + objective_name + "_Adam_asoff_son.plt")
    if gd_as:
        gd_as_times = pu.read_values_from_file("time_" + objective_name + "_GradientDescent_ason_son.plt")
    if a_as:
        a_as_times = pu.read_values_from_file("time_" + objective_name + "_Adam_ason_son.plt")

    # Combine the data into a list of lists based on the boolean parameters
    data_times = []
    labels = []
    colors_times = []

    if gd:
        data_times.append(gd_times)
        labels.append('Gradient Descent')
        colors_times.append('lightblue')
    if a:
        data_times.append(a_times)
        labels.append('Adam')
        colors_times.append('lightgreen')
    if gd_as:
        data_times.append(gd_as_times)
        labels.append('Gradient Descent mit AS')
        colors_times.append('lightcoral')
    if a_as:
        data_times.append(a_as_times)
        labels.append('ADAM mit AS')
        colors_times.append('lightyellow')

    # Create the box plot
    plt.figure(figsize=(10, 6))
    box_times = plt.boxplot(data_times, patch_artist=True, labels=labels, showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

    # Customize box plot
    for patch, color in zip(box_times['boxes'], colors_times):
        patch.set_facecolor(color)

    # Add title and labels
    plt.title("Elapsed Time for the " + objective_name + " Function")
    plt.xlabel('Optimization Method')
    plt.ylabel('Time (seconds)')
    plt.grid(True)
    plt.annotate('Number of test cases: ' + str(number_test_cases), xy=(0, 1), xycoords='axes fraction',
                 xytext=(10, -10), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))
    # Show the plot
    plt.show()

############################################################################################################
def as_boxplot_iterations(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Read the iteration values from the files based on the boolean parameters
    if gd:
        gd_iterations = pu.read_values_from_file("iterations_" + objective_name + "_GradientDescent_asoff_son.plt")
    if a:
        a_iterations = pu.read_values_from_file("iterations_" + objective_name + "_Adam_asoff_son.plt")
    if gd_as:
        gd_as_iterations = pu.read_values_from_file("iterations_" + objective_name + "_GradientDescent_ason_son.plt")
    if a_as:
        a_as_iterations = pu.read_values_from_file("iterations_" + objective_name + "_Adam_ason_son.plt")

    # Combine the data into a list of lists based on the boolean parameters
    data_iterations = []
    labels = []
    colors_iterations = []

    if gd:
        data_iterations.append(gd_iterations)
        labels.append('Gradient Descent')
        colors_iterations.append('lightblue')
    if a:
        data_iterations.append(a_iterations)
        labels.append('Adam')
        colors_iterations.append('lightgreen')
    if gd_as:
        data_iterations.append(gd_as_iterations)
        labels.append('Gradient Descent mit AS')
        colors_iterations.append('lightcoral')
    if a_as:
        data_iterations.append(a_as_iterations)
        labels.append('Adam mit AS')
        colors_iterations.append('lightyellow')

    # Create the box plot
    plt.figure(figsize=(10, 6))
    box_iterations = plt.boxplot(data_iterations, patch_artist=True, labels=labels, showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

    # Customize box plot
    for patch, color in zip(box_iterations['boxes'], colors_iterations):
        patch.set_facecolor(color)

    # Add title and labels
    plt.title("Number of Iterations for the " + objective_name + " Function")
    plt.xlabel('Optimization Method')
    plt.ylabel('Number of Iterations')
    plt.grid(True)
    plt.annotate('Number of test cases: ' + str(number_test_cases), xy=(0, 1), xycoords='axes fraction',
                 xytext=(10, -10), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

    # Show the plot
    plt.show()

############################################################################################################
def as_boxplot_final_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Read the final values from the files based on the boolean parameters
    if gd:
        gd_final_values = pu.read_values_from_file("final_value_" + objective_name + "_GradientDescent_asoff_son.plt")
    if a:
        a_final_values = pu.read_values_from_file("final_value_" + objective_name + "_Adam_asoff_son.plt")
    if gd_as:
        gd_as_final_values = pu.read_values_from_file("final_value_" + objective_name + "_GradientDescent_ason_son.plt")
    if a_as:
        a_as_final_values = pu.read_values_from_file("final_value_" + objective_name + "_Adam_ason_son.plt")

    # Combine the data into a list of lists based on the boolean parameters
    data_final_values = []
    labels = []
    colors_final_values = []

    if gd:
        data_final_values.append(gd_final_values)
        labels.append('Gradient Descent')
        colors_final_values.append('lightblue')
    if a:
        data_final_values.append(a_final_values)
        labels.append('Adam')
        colors_final_values.append('lightgreen')
    if gd_as:
        data_final_values.append(gd_as_final_values)
        labels.append('Gradient Descent mit AS')
        colors_final_values.append('lightcoral')
    if a_as:
        data_final_values.append(a_as_final_values)
        labels.append('Adam mit AS')
        colors_final_values.append('lightyellow')

    # Create the box plot
    plt.figure(figsize=(10, 6))
    box_final_values = plt.boxplot(data_final_values, patch_artist=True, labels=labels, showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

    # Customize box plot
    for patch, color in zip(box_final_values['boxes'], colors_final_values):
        patch.set_facecolor(color)

    # Add title and labels
    plt.title('Found minima for the ' + objective_name + ' Function')
    plt.xlabel('Optimization Method')
    plt.ylabel('Found minima')
    plt.grid(True)
    plt.annotate('Number of test cases: ' + str(number_test_cases), xy=(0, 1), xycoords='axes fraction',
                 xytext=(10, -10), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))
    
    # Add ground truth line
    plt.axhline(y=ground_truth, color='r', linestyle='--', label='Ground Truth')

    # Show the plot
    plt.legend(loc='upper left', bbox_to_anchor=(1, 1))
    plt.show()

############################################################################################################
import matplotlib.pyplot as plt

def as_boxplot_loss_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Read the loss values from the files based on the boolean parameters
    if gd:
        gd_loss_values = pu.read_values_from_file("loss_" + objective_name + "_GradientDescent_asoff_son.plt")
    if a:
        a_loss_values = pu.read_values_from_file("loss_" + objective_name + "_Adam_asoff_son.plt")
    if gd_as:
        gd_as_loss_values = pu.read_values_from_file("loss_" + objective_name + "_GradientDescent_ason_son.plt")
    if a_as:
        a_as_loss_values = pu.read_values_from_file("loss_" + objective_name + "_Adam_ason_son.plt")

    # Combine the data into a list of lists based on the boolean parameters
    data_loss_values = []
    labels = []
    colors_loss_values = []

    if gd:
        data_loss_values.append(gd_loss_values)
        labels.append('Gradient Descent')
        colors_loss_values.append('lightblue')
    if a:
        data_loss_values.append(a_loss_values)
        labels.append('Adam')
        colors_loss_values.append('lightgreen')
    if gd_as:
        data_loss_values.append(gd_as_loss_values)
        labels.append('Gradient Descent mit AS')
        colors_loss_values.append('lightcoral')
    if a_as:
        data_loss_values.append(a_as_loss_values)
        labels.append('Adam mit AS')
        colors_loss_values.append('lightyellow')

    # Create the box plot
    plt.figure(figsize=(10, 6))
    box_loss_values = plt.boxplot(data_loss_values, patch_artist=True, labels=labels, showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

    # Customize box plot
    for patch, color in zip(box_loss_values['boxes'], colors_loss_values):
        patch.set_facecolor(color)

    # Add title and labels
    plt.title('Loss Values for the ' + objective_name + ' Function')
    plt.xlabel('Optimization Method')
    plt.ylabel('Loss Value')
    plt.grid(True)
    plt.annotate('Number of test cases: ' + str(number_test_cases), xy=(0, 1), xycoords='axes fraction',
                 xytext=(10, -10), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

    # Show the plot
    plt.legend()
    plt.show()

############################################################################################################
def as_boxplot_flops_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Read the FLOPs values from the files based on the boolean parameters
    if gd:
        gd_flops_values = pu.read_values_from_file("flops_" + objective_name + "_GradientDescent_asoff_son.plt")
    if a:
        a_flops_values = pu.read_values_from_file("flops_" + objective_name + "_Adam_asoff_son.plt")
    if gd_as:
        gd_as_flops_values = pu.read_values_from_file("flops_" + objective_name + "_GradientDescent_ason_son.plt")
    if a_as:
        a_as_flops_values = pu.read_values_from_file("flops_" + objective_name + "_Adam_ason_son.plt")

    # Combine the data into a list of lists based on the boolean parameters
    data_flops_values = []
    labels = []
    colors_flops_values = []

    if gd:
        data_flops_values.append(gd_flops_values)
        labels.append('Gradient Descent')
        colors_flops_values.append('lightblue')
    if a:
        data_flops_values.append(a_flops_values)
        labels.append('Adam')
        colors_flops_values.append('lightgreen')
    if gd_as:
        data_flops_values.append(gd_as_flops_values)
        labels.append('Gradient Descent mit AS')
        colors_flops_values.append('lightcoral')
    if a_as:
        data_flops_values.append(a_as_flops_values)
        labels.append('Adam mit AS')
        colors_flops_values.append('lightyellow')

    # Create the box plot
    plt.figure(figsize=(10, 6))
    box_flops_values = plt.boxplot(data_flops_values, patch_artist=True, labels=labels, showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

    # Customize box plot
    for patch, color in zip(box_flops_values['boxes'], colors_flops_values):
        patch.set_facecolor(color)

    # Add title and labels
    plt.title('FLOPs for the ' + objective_name + ' Function')
    plt.xlabel('Optimization Method')
    plt.ylabel('FLOPs')
    plt.grid(True)
    plt.annotate('Number of test cases: ' + str(number_test_cases), xy=(0, 1), xycoords='axes fraction',
                 xytext=(10, -10), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

    # Add ground truth line
    plt.axhline(y=ground_truth, color='r', linestyle='--', label='Ground Truth')

    # Show the plot
    plt.legend()
    plt.show()

############################################################################################################
def as_heatmap(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, gd_as=True, a_as=True):
    # Heatmap for the averages

    # Define the file names and corresponding metric names
    file_names = {
        'Average Time': 'average_times_' + objective_name + '.plt',
        'Average Iterations': 'average_iterations_' + objective_name + '.plt',
        'Average Loss': 'average_losses_' + objective_name + '.plt'
        #'Average Flops': 'average_flops_' + objective_name + '.plt'
    }

    # Define the optimizers based on the boolean parameters
    optimizers = []
    if gd:
        optimizers.append('GradientDescent')
    if a:
        optimizers.append('Adam')
    if gd_as:
        optimizers.append('GradientDescentAS')
    if a_as:
        optimizers.append('AdamAS')

    # Initialize a dictionary to store the data
    data = {'Optimizer': optimizers}

    # Read the data from each file and add it to the dictionary
    for metric, file_name in file_names.items():
        try:
            with open(file_name, 'r') as file:
                values = [float(line.strip()) for line in file.readlines()]
                if len(values) != len(optimizers):
                    print(f"Warning: Number of values in {file_name} does not match number of optimizers.")
                data[metric] = values
        except FileNotFoundError:
            print(f"File not found: {file_name}")
            return

    # Convert the dictionary to a DataFrame
    df = pd.DataFrame(data)

    # Set the Optimizer column as the index
    df.set_index('Optimizer', inplace=True)

    # Custom annotation function
    def annotate_heatmap(data, ax, fmt=".2f", fmt_no_decimal=".0f", **textkw):
        """
        Annotate a heatmap with different formats for different columns.
        Now it works on the respective axes.
        """
        for i in range(data.shape[0]):
            for j in range(data.shape[1]):
                if data.columns[j] in ['Average Iterations']: #'Average Flops',
                    ax.text(j + 0.5, i + 0.5, format(data.iloc[i, j], fmt_no_decimal), ha="center", va="center", **textkw)
                else:
                    ax.text(j + 0.5, i + 0.5, format(data.iloc[i, j], fmt), ha="center", va="center", **textkw)

    # Create the heat map with separate color scales for each column
    fig, axes = plt.subplots(1, len(df.columns), figsize=(20, 8), sharey=True)

    for ax, (metric, values) in zip(axes, df.items()):
        sns.heatmap(df[[metric]], annot=False, cmap='coolwarm', cbar_kws={'format': '%.2f'}, ax=ax, vmin=values.min(), vmax=values.max())
        ax.set_title(metric)
        ax.set_xlabel('')
        ax.set_ylabel('')

        # Annotate the heat map with custom formatting on the correct axis
        annotate_heatmap(df[[metric]], ax=ax, fmt=".2f", fmt_no_decimal=".0f")

    plt.suptitle('Comparison of Optimizers')
    plt.show()