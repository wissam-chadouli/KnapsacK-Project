import pandas as pd
import matplotlib.pyplot as plt

# 1) lecture du fichier (il doit etre envoye dans Colab, meme dossier que ce code)
df = pd.read_csv("resultats_glouton.csv")
print(len(df), "lignes ; familles :", sorted(df["famille"].unique()))

noms = {"valeur_max": "Valeur max d'abord",
        "poids_min": "Poids min d'abord",
        "ratio_max": "Ratio valeur/poids max d'abord"}
ordre = ["valeur_max", "poids_min", "ratio_max"]

# 2) moyenne sur toutes les instances pour chaque n et chaque strategie
agg = (df.groupby(["n", "strategie"])
         .agg(temps_ms=("temps_s", lambda s: s.mean() * 1000),
              ecart_moyen_pct=("ecart_rel", lambda s: s.mean() * 100),
              ecart_max_pct=("ecart_rel", lambda s: s.max() * 100),
              nb_instances=("temps_s", "count"))
         .reset_index())
agg.to_csv("tableau_glouton.csv", index=False)
print(agg.round(4).to_string(index=False))

# 3) graphe 1 : temps en fonction de n (echelles logarithmiques)
plt.figure(figsize=(7, 4.5))
for s in ordre:
    d = agg[agg.strategie == s].sort_values("n")
    plt.plot(d["n"], d["temps_ms"], marker="o", label=noms[s])
plt.xscale("log"); plt.yscale("log")
plt.xlabel("Nombre d'objets n"); plt.ylabel("Temps moyen d'execution (ms)")
plt.title("Knapsack fractionnaire : temps des 3 strategies")
plt.grid(True, which="both", alpha=0.3); plt.legend()
plt.tight_layout(); plt.savefig("graphe_temps_glouton.png", dpi=200)
plt.show()

# 4) graphe 2 : perte de valeur par rapport a la strategie ratio
plt.figure(figsize=(7, 4.5))
for s in ["valeur_max", "poids_min"]:
    d = agg[agg.strategie == s].sort_values("n")
    plt.plot(d["n"], d["ecart_moyen_pct"], marker="o", label=noms[s])
plt.xscale("log")
plt.xlabel("Nombre d'objets n"); plt.ylabel("Ecart moyen a la valeur optimale (%)")
plt.title("Perte de valeur par rapport a la strategie ratio")
plt.grid(True, which="both", alpha=0.3); plt.legend()
plt.tight_layout(); plt.savefig("graphe_ecart_glouton.png", dpi=200)
plt.show()