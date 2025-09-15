import pandas as pd
import matplotlib.pyplot as plt

def read_and_clean(path, names):
    # Leer CSV sin cabecera, forzar tipos numéricos y descartar filas inválidas
    df = pd.read_csv(path, names=names, header=None)
    # Convertir todas las columnas a numéricas (reemplaza valores inválidos por NaN)
    for col in names:
        df[col] = pd.to_numeric(df[col], errors='coerce')
    df = df.dropna().reset_index(drop=True)
    # Ordenar por N por seguridad
    df = df.sort_values(by=names[0]).reset_index(drop=True)
    return df

def plot_lines(df, xcol, ycols, title, outname):
    x = df[xcol].astype(int)  # x seguro como entero para ticks
    plt.figure(figsize=(9,5))

    markers = ['o', 's', '^', 'd', 'x']
    for idx, col in enumerate(ycols):
        plt.plot(x, df[col], marker=markers[idx % len(markers)],
                 linestyle='-', linewidth=2, markersize=6, label=col)

    plt.xlabel('Tamaño N de la matriz')
    plt.ylabel('Tiempo (segundos)')
    plt.title(title)
    plt.grid(True)
    plt.legend()

    # Si hay muchas etiquetas, mostrar solo un subconjunto para evitar solapamiento
    n = len(x)
    if n > 12:
        step = max(1, n // 10)
        ticks = x.iloc[::step]
        plt.xticks(ticks, rotation=45)
    else:
        plt.xticks(x, rotation=0)

    plt.tight_layout()            # evita que se corten etiquetas
    plt.savefig(outname, dpi=300)
    plt.show()

# --- EJEMPLO de uso: ajusta los nombres de los archivos ---
# Archivo 1: resultados para los dos órdenes de bucles
df1 = read_and_clean("resultados.csv", ["N", "Bucle1", "Bucle2"])
print("Primeros datos (resultados.csv):")
print(df1.head())

# Archivo 2: comparación clásica vs bloques
df2 = read_and_clean("resultados_bloques.csv", ["N", "Clasica", "Bloques"])
print("\nPrimeros datos (resultados_bloques.csv):")
print(df2.head())

plot_lines(df1, "N", ["Bucle1", "Bucle2"],
           "Comparación: orden de bucles (i-j) vs (j-i)",
           "comparacion_bucles.png")

plot_lines(df2, "N", ["Clasica", "Bloques"],
           "Comparación: multiplicación clásica vs por bloques",
           "comparacion_bloques.png")
