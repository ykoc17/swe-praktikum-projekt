import matplotlib.pyplot as plt

f = open("output.txt", "r")
outputs = f.read().split()

numvalues = len(outputs)
outputs = [float(o) for o in outputs]


# CONVENTION: first half of the entries are values
ys = outputs[0::2]
# CONVENTION: first half of the entries are derivatives
ys_dx = outputs[1::2]


plt.plot(ys)
plt.plot(ys_dx)
plt.show()