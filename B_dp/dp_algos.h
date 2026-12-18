// dp_algos.h : sac à dos 0/1 par programmation dynamique
//   V(0, c) = 0
//   V(i, c) = V(i-1, c)                              si w_i > c
//   V(i, c) = max(V(i-1, c), V(i-1, c-w_i) + v_i)    sinon
#pragma once

#include <vector>

#include "dp_donnees.h"

struct Result {
    double best = 0;           // valeur optimale
    std::vector<int> chosen;   // indices des objets choisis (à partir de 1)
    double ms = 0;             // allocation + calcul + remontée
    size_t states = 0;         // états réellement calculés
};

// Tabulation : remplit toute la table ligne par ligne.
Result bottomUp(const Instance& ins);

// Récursion avec mémoïsation, exécutée dans un thread à grande pile
// (la profondeur de récursion atteint n). Lève std::bad_alloc si la
// table ne tient pas en mémoire.
Result topDown(const Instance& ins);

// Exécute f `reps` fois et renvoie le dernier résultat avec le temps moyen.
Result average(Result (*f)(const Instance&), const Instance& ins, int reps);

// Vrai si la solution respecte la capacité et si ses profits donnent la valeur annoncée.
bool valid(const Instance& ins, const Result& r);
