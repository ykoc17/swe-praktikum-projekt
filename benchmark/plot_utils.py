import matplotlib.pyplot as plt
import numpy as np
import pandas as pd # type: ignore
import seaborn as sns # type: ignore

# Function to read tuples from a file
def read_tuples_from_file(filename):
    with open(filename, 'r') as file:
        tuples = []
        for line in file:
            line = line.strip()
            if line:
                # Split the line by spaces and convert to float
                x, y = map(float, line.split())
                tuples.append((x, y))
    return tuples

# Function to read time values from a file
def read_values_from_file(filename):
    with open(filename, 'r') as file:
        values = []
        for line in file:
            # Remove any leading/trailing whitespace and parse the time value
            line = line.strip()
            if line:
                # Convert the string representation of the time to a float
                value = float(line)
                values.append(value)
    return values

############################################################################################################
# Time
def boxplot_time(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=True):
    # Read the time values from the files
    if gd:
        gd_times = read_values_from_file("time_" + objective_name + "_GradientDescent.plt")
    if a:
        a_times = read_values_from_file("time_" + objective_name + "_Adam.plt")
    if nm:
        nm_times = read_values_from_file("time_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_times = read_values_from_file("time_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_times = read_values_from_file("time_" + objective_name + "_EigenLM.plt")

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
    if nm:
        data_times.append(nm_times)
        labels.append('Nelder Mead')
        colors_times.append('lightcoral')
    if gs:
        data_times.append(gs_times)
        labels.append('Gradient Sampling')
        colors_times.append('lightyellow')
    if eigenlm:
        data_times.append(eigenlm_times)
        labels.append('EigenLM')
        colors_times.append('lightgrey')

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
def boxplot_iterations(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=False):
    # Read the iteration values from the files based on the boolean parameters
    if gd:
        gd_iterations = read_values_from_file("iterations_" + objective_name + "_GradientDescent.plt")
    if a:
        a_iterations = read_values_from_file("iterations_" + objective_name + "_Adam.plt")
    if nm:
        nm_iterations = read_values_from_file("iterations_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_iterations = read_values_from_file("iterations_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_iterations = read_values_from_file("iterations_" + objective_name + "_EigenLM.plt")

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
    if nm:
        data_iterations.append(nm_iterations)
        labels.append('Nelder Mead')
        colors_iterations.append('lightcoral')
    if gs:
        data_iterations.append(gs_iterations)
        labels.append('Gradient Sampling')
        colors_iterations.append('lightyellow')
    if eigenlm:
        data_iterations.append(eigenlm_iterations)
        labels.append('EigenLM')
        colors_iterations.append('lightgrey')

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
def boxplot_final_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=True):
    # Read the final values from the files based on the boolean parameters
    if gd:
        gd_final_values = read_values_from_file("final_value_" + objective_name + "_GradientDescent.plt")
    if a:
        a_final_values = read_values_from_file("final_value_" + objective_name + "_Adam.plt")
    if nm:
        nm_final_values = read_values_from_file("final_value_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_final_values = read_values_from_file("final_value_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_final_values = read_values_from_file("final_value_" + objective_name + "_EigenLM.plt")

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
    if nm:
        data_final_values.append(nm_final_values)
        labels.append('Nelder Mead')
        colors_final_values.append('lightcoral')
    if gs:
        data_final_values.append(gs_final_values)
        labels.append('Gradient Sampling')
        colors_final_values.append('lightyellow')
    if eigenlm:
        data_final_values.append(eigenlm_final_values)
        labels.append('EigenLM')
        colors_final_values.append('lightgrey')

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
                 xytext=(10, -50), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))
    
    # Add ground truth line
    plt.axhline(y=ground_truth, color='r', linestyle='--', label='Ground Truth')

    # Show the plot
    plt.legend(loc='upper left', bbox_to_anchor=(1, 1))
    plt.show()

############################################################################################################
import matplotlib.pyplot as plt

def boxplot_loss_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=True):
    # Read the loss values from the files based on the boolean parameters
    if gd:
        gd_loss_values = read_values_from_file("loss_" + objective_name + "_GradientDescent.plt")
    if a:
        a_loss_values = read_values_from_file("loss_" + objective_name + "_Adam.plt")
    if nm:
        nm_loss_values = read_values_from_file("loss_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_loss_values = read_values_from_file("loss_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_loss_values = read_values_from_file("loss_" + objective_name + "_EigenLM.plt")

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
    if nm:
        data_loss_values.append(nm_loss_values)
        labels.append('Nelder Mead')
        colors_loss_values.append('lightcoral')
    if gs:
        data_loss_values.append(gs_loss_values)
        labels.append('Gradient Sampling')
        colors_loss_values.append('lightyellow')
    if eigenlm:
        data_loss_values.append(eigenlm_loss_values)
        labels.append('EigenLM')
        colors_loss_values.append('lightgrey')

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
                 xytext=(10, -50), textcoords='offset points', ha='left', va='top',
                 bbox=dict(boxstyle='round,pad=0.5', edgecolor='black', facecolor='white'))

    # Show the plot
    plt.legend()
    plt.show()

