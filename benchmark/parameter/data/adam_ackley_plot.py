import matplotlib.pyplot as plt

# Data for beta1
beta1_values = [0.9, 0.8, 0.7, 0.6, 0.5]
beta1_iterations = [342, 165, 103, 84, 55]
beta1_loss = [9.01458, 10.9205, 10.9884, 9.631, 10.2808]

# Data for beta2
beta2_values = [0.9999, 0.999, 0.99]
beta2_iterations = [341, 342, 343]
beta2_loss = [10.3098, 9.01458, 9.61712]

# Data for eta
eta_values = [0.01, 0.05, 0.1, 0.2, 0.5, 0.9]
eta_iterations = [355, 351, 342, 341, 361, 372]
eta_loss = [10.4593, 10.1033, 9.01458, 9.47952, 10.4456, 11.7953]

# Plot for beta1
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('beta1')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(beta1_values, beta1_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(beta1_values, beta1_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs beta1 (Adam,Ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for beta2
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('beta2')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(beta2_values, beta2_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(beta2_values, beta2_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs beta2 (Adam,Ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for eta
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('eta')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(eta_values, eta_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(eta_values, eta_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs eta (Adam,Ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()
