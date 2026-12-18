#ifndef GLOUTON_H
#define GLOUTON_H

#include <vector>
#include "donnees.h"

enum Strategie {
    VALEUR_MAX = 0,
    POIDS_MIN  = 1, 
    RATIO_MAX  = 2  
};

// l'objet 'index' est pris a hauteur de 'fraction' (0 < fraction <= 1)
struct Prise {
    int    index;
    double fraction;
};

struct ResultatGlouton {
    double valeur;           
    double poidsPris;        
    std::vector<Prise> prises;  
};

//algorithme glouton selon la strategie 's'.
ResultatGlouton glouton(const std::vector<Item>& items, double W, Strategie s);

const char* nomStrategie(Strategie s);

#endif