############################################################################################################
def boxplot_flops_values(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=True):
    # Read the FLOPs values from the files based on the boolean parameters
    if gd:
        gd_flops_values = read_values_from_file("flops_" + objective_name + "_GradientDescent.plt")
    if a:
        a_flops_values = read_values_from_file("flops_" + objective_name + "_Adam.plt")
    if nm:
        nm_flops_values = read_values_from_file("flops_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_flops_values = read_values_from_file("flops_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_flops_values = read_values_from_file("flops_" + objective_name + "_EigenLM.plt")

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
    if nm:
        data_flops_values.append(nm_flops_values)
        labels.append('Nelder Mead')
        colors_flops_values.append('lightcoral')
    if gs:
        data_flops_values.append(gs_flops_values)
        labels.append('Gradient Sampling')
        colors_flops_values.append('lightyellow')
    if eigenlm:
        data_flops_values.append(eigenlm_flops_values)
        labels.append('EigenLM')
        colors_flops_values.append('lightgrey')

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
def convergence_plot(objective_name, function, ground_truth, number_test_cases, initial_x, gd=True, a=True, nm=True, gs=True, eigenlm=False):
    # Read the steps values from the files based on the boolean parameters
    if gd:
        gd_steps = read_tuples_from_file("steps_" + initial_x + "_" + objective_name + "_GradientDescent.plt")
    if a:
        a_steps = read_tuples_from_file("steps_" + initial_x + "_" + objective_name + "_Adam.plt")
    if nm:
        nm_steps = read_tuples_from_file("steps_" + initial_x + "_" + objective_name + "_NelderMead.plt")
    if gs:
        gs_steps = read_tuples_from_file("steps_" + initial_x + "_" + objective_name + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_steps = read_tuples_from_file("steps_" + initial_x + "_" + objective_name + "_EigenLM.plt")

    # Combine the data into a list of lists based on the boolean parameters
    methods = []
    steps_data = []
    colors = []

    if gd:
        methods.append('Gradient Descent')
        steps_data.append(gd_steps)
        colors.append('blue')
    if a:
        methods.append('Adam')
        steps_data.append(a_steps)
        colors.append('green')
    if nm:
        methods.append('Nelder Mead')
        steps_data.append(nm_steps)
        colors.append('orange')
    if gs:
        methods.append('Gradient Sampling')
        steps_data.append(gs_steps)
        colors.append('purple')
    if eigenlm:
        methods.append('EigenLM')
        steps_data.append(eigenlm_steps)
        colors.append('grey')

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
    y_ref = function(x_ref)
    plt.plot(x_ref, y_ref, linestyle='--', color='black', label=''+ objective_name +' Function')

    # Add ground truth line
    plt.axhline(y=ground_truth, color='red', linestyle='--', label='Ground Truth')

    # Add title and labels
    plt.title('Convergence Plot of the Minimizing Process. Initial x = ' + initial_x)
    plt.xlabel('Iteration')
    plt.ylabel('Objective Function Value')
    plt.grid(True)

    # Add legend
    plt.legend(loc='upper left')

    # Show the plot
    plt.show()

############################################################################################################
def heatmap(objective_name, function, ground_truth, number_test_cases, gd=True, a=True, nm=True, gs=True, eigenlm=True):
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
    if nm:
        optimizers.append('NelderMead')
    if gs:
        optimizers.append('GradientSampling')
    if eigenlm:
        optimizers.append('EigenLM')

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

############################################################################################################
def point_map(objective_name, number_test_cases, max_dim, plot_type, gd=True, a=True, nm=True, gs=True, eigenlm=True):
    # Read the average data from the files based on the boolean parameters
    if gd:
        gd_avg_data = read_values_from_file("ndim_" + objective_name + "_" + plot_type + "_GradientDescent.plt")
    if a:
        a_avg_data = read_values_from_file("ndim_" + objective_name + "_" + plot_type + "_Adam.plt")
    if nm:
        nm_avg_data = read_values_from_file("ndim_" + objective_name + "_" + plot_type + "_NelderMead.plt")
    if gs:
        gs_avg_data = read_values_from_file("ndim_" + objective_name + "_" + plot_type + "_GradientSampling.plt")
    if eigenlm:
        eigenlm_avg_data = read_values_from_file("ndim_" + objective_name + "_" + plot_type + "_EigenLM.plt")

    dimensions = [i for i in range(1, max_dim + 1)]

    plt.figure(figsize=(10, 6))

    # Plot the data based on the boolean parameters
    if gd:
        plt.plot(dimensions, gd_avg_data, marker='o', linestyle='-', color='b', label=f'{objective_name} Average {plot_type} (Gradient Descent)')
    if a:
        plt.plot(dimensions, a_avg_data, marker='o', linestyle='-', color='g', label=f'{objective_name} Average {plot_type} (Adam)')
    if nm:
        plt.plot(dimensions, nm_avg_data, marker='o', linestyle='-', color='r', label=f'{objective_name} Average {plot_type} (Nelder Mead)')
    if gs:
        plt.plot(dimensions, gs_avg_data, marker='o', linestyle='-', color='y', label=f'{objective_name} Average {plot_type} (Gradient Sampling)')
    if eigenlm:
        plt.plot(dimensions, eigenlm_avg_data, marker='o', linestyle='-', color='m', label=f'{objective_name} Average {plot_type} (EigenLM)')

    plt.xlabel('Dimension (n)')
    plt.ylabel('Average ' + plot_type)
    plt.title(f'Average {plot_type} for Different Optimizers')
    plt.legend()
    plt.grid(True)
    plt.show()