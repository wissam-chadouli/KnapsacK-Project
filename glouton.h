#ifndef GLOUTON_H
#define GLOUTON_H

#include <vector>
#include "donnees.h"

enum Strategie {
    VALEUR_MAX = 0,   // strategie 1 : plus grande valeur d'abord
    POIDS_MIN  = 1,   // strategie 2 : plus petit poids d'abord
    RATIO_MAX  = 2    // strategie 3 : meilleur ratio valeur/poids d'abord
};

// Une partie de la solution : l'objet 'index' est pris a hauteur de 'fraction' (0 < fraction <= 1)
struct Prise {
    int    index;
    double fraction;
};

struct ResultatGlouton {
    double valeur;               // valeur totale obtenue
    double poidsPris;            // poids total mis dans le sac
    std::vector<Prise> prises;   // objets choisis avec leur fraction
};

// Knapsack fractionnaire, algorithme glouton selon la strategie 's'.
ResultatGlouton glouton(const std::vector<Item>& items, double W, Strategie s);

const char* nomStrategie(Strategie s);

#endif
