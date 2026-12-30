#!/usr/bin/env python3
"""
Genera la grafica comparativa en escala logaritmica entre la lista simplemente
enlazada y el arreglo dinamico contiguo a partir de benchmarks/resultados.csv.
"""

from pathlib import Path
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd


def main() -> None:
    base_dir = Path(__file__).resolve().parent
    csv_path = base_dir / "resultados.csv"
    out_path = base_dir / "benchmark_cache_locality.png"

    df = pd.read_csv(csv_path)

    plt.rcParams.update(
        {
            "font.family": "DejaVu Sans",
            "axes.edgecolor": "#CBD5E1",
            "axes.linewidth": 0.9,
            "grid.color": "#E2E8F0",
            "grid.linestyle": "--",
            "grid.linewidth": 0.7,
        }
    )

    fig, axes = plt.subplots(1, 2, figsize=(13, 5.4), dpi=200)
    fig.patch.set_facecolor("#FFFFFF")

    colors = {
        "linked_list": "#1D4ED8",
        "dynamic_array": "#047857",
    }
    labels = {
        "linked_list": "Lista Simplemente Enlazada (node_t *)",
        "dynamic_array": "Arreglo Dinamico Contiguo (malloc/realloc)",
    }
    markers = {
        "linked_list": "o",
        "dynamic_array": "s",
    }

    # Panel 1: Insercion al inicio (us por operacion)
    ax1 = axes[0]
    ins_df = df[df["operacion"] == "insercion_inicio"]
    for struct_name in ["linked_list", "dynamic_array"]:
        sub = ins_df[ins_df["estructura"] == struct_name].sort_values("n")
        ax1.loglog(
            sub["n"],
            sub["tiempo_us"],
            marker=markers[struct_name],
            linewidth=2.3,
            markersize=7,
            color=colors[struct_name],
            label=labels[struct_name],
        )

    ax1.set_title("Insercion al inicio (latencia por operacion)", fontsize=12, fontweight="bold", color="#0F172A", pad=12)
    ax1.set_xlabel("Numero de elementos (N)", fontsize=10.5, color="#334155")
    ax1.set_ylabel("Tiempo promedio por insercion (us, escala log)", fontsize=10.5, color="#334155")
    ax1.grid(True, which="both", alpha=0.8)
    ax1.legend(frameon=True, facecolor="#F8FAFC", edgecolor="#CBD5E1", fontsize=9)

    max_n = ins_df["n"].max()
    list_ins_max = ins_df[(ins_df["n"] == max_n) & (ins_df["estructura"] == "linked_list")]["tiempo_us"].iloc[0]
    arr_ins_max = ins_df[(ins_df["n"] == max_n) & (ins_df["estructura"] == "dynamic_array")]["tiempo_us"].iloc[0]
    if list_ins_max > 0:
        speedup_ins = arr_ins_max / list_ins_max
        ax1.annotate(
            f"O(1) vs O(n)\n~{speedup_ins:,.0f}x mas rapido en N=10^6",
            xy=(max_n, list_ins_max),
            xytext=(max_n * 0.04, list_ins_max * 12),
            arrowprops={"arrowstyle": "->", "color": "#1D4ED8", "lw": 1.2},
            fontsize=8.8,
            fontweight="bold",
            color="#1E3A8A",
            bbox={"boxstyle": "round,pad=0.35", "facecolor": "#EFF6FF", "edgecolor": "#BFDBFE"},
        )

    # Panel 2: Recorrido secuencial completo (ms)
    ax2 = axes[1]
    trav_df = df[df["operacion"] == "recorrido_secuencial"]
    for struct_name in ["linked_list", "dynamic_array"]:
        sub = trav_df[trav_df["estructura"] == struct_name].sort_values("n")
        ax2.loglog(
            sub["n"],
            sub["tiempo_ms"],
            marker=markers[struct_name],
            linewidth=2.3,
            markersize=7,
            color=colors[struct_name],
            label=labels[struct_name],
        )

    ax2.set_title("Recorrido secuencial completo O(n): Localidad de Cache", fontsize=12, fontweight="bold", color="#0F172A", pad=12)
    ax2.set_xlabel("Numero de elementos (N)", fontsize=10.5, color="#334155")
    ax2.set_ylabel("Tiempo de recorrido completo (ms, escala log)", fontsize=10.5, color="#334155")
    ax2.grid(True, which="both", alpha=0.8)
    ax2.legend(frameon=True, facecolor="#F8FAFC", edgecolor="#CBD5E1", fontsize=9)

    list_trav_max = trav_df[(trav_df["n"] == max_n) & (trav_df["estructura"] == "linked_list")]["tiempo_ms"].iloc[0]
    arr_trav_max = trav_df[(trav_df["n"] == max_n) & (trav_df["estructura"] == "dynamic_array")]["tiempo_ms"].iloc[0]
    if arr_trav_max > 0:
        ratio_trav = list_trav_max / arr_trav_max
        ax2.annotate(
            f"Impacto de cache misses\nLista {ratio_trav:.1f}x mas lenta en N=10^6",
            xy=(max_n, list_trav_max),
            xytext=(max_n * 0.025, list_trav_max * 0.25),
            arrowprops={"arrowstyle": "->", "color": "#047857", "lw": 1.2},
            fontsize=8.8,
            fontweight="bold",
            color="#065F46",
            bbox={"boxstyle": "round,pad=0.35", "facecolor": "#ECFDF5", "edgecolor": "#A7F3D0"},
        )

    fig.suptitle(
        "Benchmark en C (ISO C11, -O2): Lista Simplemente Enlazada vs. Arreglo Dinamico Contiguo",
        fontsize=13.5,
        fontweight="bold",
        color="#0F172A",
        y=0.98,
    )
    plt.tight_layout(rect=[0, 0, 1, 0.93])
    plt.savefig(out_path, dpi=200)
    print(f"Grafica generada en: {out_path}")


if __name__ == "__main__":
    main()
