# Projet Knapsack : algorithmique avancée et complexité

Étude du problème du sac à dos : 0/1 (recherche exhaustive et programmation dynamique) et fractionnaire (stratégies gloutonnes), avec comparaison expérimentale sur les 15 jeux de données fournis (n de 10 à 10 000, 1 000 instances par taille).

## Membres et contributions
| A | MEGHZOUCHENE Zehwa | Recherche exhaustive : DFS récursif, DFS itératif, BFS itératif |
| B | BOUGHAMBOUZ Othmane | Programmation dynamique : Top-Down, Bottom-Up |
| C | CHADOULI Wissam | Knapsack fractionnaire : 3 stratégies gloutonnes |
| D | AIT ZAI Yasmine | [Comparaison exhaustif / DP, graphes] |

## Organisation du dépôt
| Dossier | Contenu |
| `A_exhaustive/` | Partie A : code (`src/`), résultats (`resultats/`), graphes (`figures/`) |
| `B_dp/` | Partie B |
| `C_glouton/` | Partie C |
| `D_experiences/` | Partie D |


## Partie A : recherche exhaustive (`A_exhaustive/`)

Les trois parcours (section 3.1 du rapport) et leurs résultats (sections 5.1.1 et 5.2.1).

* [DFS récursif, DFS itératif et BFS itératif](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_dfs_bfs.cpp)
* [Programme de mesure](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_main.cpp)
* Résultats : [par taille](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_synthese.csv) et [par instance](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_par_instance.csv)
* Graphes : [temps moyens](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_temps.png) et [taux de réussite](https://github.com/wissam-chadouli/KnapsacK-Project/blob/main/A_exhaustive/exhaustif_reussite.png)

### Compilation et exécution

Placer les données du cours dans le dossier `knapsack_dataset_students`, à côté du dossier `A_exhaustive`. Depuis `A_exhaustive`, avec g++ :

```
g++ -std=c++17 -O2 src/exhaustif_main.cpp src/exhaustif_donnees.cpp src/exhaustif_dfs_bfs.cpp -o exhaustif.exe
./exhaustif.exe ../knapsack_dataset_students 1 10
```

Arguments : dossier des données, délai en millisecondes, taille. Supprimer le dernier argument pour tester les 15 tailles. Les nouveaux essais sont enregistrés dans `resultats_1ms` et les instances terminées sont reprises automatiquement. Les mesures du rapport sont dans `resultats/essais_1ms`.

### Mesures

Linux x86-64, AMD EPYC 9V74, g++ 14.2.0. Le chronométrage comprend les mises à jour des compteurs, hors lecture des CSV et vérification de la solution.

* `elapsed_ms` : durée d'un essai, interruptions comprises.
* `peak_states` : nombre maximal d'appels ou d'états simultanés.
* `estimated_bytes` : estimation partielle du pic des structures (octets), pas la RAM totale.
* `exhaustif_synthese.csv` : moyennes par taille et algorithme. `exhaustif_par_instance.csv` : agrégation des trois répétitions par instance et algorithme.
* Une durée absente signifie qu'aucun essai n'a abouti. Les lignes `TIMEOUT` ne donnent pas de solution. La file du BFS est limitée à 256 Mio.

---

## Partie B : programmation dynamique (`B_dp/`)

Top-Down (récursion avec mémoïsation) et Bottom-Up (tabulation), avec reconstruction des objets choisis. Détails, compilation et résultats : [B_dp/README.md](B_dp/README.md).

* Code : [programme principal](B_dp/dp_main.cpp), [algorithmes](B_dp/dp_algos.cpp), [lecture des données](B_dp/dp_donnees.cpp)
* Lanceur et graphes : [lancer_dp.py](B_dp/lancer_dp.py), [graphe_dp.py](B_dp/graphe_dp.py)
* Résultats : [par instance](B_dp/resultats_dp.csv) et [par taille](B_dp/synthese_dp.csv)
* Graphes : [temps moyens](B_dp/graphe_dp_temps.png) et [temps selon (n+1)(W+1)](B_dp/graphe_dp_nW.png)

## Partie C : knapsack fractionnaire (`C_glouton/`)

Trois stratégies gloutonnes : S1 (valeur décroissante), S2 (poids croissant), S3 (ratio valeur/poids décroissant). Chacune renvoie la valeur totale et les fractions prises.

| Fichier | Rôle |
| `donnees.h`, `donnees.cpp` | Lecture des fichiers CSV |
| `glouton.h`, `glouton.cpp` | Les 3 stratégies |
| `main.cpp` | Traite les 15 000 instances, mesure les temps |
| `graphe.py` | Trace les graphes |
| `resultats_glouton.csv` | Une ligne par instance et par stratégie |
| `solutions_glouton.txt` | Solutions détaillées (n ≤ 30) |
| `tableau_glouton.csv` | Moyennes par n et par stratégie |

Compilation (g++ MinGW 8.1.0, C++11), avec les données dans `C_glouton/data/` :

```
g++ -std=c++11 -O2 -o glouton main.cpp donnees.cpp glouton.cpp
./glouton
```

Le programme teste d'abord l'exemple de capacité 10 (attendu : S1 = 105, S2 = 96, S3 = 105), puis écrit `resultats_glouton.csv` et `solutions_glouton.txt`. Les graphes se produisent avec `python graphe.py`. Temps mesurés avec `std::chrono::steady_clock`, moyenne sur au moins 5 répétitions de 5 ms, hors lecture des fichiers.


## Rapport

Le rapport complet est le PDF à la racine : Rapport Knapsack algo.docx-3.pdf
