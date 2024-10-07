import matplotlib.pyplot as plt

# Data for beta
beta_values = [0.99, 0.9, 0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1]
beta_iterations = [585, 133, 93, 80, 70, 55, 69, 74, 77, 78]
beta_loss = [1.39512, 1.39512, 1.39512, 1.39512, 1.39512, 1.62764, 1.39512, 1.62764, 1.86016, 2.09269]

# Data for gamma
gamma_values = [0.999, 0.99, 0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1]
gamma_iterations = [133, 133, 161, 153, 157, 170, 272, 286, 334, 362]
gamma_loss = [1.39512, 1.39512, 1.39512, 1.39512, 1.62764, 1.62764, 1.39512, 1.62764, 1.62764, 1.39512]

# Data for theta_r
theta_r_values = [0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1]
theta_r_iterations = [128, 133, 134, 133, 135, 133, 134]
theta_r_loss = [1.39512, 1.39512, 1.62764, 1.62764, 1.62764, 1.39512, 1.62764]

# Data for theta_v
theta_v_values = [0.9, 0.8, 0.7, 0.6, 0.5]
theta_v_iterations = [251, 162, 133, 104, 393]
theta_v_loss = [1.62764, 1.39512, 1.39512, 1.62764, 1.39512]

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

plt.title('Iterations and Loss vs beta (gs,step)')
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

plt.title('Iterations and Loss vs gamma (gs,step)')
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

plt.title('Iterations and Loss vs theta_r (gs,step)')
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

plt.title('Iterations and Loss vs theta_v (gs,step)')
fig.tight_layout()
plt.grid(True)
plt.show()
