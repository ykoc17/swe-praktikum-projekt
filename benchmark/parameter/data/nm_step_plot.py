import matplotlib.pyplot as plt

# Data for alpha
alpha_values = [0.01, 0.1, 0.5, 1.0, 2.0, 5.0, 10.0]
alpha_iterations = [4, 9, 27, 25, 25, 26, 28]
alpha_loss = [15.0251, 14.2556, 1.2, 0.2, 0.0, 0.0, 0.0]

# Data for beta
beta_values = [0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 0.99]
beta_iterations = [21, 16, 19, 22, 25, 33, 45, 71, 146, 1502]
beta_loss = [0.2, 0.0, 0.0, 0.0, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0]

# Data for gamma
gamma_values = [0.1, 0.5, 1.0, 2.0, 5.0, 10.0, 20.0, 30.0, 40.0, 50.0]
gamma_iterations = [34, 33, 34, 25, 25, 26, 28, 32, 33, 32]
gamma_loss = [0.8, 0.8, 0.8, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0]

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

plt.title('Iterations and Loss vs alpha (nm,step)')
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

plt.title('Iterations and Loss vs beta (nm,step)')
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

plt.title('Iterations and Loss vs gamma (nm,step)')
fig.tight_layout()
plt.grid(True)
plt.show()