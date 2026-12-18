# Sac à dos 0/1 — Recherche exhaustive

Ce dossier contient les trois parcours de la section 3.1 et les résultats des sections 5.1.1 et 5.2.1 du rapport du groupe. Il peut être déposé tel quel à la racine du dépôt.

- [DFS récursif, DFS itératif et BFS itératif](src/exhaustif_dfs_bfs.cpp)
- [Programme de mesure](src/exhaustif_main.cpp)
- [Résultats par taille](resultats/exhaustif_synthese.csv) et [par instance](resultats/exhaustif_par_instance.csv)
- [Temps moyens](figures/exhaustif_temps.png) et [taux de réussite](figures/exhaustif_reussite.png)

## Compilation et exécution

Placer les données du cours dans le dossier knapsack_dataset_students à côté de Recherche_exhaustive_01. Depuis Recherche_exhaustive_01, exécuter les commandes suivantes avec g++.

```sh
g++ -std=c++17 -O2 src/exhaustif_main.cpp src/exhaustif_donnees.cpp src/exhaustif_dfs_bfs.cpp -o exhaustif.exe
./exhaustif.exe ../knapsack_dataset_students 1 10
```

Le premier argument indique le dossier des données, le deuxième le délai en millisecondes et le troisième la taille. Supprimer le dernier argument pour tester les 15 tailles. Le programme dispose de son propre main et se compile séparément des autres méthodes.

Les nouveaux essais sont enregistrés dans resultats_1ms et les instances terminées sont reprises automatiquement. Les mesures du rapport restent dans resultats/essais_1ms.

## Mesures

Mesures de recherche exhaustive, Linux x86-64, AMD EPYC 9V74, g++ 14.2.0.
Les mesures dépendent de la machine et de sa charge. Le chronométrage comprend les mises à jour des compteurs, hors lecture des CSV et vérification de la solution.
essais_1ms : essais individuels. elapsed_ms inclut les interruptions. peak_states est le nombre maximal d'appels ou d'états simultanés. estimated_bytes est une estimation partielle du pic des structures (octets), pas la RAM totale. Pour le DFS récursif, on mesure l'écart d'adresse entre les indices de l'appel courant et du premier appel et on ajoute la taille des trois paramètres. Pour le DFS itératif, on compte les éléments de pile. Pour le BFS, on compte les états en file et les capacités de leurs vecteurs. Les capacités des listes de sélection DFS et de la meilleure solution sont prises en compte. Les structures temporaires et les surcoûts d'allocation ne sont pas inclus.
exhaustif_synthese.csv : moyennes par taille et algorithme. exhaustif_par_instance.csv : agrégation des trois répétitions pour chaque couple instance et algorithme. Une durée de résolution absente indique qu'aucun essai n'a abouti. Les lignes TIMEOUT ne donnent pas de solution. La file du BFS a une limite de 256 Mio.
