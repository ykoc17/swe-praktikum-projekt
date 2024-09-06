import matplotlib.pyplot as plt

f = open("output.txt", "r")
outputs = f.read().split()
outputs = [float(o) for o in outputs]

plt.plot(outputs)
plt.show()