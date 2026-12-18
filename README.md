# KnapsacK-Project
Étude du problème du sac à dos : 0/1 (recherche exhaustive et programmation dynamique) et fractionnaire (stratégies gloutonnes), avec comparaison expérimentale sur les 15 jeux de données fournis (n de 10 à 10 000, 1 000 instances par taille).

## Membres et contributions
| A | MEGHZOUCHENE Zehwa | Recherche exhaustive : DFS récursif, DFS itératif, BFS |
| B | BOUGHAMBOUZ Othmane | Programmation dynamique : Top-Down (mémoïsation), Bottom-Up (tabulation) |
| C | CHADOULI Wissam | Knapsack fractionnaire : 3 stratégies gloutonnes, expériences et graphes associés |
| D | AIT ZAI Yasmine | [Banc d'essai, comparaison exhaustif / DP et graphes] |

## Organisation du dépôt
| `A_exhaustif/` | Code et résultats de la partie A |
| `B_dp/` | Code et résultats de la partie B |
| `C_glouton/` | Code et résultats de la partie C |

## Partie C : knapsack fractionnaire (`C_glouton/`)

Trois stratégies: S1 (valeur décroissante), S2 (poids croissant), S3 (ratio valeur/poids décroissant).
| `donnees.h`, `donnees.cpp` | Lecture des fichiers CSV (instances et objets) |
| `glouton.h`, `glouton.cpp` | Les 3 stratégies gloutonnes |
| `main.cpp` | Lance les 3 stratégies sur les 15 000 instances, mesure les temps, écrit les résultats |
| `graphe.py` | Trace le graphe à partir de `resultats_glouton.csv` |
| `resultats_glouton.csv` | Une ligne par instance et par stratégie (temps, valeur, écart, etc.) |
| `solutions_glouton.txt` | Solutions détaillées (instances avec n ≤ 30) |
| `tableau_glouton.csv` | Moyennes par n et par stratégie |
| `graphe_temps_glouton.png`| Graphe de temps |


## Rapport

Le rapport complet est le fichier PDF à la racine du dépôt : [nom du fichier].
