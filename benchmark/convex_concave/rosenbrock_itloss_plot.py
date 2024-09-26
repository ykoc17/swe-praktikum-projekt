import matplotlib.pyplot as plt
import numpy as np

import sys
import os

groundtruth = 0
iteration_number = 100
iteration = np.arange(1,iteration_number+1,1)

loss_adam = np.zeros(iteration_number)
loss_gd = np.zeros(iteration_number)
loss_gs = np.zeros(iteration_number)
loss_nm = np.zeros(iteration_number)

with open('steps_7.110355_15.078101_Rosenbrock_Adam.plt','r') as afile:
    i = 0
    for line in afile:
        temp = line.split()
        loss_adam[i] = float(temp[-1])-groundtruth
        i += 1
        if i >= iteration_number-1:
            break
    for j in range(i,iteration_number,1):
        loss_adam[j] = loss_adam[i-1]
with open('steps_7.110355_15.078101_Rosenbrock_GradientDescent.plt','r') as gdfile:
    i = 0
    for line in gdfile:
        temp = line.split()
        loss_gd[i] = float(temp[-1])-groundtruth
        i += 1
        if i >= iteration_number-1:
            break
    for j in range(i,iteration_number,1):
        loss_gd[j] = loss_gd[i-1]
with open('steps_7.110355_15.078101_Rosenbrock_GradientSampling.plt','r') as gsfile:
    i = 0
    for line in gsfile:
        temp = line.split()
        loss_gs[i] = float(temp[-1])-groundtruth
        i += 1
        if i >= iteration_number-1:
            break
    for j in range(i,iteration_number,1):
        loss_gs[j] = loss_gs[i-1]
with open('steps_7.110355_15.078101_Rosenbrock_NelderMead.plt','r') as nmfile:
    i = 0
    for line in nmfile:
        temp = line.split()
        loss_nm[i] = float(temp[-1])-groundtruth
        i += 1
        if i >= iteration_number-1:
            break
    for j in range(i,iteration_number,1):
        loss_nm[j] = loss_nm[i-1]

plt.plot(iteration, loss_adam, label="loss_adam", color='g', marker='o', linestyle='-')
plt.plot(iteration, loss_gd, label="loss_gd", color='b', marker='o', linestyle='-')
plt.plot(iteration, loss_gs, label="loss_gs", color='y', marker='o', linestyle='-')
plt.plot(iteration, loss_nm, label="loss_nm", color='r', marker='o', linestyle='-')
plt.xlabel('iteration')
plt.ylabel('loss')
plt.title('iteration-loss diagramm for Rosenbrock')
plt.legend()
plt.show()
