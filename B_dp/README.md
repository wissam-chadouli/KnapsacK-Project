# Partie B : programmation dynamique pour le sac à dos 0/1

Auteur : BOUGHAMBOUZ Othmane

Deux implémentations de la programmation dynamique, avec reconstruction des objets choisis, et leur comparaison expérimentale sur les benchmarks du cours.

| Version | Principe |
| --- | --- |
| **Top-Down** | Récursion avec mémoïsation : chaque état est calculé une seule fois, à la demande. |
| **Bottom-Up** | Tabulation : la table est remplie ligne par ligne, sans récursion. |

## Contenu du dossier

| Fichier | Rôle |
| --- | --- |
| `dp_donnees.h`, `dp_donnees.cpp` | Lecture des fichiers CSV du benchmark. |
| `dp_algos.h`, `dp_algos.cpp` | Top-Down, Bottom-Up, remontée des objets, vérification d'une solution. |
| `dp_main.cpp` | Programme principal : options, boucle sur les instances, écriture des CSV. |
| `lancer_dp.py` | Lance le programme sur toutes les tailles et produit les fichiers de résultats. |
| `graphe_dp.py` | Trace les deux graphes à partir des résultats. |
| `dp_n50.csv`, `dp_n75.csv`, … | Résultats d'une taille : une ligne par instance mesurée (un fichier par taille). |
| `resultats_dp.csv` | Toutes les tailles réunies. |
| `synthese_dp.csv` | Moyennes par taille n. |
| `solutions_dp_n50_a_150.csv` | Solution optimale (valeur, poids, objets) des 4 000 instances de n = 50, 75, 100 et 150. Sert de référence pour vérifier les autres algorithmes. |
| `graphe_dp_temps.png` | Temps moyen Top-Down et Bottom-Up selon n. |
| `graphe_dp_nW.png` | Temps de chaque instance selon la taille de la table (n+1)(W+1). |
| `.gitignore` | Évite de déposer les exécutables. |

## Formulation

* **État :** V(i, c) est la valeur maximale avec les i premiers objets et une capacité c.
* **Cas de base :** V(0, c) = 0.
* **Récurrence :** si wᵢ > c alors V(i, c) = V(i−1, c), sinon V(i, c) = max( V(i−1, c), V(i−1, c−wᵢ) + vᵢ ).
* **Solution :** V(n, W).
* **Remontée :** de i = n à 1, l'objet i est choisi si V(i, c) ≠ V(i−1, c), puis c devient c − wᵢ. Les deux versions utilisent la même règle, donc renvoient les mêmes objets.

Complexité : temps O(nW), espace Θ(nW) (plus une pile de profondeur n pour le Top-Down). C'est **pseudo-polynomial** : le coût dépend de la valeur de W, pas de sa taille en bits.

## Choix d'implémentation

* La table est un seul tableau contigu de `double` de taille (n+1)(W+1), soit 8 octets par case.
* La récursion du Top-Down atteint la profondeur n. Elle s'exécute dans un thread dont la pile est dimensionnée selon n (16 Mo + 256 octets par objet), pour éviter le débordement de pile.
* Avant d'allouer, le programme calcule la taille de la table. Si elle dépasse la limite fixée (`--limit`, 2 048 Mo par défaut), l'instance est marquée `NON_TRAITE_MEMOIRE` : aucun temps n'est inventé.
* Chaque solution est vérifiée : poids ≤ W et somme des profits égale à la valeur annoncée.

## Compilation

Depuis le dossier `B_dp`, avec g++ (Windows MinGW ou Linux) :

```
g++ -O2 -std=c++17 dp_main.cpp dp_donnees.cpp dp_algos.cpp -o dp -pthread
```

Sous Windows avec MinGW, retirer `-pthread` et nommer la sortie `dp.exe` :

```
g++ -O2 -std=c++17 dp_main.cpp dp_donnees.cpp dp_algos.cpp -o dp.exe
```

## Exécution

