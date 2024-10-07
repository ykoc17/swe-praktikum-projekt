import matplotlib.pyplot as plt

# Data for beta
beta_values = [0.9, 0.8, 0.7, 0.6, 0.5]
beta_iterations = [1327, 1486, 822, 4118, 1161]
beta_loss = [2.38997, 0.95522, 0.294935, 1.62319, 0.225749]

# Data for gamma
gamma_values = [0.9, 0.8, 0.7, 0.6, 0.5, 0.1]
gamma_iterations = [1486, 826, 3870, 1052, 4161, 1750]
gamma_loss = [0.95522, 3.03464, 2.69597, 0.391684, 2.91579, 2.49889]

# Data for theta_r
theta_r_values = [0.6, 0.5, 0.4]
theta_r_iterations = [1486, 3451, 32706]
theta_r_loss = [0.95522, 6.58388, 6.98007]

# Data for theta_v
theta_v_values = [0.8, 0.7, 0.6, 0.5]
theta_v_iterations = [32713, 1030, 1486, 13515]
theta_v_loss = [8.04814, 6.87262, 0.95522, 1.01717]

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

plt.title('Iterations and Loss vs beta (gs,ackley)')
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

plt.title('Iterations and Loss vs gamma (gs,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for theta_r
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('theta_r')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(theta_r_values, theta_r_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(theta_r_values, theta_r_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs theta_r (gs,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()

# Plot for theta_v
fig, ax1 = plt.subplots(figsize=(10, 5))

ax1.set_xlabel('theta_v')
ax1.set_ylabel('Iterations', color='b')
ax1.plot(theta_v_values, theta_v_iterations, marker='o', linestyle='-', color='b', label='Iterations')
ax1.tick_params(axis='y', labelcolor='b')

ax2 = ax1.twinx()
ax2.set_ylabel('Loss', color='r')
ax2.plot(theta_v_values, theta_v_loss, marker='s', linestyle='--', color='r', label='Loss')
ax2.tick_params(axis='y', labelcolor='r')

plt.title('Iterations and Loss vs theta_v (gs,ackley)')
fig.tight_layout()
plt.grid(True)
plt.show()