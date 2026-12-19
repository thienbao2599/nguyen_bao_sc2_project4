import numpy as np
import matplotlib.pyplot as plt

# Read simulation results
data1 = np.loadtxt("run/density01.dat")
data2 = np.loadtxt("run/density02.dat")
data3 = np.loadtxt("run/density05.dat")
data4 = np.loadtxt("run/density10.dat")

# Create two plots
plt.figure(figsize=(12, 5))

# Sick fraction
plt.subplot(1, 2, 1)

plt.plot(data1[:, 0], data1[:, 2]/90, label="Density = 0.1")
plt.plot(data2[:, 0], data2[:, 2]/180, label="Density = 0.2")
plt.plot(data3[:, 0], data3[:, 2]/450, label="Density = 0.5")
plt.plot(data4[:, 0], data4[:, 2]/900, label="Density = 1.0")

plt.xlabel("Time step")
plt.ylabel("Fraction of sick walkers")
plt.title("Effect of density on sickness")
plt.legend()
plt.grid()

# Immune fraction
plt.subplot(1, 2, 2)

plt.plot(data1[:, 0], data1[:, 3]/90, label="Density = 0.1")
plt.plot(data2[:, 0], data2[:, 3]/180, label="Density = 0.2")
plt.plot(data3[:, 0], data3[:, 3]/450, label="Density = 0.5")
plt.plot(data4[:, 0], data4[:, 3]/900, label="Density = 1.0")

plt.xlabel("Time step")
plt.ylabel("Fraction of immune walkers")
plt.title("Effect of density on immunity")
plt.legend()
plt.grid()

plt.tight_layout()
plt.savefig("run/density.png", dpi=300)
plt.close()


# Read infection probability results
data1 = np.loadtxt("run/pc001.dat")
data2 = np.loadtxt("run/pc005.dat")
data3 = np.loadtxt("run/pc010.dat")
data4 = np.loadtxt("run/pc030.dat")
data5 = np.loadtxt("run/pc050.dat")

plt.figure(figsize=(12, 5))

# Sick walkers
plt.subplot(1, 2, 1)

plt.plot(data1[:, 0], data1[:, 2], label="pc = 0.01")
plt.plot(data2[:, 0], data2[:, 2], label="pc = 0.05")
plt.plot(data3[:, 0], data3[:, 2], label="pc = 0.10")
plt.plot(data4[:, 0], data4[:, 2], label="pc = 0.30")
plt.plot(data5[:, 0], data5[:, 2], label="pc = 0.50")

plt.xlabel("Time step")
plt.ylabel("Number of sick walkers")
plt.title("Effect of infection probability on sickness")
plt.legend()
plt.grid()

# Immune walkers
plt.subplot(1, 2, 2)

plt.plot(data1[:, 0], data1[:, 3], label="pc = 0.01")
plt.plot(data2[:, 0], data2[:, 3], label="pc = 0.05")
plt.plot(data3[:, 0], data3[:, 3], label="pc = 0.10")
plt.plot(data4[:, 0], data4[:, 3], label="pc = 0.30")
plt.plot(data5[:, 0], data5[:, 3], label="pc = 0.50")

plt.xlabel("Time step")
plt.ylabel("Number of immune walkers")
plt.title("Effect of infection probability on immunity")
plt.legend()
plt.grid()

plt.tight_layout()
plt.savefig("run/infection.png", dpi=300)
plt.close()

# Read vaccination results
data1 = np.loadtxt("run/vac00.dat")
data2 = np.loadtxt("run/vac20.dat")
data3 = np.loadtxt("run/vac40.dat")
data4 = np.loadtxt("run/vac60.dat")
data5 = np.loadtxt("run/vac80.dat")
data6 = np.loadtxt("run/vac90.dat")

plt.figure(figsize=(12, 5))

# Sick walkers
plt.subplot(1, 2, 1)

plt.plot(data1[:, 0], data1[:, 2], label="0%")
plt.plot(data2[:, 0], data2[:, 2], label="20%")
plt.plot(data3[:, 0], data3[:, 2], label="40%")
plt.plot(data4[:, 0], data4[:, 2], label="60%")
plt.plot(data5[:, 0], data5[:, 2], label="80%")
plt.plot(data6[:, 0], data6[:, 2], label="90%")

plt.xlabel("Time step")
plt.ylabel("Number of sick walkers")
plt.title("Effect of vaccination on sickness")
plt.legend(title="Vaccination")
plt.grid()

# Immune walkers
plt.subplot(1, 2, 2)

plt.plot(data1[:, 0], data1[:, 3], label="0%")
plt.plot(data2[:, 0], data2[:, 3], label="20%")
plt.plot(data3[:, 0], data3[:, 3], label="40%")
plt.plot(data4[:, 0], data4[:, 3], label="60%")
plt.plot(data5[:, 0], data5[:, 3], label="80%")
plt.plot(data6[:, 0], data6[:, 3], label="90%")

plt.xlabel("Time step")
plt.ylabel("Number of immune walkers")
plt.title("Effect of vaccination on immunity")
plt.legend(title="Vaccination")
plt.grid()

plt.tight_layout()
plt.savefig("run/vaccination.png", dpi=300)
plt.close()


# Visualize grid configuration
data = np.loadtxt("run/grid.dat")

x = data[:, 0]
y = data[:, 1]
status = data[:, 2]

plt.figure(figsize=(7, 7))

plt.scatter(x[status == 1], y[status == 1], color="green", label="Healthy")
plt.scatter(x[status == 2], y[status == 2], color="red", label="Sick")
plt.scatter(x[status == 3], y[status == 3], color="blue", label="Immune")

plt.xlabel("x")
plt.ylabel("y")
plt.title("Grid configuration at timestep 50")
plt.xlim(-0.5, 29.5)
plt.ylim(-0.5, 29.5)
plt.legend()
plt.grid()

plt.savefig("run/grid.png", dpi=300)
plt.close()
