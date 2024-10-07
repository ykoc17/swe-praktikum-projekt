import matplotlib.pyplot as plt

# Data for beta1
beta1_values = [0.99, 0.9, 0.8, 0.7, 0.6, 0.5]
beta1_iterations = [2537, 347, 258, 230, 224, 219]
beta1_loss = [1.86016, 1.62764, 1.62764, 1.62764, 1.62764, 1.62764]

# Data for beta2
beta2_values = [0.9999, 0.999, 0.99, 0.98, 0.95, 0.9]
beta2_iterations = [350, 347, 351, 353, 164850, 148595]
beta2_loss = [1.62764, 1.62764, 1.62764, 1.62764, 1.62764, 1.62764]

# Data for eta
eta_values = [0.01, 0.05, 0.1, 0.2, 0.5, 0.9, 0.99, 0.999]
eta_iterations = [1931, 498, 347, 291, 291, 284, 272, 283]
eta_loss = [1.62764, 1.62764, 1.62764, 1.62764, 1.62764, 1.86016, 1.86016, 1.86016]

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

plt.title('Iterations and Loss vs beta1 (Adam,step)')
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

plt.title('Iterations and Loss vs beta2 (Adam,step)')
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

plt.title('Iterations and Loss vs eta (Adam,step)')
fig.tight_layout()
plt.grid(True)
plt.show()
