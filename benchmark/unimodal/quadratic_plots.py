import matplotlib.pyplot as plt
import plot_utils as pu
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore

#Quadratic function
def quadratic_function(x):
    return 100 * x ** 2

quadratic_ground_truth = 0.0
quadratic_number_test_cases = 10

############################################################################################################
# Time
# Read the time values from the files
gd_quadratic_times = pu.read_values_from_file("time_Quadratic_GradientDescent.plt")
a_quadratic_times = pu.read_values_from_file("time_Quadratic_Adam.plt")
nm_quadratic_times = pu.read_values_from_file("time_Quadratic_NelderMead.plt")
gs_quadratic_times = pu.read_values_from_file("time_Quadratic_GradientSampling.plt")
eigenlm_quadratic_times = pu.read_values_from_file("time_Quadratic_EigenLM.plt")

# Combine the data into a list of lists
data_times = [
    gd_quadratic_times,
    a_quadratic_times,
    nm_quadratic_times,
    gs_quadratic_times,
    eigenlm_quadratic_times
]

# Create the box plot
plt.figure(figsize=(10, 6))
box_times = plt.boxplot(data_times, patch_artist=True, labels=['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling', 'EigenLM'], showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

# Customize box plot
colors_times = ['lightblue', 'lightgreen', 'lightcoral', 'lightyellow', 'lightgrey']
for patch, color in zip(box_times['boxes'], colors_times):
    patch.set_facecolor(color)

# Add title and labels
plt.title('Elapsed Time for the Quadratic Function')
plt.xlabel('Optimization Method')
plt.ylabel('Time (seconds)')
plt.grid(True)
plt.annotate('Number of test cases: ' + str(quadratic_number_test_cases), xy=(0, 1), xycoords='axes fraction',
             xytext=(10, -10), textcoords='offset points', ha='left', va='top',
             bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))
# Show the plot
plt.show()

############################################################################################################
# Number of Iterations
# Read the iteration values from the files
gd_quadratic_iterations = pu.read_values_from_file("iterations_Quadratic_GradientDescent.plt")
a_quadratic_iterations = pu.read_values_from_file("iterations_Quadratic_Adam.plt")
nm_quadratic_iterations = pu.read_values_from_file("iterations_Quadratic_NelderMead.plt")
gs_quadratic_iterations = pu.read_values_from_file("iterations_Quadratic_GradientSampling.plt")

# Combine the data into a list of lists
data_iterations = [
    gd_quadratic_iterations,
    a_quadratic_iterations,
    nm_quadratic_iterations,
    gs_quadratic_iterations
]

