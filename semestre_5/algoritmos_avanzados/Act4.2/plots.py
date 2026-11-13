# Actividad 4.2 - Poligonos convexos aplicando geometria computacional
# (TC2038 Lab 4.3 - Part 4: plots)
# Lee results.csv (salida de ./bench) y genera las dos graficas log-log del reporte:
#   plot_h_vs_n.png    (a) tamano de la envolvente h contra n, una serie por distribucion
#   plot_time_vs_n.png (b) tiempo contra n por algoritmo, un panel por distribucion
# Tambien imprime la pendiente de log h contra log n de cada distribucion.
# Uso: python3 plots.py  (en la carpeta donde esta results.csv)
# Autores: Diego Martin Lizarraga Sanchez - A01647334
#          Victor Andre Velazquez Salcido - A01647326
# Fecha: 13/11/2026

import csv
import math

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

DISTRIBUTIONS = ["square", "disk", "parabola"]
DISTRIBUTION_COLORS = {"square": "#2a78d6", "disk": "#eb6834", "parabola": "#1baf7a"}
ALGORITHMS = [
    ("graham", "Our Graham scan", "#2a78d6", "-", "o"),
    ("jarvis", "Our Jarvis march", "#eb6834", "-", "s"),
    ("cgal_convex_hull_2", "CGAL convex_hull_2", "#1baf7a", "--", "^"),
    ("cgal_graham_andrew", "CGAL ch_graham_andrew", "#eda100", "--", "D"),
    ("cgal_jarvis", "CGAL ch_jarvis", "#e87ba4", "--", "v"),
]
TEXT_COLOR = "#2b2b2b"
GRID_COLOR = "#e4e2dc"


# Lee el CSV del benchmark.
# Recibe: path, la ruta del archivo
# Regresa: lista de diccionarios con dist, n, h, algo y ms
# Complejidad: O(renglones)
def readResults(path):
    rows = []
    with open(path, newline="") as csvFile:
        for row in csv.DictReader(csvFile):
            rows.append({"dist": row["dist"], "n": int(row["n"]), "h": int(row["h"]),
                         "algo": row["algo"], "ms": float(row["ms"])})
    return rows


# Pendiente de la recta de minimos cuadrados de log y contra log x.
# Recibe: xs y ys, los valores (positivos)
# Regresa: la pendiente
# Complejidad: O(len(xs))
def logLogSlope(xs, ys):
    lx = [math.log10(x) for x in xs]
    ly = [math.log10(y) for y in ys]
    meanX = sum(lx) / len(lx)
    meanY = sum(ly) / len(ly)
    numerator = sum((a - meanX) * (b - meanY) for a, b in zip(lx, ly))
    denominator = sum((a - meanX) ** 2 for a in lx)
    return numerator / denominator


# Ejes con estilo discreto: rejilla tenue, sin borde arriba ni a la derecha.
# Recibe: axis, el eje de matplotlib
# Regresa: nada
# Complejidad: O(1)
def styleAxis(axis):
    axis.set_xscale("log")
    axis.set_yscale("log")
    axis.grid(True, which="major", color=GRID_COLOR, linewidth=0.8)
    axis.set_axisbelow(True)
    for side in ("top", "right"):
        axis.spines[side].set_visible(False)
    for side in ("left", "bottom"):
        axis.spines[side].set_color("#9a9890")
    axis.tick_params(colors=TEXT_COLOR, labelsize=9)


# Grafica (a): h contra n para cada distribucion, con la pendiente ajustada en la leyenda.
# Recibe: rows, los renglones del CSV
# Regresa: nada (guarda plot_h_vs_n.png)
# Complejidad: O(renglones)
def plotHullSize(rows):
    figure, axis = plt.subplots(figsize=(6.4, 4.2), dpi=200)
    for dist in DISTRIBUTIONS:
        points = sorted({(r["n"], r["h"]) for r in rows if r["dist"] == dist and r["algo"] == "graham"})
        ns = [p[0] for p in points]
        hs = [p[1] for p in points]
        slope = logLogSlope(ns, hs)
        print(f"{dist}: slope of log h vs log n = {slope:.3f}")
        axis.plot(ns, hs, color=DISTRIBUTION_COLORS[dist], linewidth=2, marker="o", markersize=5,
                  markeredgecolor="white", markeredgewidth=1.0, label=f"{dist} (fitted slope {slope:.2f})")
    styleAxis(axis)
    axis.set_xlabel("n (number of points)", color=TEXT_COLOR)
    axis.set_ylabel("h (hull vertices)", color=TEXT_COLOR)
    axis.set_title("(a) Hull size h vs. n", color=TEXT_COLOR, loc="left", fontsize=11)
    axis.legend(frameon=False, fontsize=9, labelcolor=TEXT_COLOR)
    figure.tight_layout()
    figure.savefig("plot_h_vs_n.png")


# Grafica (b): tiempo contra n por algoritmo, un panel por distribucion (misma escala en y).
# Recibe: rows, los renglones del CSV
# Regresa: nada (guarda plot_time_vs_n.png)
# Complejidad: O(renglones)
def plotTimes(rows):
    figure, axes = plt.subplots(1, 3, figsize=(12, 4.2), dpi=200, sharey=True)
    for axis, dist in zip(axes, DISTRIBUTIONS):
        for algo, label, color, style, marker in ALGORITHMS:
            points = sorted((r["n"], r["ms"]) for r in rows if r["dist"] == dist and r["algo"] == algo)
            axis.plot([p[0] for p in points], [p[1] for p in points], color=color, linestyle=style,
                      linewidth=2, marker=marker, markersize=5, markeredgecolor="white",
                      markeredgewidth=1.0, label=label)
        styleAxis(axis)
        axis.set_title(f"{dist}", color=TEXT_COLOR, loc="left", fontsize=11)
        axis.set_xlabel("n (number of points)", color=TEXT_COLOR)
    axes[0].set_ylabel("time (ms)", color=TEXT_COLOR)
    handles, labels = axes[0].get_legend_handles_labels()
    figure.suptitle("(b) Running time vs. n (Release build)", color=TEXT_COLOR, x=0.01, y=0.985,
                    ha="left", fontsize=11)
    figure.legend(handles, labels, loc="upper center", bbox_to_anchor=(0.5, 0.92), ncol=5,
                  frameon=False, fontsize=9, labelcolor=TEXT_COLOR)
    figure.tight_layout(rect=(0, 0, 1, 0.84))
    figure.savefig("plot_time_vs_n.png")


rows = readResults("results.csv")
plotHullSize(rows)
plotTimes(rows)