Les fichiers de données sont `items_nXXXX.csv` (colonnes `instance_id,item_index,weight,profit`) et `instances_nXXXX.csv` (colonnes `instance_id,family,n,replicate,capacity`). Le poids vient avant le profit.

**Toutes les tailles d'un coup** (recommandé), puis les graphes :

```
python lancer_dp.py ../knapsack_dataset_students
python graphe_dp.py
```

Options de `lancer_dp.py` : `--tailles 50 100` (certaines tailles seulement), `--replicat 1` (réplicat mesuré dans chaque famille), `--limite-mo 2048` (limite mémoire de la table), `--timeout 3600` (secondes par taille). Les tailles dont un fichier est absent sont signalées et ignorées.

**Une seule taille**, directement avec le programme :

```
./dp items_n0100.csv instances_n0100.csv --replicate 1 --reps 5 --out res.csv
```

**Une seule instance, avec le détail des objets choisis** (utile pour la démonstration) :

```
./dp items_n0100.csv instances_n0100.csv --id KB005001
```

Options de `dp` : `--id`, `--replicate`, `--reps` (nombre d'exécutions moyennées), `--limit` (Mo), `--out`.

## Colonnes de `resultats_dp.csv`

| Colonne | Signification |
| --- | --- |
| `instance_id`, `family`, `n`, `capacity` | Identification de l'instance. |
| `status` | `OK` ou `NON_TRAITE_MEMOIRE`. |
| `optimal`, `weight` | Valeur optimale et poids utilisé. |
| `td_ms`, `bu_ms` | Temps moyen du Top-Down et du Bottom-Up, en millisecondes (allocation, calcul et remontée). |
| `td_states` | Nombre d'états calculés par le Top-Down. |
| `table_mb` | Taille théorique de la table, en Mo. |
| `same_value`, `same_items`, `valid` | 1 si les deux versions donnent la même valeur, les mêmes objets, et si les solutions sont valides. |
| `selected_items` | Indices (à partir de 1) des objets choisis. |

## Résultats

Mesures effectuées sur le **réplicat 1 de chaque famille** (10 familles), pour n de 50 à 1000, moyenne de 5 exécutions (3 au-delà de n = 250). Voir `synthese_dp.csv`.

| n | Top-Down (ms) | Bottom-Up (ms) | Table moyenne (Mo) |
| --- | --- | --- | --- |
| 50 | 3,1 | 0,49 | 4,5 |
| 100 | 15,4 | 3,7 | 19,2 |
| 250 | 128 | 64,5 | 129 |
| 650 | 831 | 386 | 707 |
| 1000 | 1 792 | 759 | 1 467 |

Constats :

* Les deux versions donnent toujours la même valeur et les mêmes objets (4 000 instances vérifiées pour n ≤ 150, plus l'échantillon mesuré).
* Le Bottom-Up est plus rapide dans la plupart des cas. Le Top-Down gagne quand très peu d'états sont atteignables (familles `multiple_optima` et `greedy_trap`).
* Le temps du Bottom-Up est proportionnel à la taille de la table, environ 4 à 5 ns par case pour les grandes tables.
* La mémoire limite avant le temps : à n = 1000, l'instance KB010901 (W = 472 883) demande 3 611 Mo et dépasse la limite utilisée.

## Limites

* Seul le réplicat 1 de chaque famille est mesuré pour les temps, pas les 1 000 instances de chaque taille.
* Pour les grandes tailles, la table dépasse la mémoire disponible et l'instance est déclarée non traitée. Une réduction de mémoire (deux lignes pour la valeur seule, ou des bits de décision pour la remontée) serait nécessaire.
* Les poids doivent être entiers : ils indexent la table.
* Les temps dépendent de la machine. Les valeurs ci-dessus ont été obtenues sur Linux, Intel Xeon 2,30 GHz, 1 cœur, environ 3 Go de RAM, g++ 13.3 (-O2). Pour comparer avec les parties A et C, relancer `lancer_dp.py` sur la même machine et remplacer ces valeurs.
