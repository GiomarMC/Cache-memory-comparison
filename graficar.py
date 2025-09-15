import pandas as pd
import matplotlib.pyplot as plt

# Leer CSV
data = pd.read_csv("resultados.csv", names=["N", "Bucle1", "Bucle2"])

# Graficar
plt.figure(figsize=(8,5))
plt.plot(data["N"], data["Bucle1"], marker="o", label="Primer par de bucles (i-j)")
plt.plot(data["N"], data["Bucle2"], marker="s", label="Segundo par de bucles (j-i)")

plt.xlabel("Tamaño N de la matriz")
plt.ylabel("Tiempo (segundos)")
plt.title("Comparación de desempeño entre orden de bucles")
plt.legend()
plt.grid(True)
plt.savefig("comparacion.png", dpi=300)
plt.show()