# Create the box plot
plt.figure(figsize=(10, 6))
box_iterations = plt.boxplot(data_iterations, patch_artist=True, labels=['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling'], showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

# Customize box plot
colors_iterations = ['lightblue', 'lightgreen', 'lightcoral', 'lightyellow']
for patch, color in zip(box_iterations['boxes'], colors_iterations):
    patch.set_facecolor(color)

# Add title and labels
plt.title('Number of Iterations for the Quadratic Function')
plt.xlabel('Optimization Method')
plt.ylabel('Number of Iterations')
plt.grid(True)
plt.annotate('Number of test cases: ' + str(quadratic_number_test_cases), xy=(0, 1), xycoords='axes fraction',
             xytext=(10, -10), textcoords='offset points', ha='left', va='top',
             bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

# Show the plot
plt.show()

############################################################################################################
# Final Values
# Read the final values from the files
gd_quadratic_final_values = pu.read_values_from_file("final_value_Quadratic_GradientDescent.plt")
a_quadratic_final_values = pu.read_values_from_file("final_value_Quadratic_Adam.plt")
nm_quadratic_final_values = pu.read_values_from_file("final_value_Quadratic_NelderMead.plt")
gs_quadratic_final_values = pu.read_values_from_file("final_value_Quadratic_GradientSampling.plt")
eigenlm_quadratic_final_values = pu.read_values_from_file("final_value_Quadratic_EigenLM.plt")

# Combine the data into a list of lists
data_final_values = [
    gd_quadratic_final_values,
    a_quadratic_final_values,
    nm_quadratic_final_values,
    gs_quadratic_final_values,
    eigenlm_quadratic_final_values
]

# Print the data for debugging
print("Nelder Mead Final Values:", nm_quadratic_final_values)

# Check for outliers or incorrect values
print("Mean of Nelder Mead Final Values:", np.mean(nm_quadratic_final_values))
print("Standard Deviation of Nelder Mead Final Values:", np.std(nm_quadratic_final_values))

# Create the box plot
plt.figure(figsize=(10, 6))
box_final_values = plt.boxplot(data_final_values, patch_artist=True, labels=['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling', 'EigenLM'], showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

# Customize box plot
colors_final_values = ['lightblue', 'lightgreen', 'lightcoral', 'lightyellow', 'lightgrey']
for patch, color in zip(box_final_values['boxes'], colors_final_values):
    patch.set_facecolor(color)

# Add title and labels
plt.title('Found minima for the Quadratic Function')
plt.xlabel('Optimization Method')
plt.ylabel('Found minima')
plt.grid(True)
plt.annotate('Number of test cases: ' + str(quadratic_number_test_cases), xy=(0, 1), xycoords='axes fraction',
             xytext=(10, -10), textcoords='offset points', ha='left', va='top',
             bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

# Add ground truth line
plt.axhline(y=quadratic_ground_truth, color='r', linestyle='--', label='Ground Truth')

# Show the plot
plt.legend()
plt.show()

############################################################################################################
# Loss Values
# Read the loss values from the files
gd_quadratic_loss_values = pu.read_values_from_file("loss_Quadratic_GradientDescent.plt")
a_quadratic_loss_values = pu.read_values_from_file("loss_Quadratic_Adam.plt")
nm_quadratic_loss_values = pu.read_values_from_file("loss_Quadratic_NelderMead.plt")
gs_quadratic_loss_values = pu.read_values_from_file("loss_Quadratic_GradientSampling.plt")
eigenlm_quadratic_loss_values = pu.read_values_from_file("loss_Quadratic_EigenLM.plt")

# Combine the data into a list of lists
data_loss_values = [
    gd_quadratic_loss_values,
    a_quadratic_loss_values,
    nm_quadratic_loss_values,
    gs_quadratic_loss_values,
    eigenlm_quadratic_loss_values
]

# Create the box plot
plt.figure(figsize=(10, 6))
box_loss_values = plt.boxplot(data_loss_values, patch_artist=True, labels=['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling', 'EigenLM'], showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

# Customize box plot
colors_loss_values = ['lightblue', 'lightgreen', 'lightcoral', 'lightyellow', 'lightgrey']
for patch, color in zip(box_loss_values['boxes'], colors_loss_values):
    patch.set_facecolor(color)

# Add title and labels
plt.title('Loss Values for the Quadratic Function')
plt.xlabel('Optimization Method')
plt.ylabel('Loss Value')
plt.grid(True)
plt.annotate('Number of test cases: ' + str(quadratic_number_test_cases), xy=(0, 1), xycoords='axes fraction',
             xytext=(10, -10), textcoords='offset points', ha='left', va='top',
             bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

# Add ground truth line
plt.axhline(y=quadratic_ground_truth, color='r', linestyle='--', label='Ground Truth')

# Show the plot
plt.legend()
plt.show()

############################################################################################################
# FLOPs Values
# Read the FLOPs values from the files
gd_quadratic_flops_values = pu.read_values_from_file("flops_Quadratic_GradientDescent.plt")
a_quadratic_flops_values = pu.read_values_from_file("flops_Quadratic_Adam.plt")
nm_quadratic_flops_values = pu.read_values_from_file("flops_Quadratic_NelderMead.plt")
gs_quadratic_flops_values = pu.read_values_from_file("flops_Quadratic_GradientSampling.plt")
eigenlm_quadratic_flops_values = pu.read_values_from_file("flops_Quadratic_EigenLM.plt")

# Combine the data into a list of lists
data_flops_values = [
    gd_quadratic_flops_values,
    a_quadratic_flops_values,
    nm_quadratic_flops_values,
    gs_quadratic_flops_values,
    eigenlm_quadratic_flops_values
]

# Create the box plot
plt.figure(figsize=(10, 6))
box_flops_values = plt.boxplot(data_flops_values, patch_artist=True, labels=['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling', 'EigenLM'], showmeans=True, meanprops={"marker":"o", "markerfacecolor":"red", "markeredgecolor":"black"})

# Customize box plot
colors_flops_values = ['lightblue', 'lightgreen', 'lightcoral', 'lightyellow', 'lightgrey']
for patch, color in zip(box_flops_values['boxes'], colors_flops_values):
    patch.set_facecolor(color)

# Add title and labels
plt.title('FLOPs for the Quadratic Function')
plt.xlabel('Optimization Method')
plt.ylabel('FLOPs')
plt.grid(True)
plt.annotate('Number of test cases: ' + str(quadratic_number_test_cases), xy=(0, 1), xycoords='axes fraction',
             xytext=(10, -10), textcoords='offset points', ha='left', va='top',
             bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

# Add ground truth line
plt.axhline(y=quadratic_ground_truth, color='r', linestyle='--', label='Ground Truth')

# Show the plot
plt.legend()
plt.show()

############################################################################################################
# Convergence Plot

gs_quadratic_steps = pu.read_tuples_from_file("steps_Quadratic_GradientSampling.plt")
gd_quadratic_steps = pu.read_tuples_from_file("steps_Quadratic_GradientDescent.plt")
a_quadratic_steps = pu.read_tuples_from_file("steps_Quadratic_Adam.plt")
nm_quadratic_steps = pu.read_tuples_from_file("steps_Quadratic_NelderMead.plt")

methods = ['Gradient Descent', 'Adam', 'Nelder Mead', 'Gradient Sampling']
steps_data = [
    gd_quadratic_steps,
    a_quadratic_steps,
    nm_quadratic_steps,
    gs_quadratic_steps
]

colors = ['blue', 'green', 'orange', 'purple']  # Define distinct colors for each method

plt.figure(figsize=(10, 6))
for method, steps, color in zip(methods, steps_data, colors):
    if steps:  # Check if steps is not empty
        # Separate the list of tuples into two lists: x and y
        x, y = zip(*steps)
        plt.plot(x, y, marker='.', linestyle='-', color=color, label=method)
        
        # Add arrows to indicate movement using plt.quiver
        for i in range(len(x) - 1):
            plt.quiver(x[i], y[i], x[i+1] - x[i], y[i+1] - y[i], angles='xy', scale_units='xy', scale=1, color=color, width=0.002)

# Plot the quadratic function as a reference
all_x = [x for steps in steps_data for x, _ in steps]
x_ref = np.linspace(min(all_x), max(all_x), 100)
y_ref = quadratic_function(x_ref)
plt.plot(x_ref, y_ref, linestyle='--', color='red', label='Quadratic Function')

# Add ground truth line
plt.axhline(y=quadratic_ground_truth, color='red', linestyle='--', label='Ground Truth')

# Add title and labels
plt.title('Convergence Plot of the Minimizing Process')
plt.xlabel('Iteration')
plt.ylabel('Objective Function Value')
plt.grid(True)

# Add legend
plt.legend(loc='upper right')

# Show the plot
plt.show()

############################################################################################################
# Heatmap for the averages

# Define the file names and corresponding metric names
file_names = {
    'Average Time': 'average_times_Quadratic.plt',
    'Average Iterations': 'average_iterations_Quadratic.plt',
    'Average Loss': 'average_losses_Quadratic.plt',
    'Average Flops': 'average_flops_Quadratic.plt'
}

# Define the optimizers
optimizers = ['GradientDescent', 'Adam', 'NelderMead', 'GradientSampling', 'EigenLM']

# Initialize a dictionary to store the data
data = {'Optimizer': optimizers}

# Read the data from each file and add it to the dictionary
for metric, file_name in file_names.items():
    with open(file_name, 'r') as file:
        values = [float(line.strip()) for line in file.readlines()]
        data[metric] = values

# Convert the dictionary to a DataFrame
df = pd.DataFrame(data)

# Set the Optimizer column as the index
df.set_index('Optimizer', inplace=True)

# Custom annotation function
def annotate_heatmap(data, fmt=".2f", fmt_no_decimal=".0f", **textkw):
    """
    Annotate a heatmap with different formats for different columns.
    """
    for i in range(data.shape[0]):
        for j in range(data.shape[1]):
            if data.columns[j] in ['Average Flops', 'Average Iterations']:
                plt.text(j + 0.5, i + 0.5, format(data.iloc[i, j], fmt_no_decimal), ha="center", va="center", **textkw)
            else:
                plt.text(j + 0.5, i + 0.5, format(data.iloc[i, j], fmt), ha="center", va="center", **textkw)

# Create the heat map
plt.figure(figsize=(10, 8))
ax = sns.heatmap(df, annot=False, cmap='coolwarm', cbar_kws={'format': '%.2f'})

# Annotate the heat map with custom formatting
annotate_heatmap(df, fmt=".10f", fmt_no_decimal=".0f")

plt.title('Comparison of Optimizers')
plt.show()