#!/usr/bin/env python3
"""Trace les graphes de la partie B à partir de resultats_dp.csv et synthese_dp.csv.
   graphe_dp_temps.png : temps moyen selon n (Top-Down / Bottom-Up)
   graphe_dp_nW.png    : temps de chaque instance selon (n+1)(W+1)
Usage : python graphe_dp.py
"""
import csv
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ICI = Path(__file__).resolve().parent

with open(ICI / "synthese_dp.csv", newline="", encoding="utf-8") as f:
    S = [r for r in csv.DictReader(f) if r["td_ms_moyen"]]
n = [int(r["n"]) for r in S]
fig, ax = plt.subplots(figsize=(7, 4.5))
ax.plot(n, [float(r["td_ms_moyen"]) for r in S], "o-", color="gray", label="Top-Down (mémoïsation)")
ax.plot(n, [float(r["bu_ms_moyen"]) for r in S], "o-", color="tab:blue", label="Bottom-Up (tabulation)")
ax.set_xscale("log"); ax.set_yscale("log")
ax.set_xlabel("Nombre d'objets n"); ax.set_ylabel("Temps moyen (ms)")
ax.set_title("Programmation dynamique : temps moyen selon n")
ax.grid(True, which="both", alpha=0.3); ax.legend()
fig.tight_layout(); fig.savefig(ICI / "graphe_dp_temps.png", dpi=150); plt.close(fig)

with open(ICI / "resultats_dp.csv", newline="", encoding="utf-8") as f:
    R = [r for r in csv.DictReader(f) if r["status"] == "OK"]
cells = [(int(r["n"]) + 1) * (int(r["capacity"]) + 1) for r in R]
fig, ax = plt.subplots(figsize=(7, 4.5))
ax.scatter(cells, [float(r["td_ms"]) for r in R], s=14, color="gray", label="Top-Down")
ax.scatter(cells, [float(r["bu_ms"]) for r in R], s=14, color="tab:blue", label="Bottom-Up")
ax.set_xscale("log"); ax.set_yscale("log")
ax.set_xlabel("Taille de la table (n+1)(W+1) cases"); ax.set_ylabel("Temps (ms)")
ax.set_title("Temps selon la taille de la table (une instance par point)")
ax.grid(True, which="both", alpha=0.3); ax.legend()
fig.tight_layout(); fig.savefig(ICI / "graphe_dp_nW.png", dpi=150); plt.close(fig)
print("graphes écrits")
