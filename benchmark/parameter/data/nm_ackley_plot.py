import matplotlib.pyplot as plt

# Data for alpha
alpha_values = [0.01, 0.1, 0.5, 1.0, 2.0, 5.0, 10.0]
alpha_iterations = [20, 13, 57, 55, 78, 69, 71]
alpha_loss = [8.42526, 8.64338, 6.62241, 0.257995, 0.617672, 3.62975, 3.75]

# Data for beta
beta_values = [0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 0.99]
beta_iterations = [56, 64, 45, 47, 55, 67, 97, 162, 333, 3327]
beta_loss = [1.50884, 0.527832, 1.1933, 2.94547e-06, 0.257995, 0.257995, 0.257995, 0.272109, 0.279379, 0.3382]

# Data for gamma
gamma_values = [0.1, 0.5, 1.0, 2.0, 5.0, 10.0, 20.0, 30.0, 40.0, 50.0]
gamma_iterations = [154, 53, 57, 55, 54, 57, 57, 60, 59, 58]
gamma_loss = [1.44812, 1.05417, 2.63681e-06, 0.257995, 2.26036e-06, 0.257994, 0.515987, 0.702249, 0.257995, 0.257995]

# Plot for alpha
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('alpha')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(alpha_values, alpha_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(alpha_values, alpha_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs alpha (nm,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for beta
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('beta')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(beta_values, beta_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(beta_values, beta_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs beta (nm,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for gamma
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('gamma')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(gamma_values, gamma_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(gamma_values, gamma_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs gamma (nm,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()
