#include "glouton.h"

#include <algorithm>

// Trois criteres de tri. En cas d'egalite on departage par l'indice,
// pour que le resultat soit toujours le meme (deterministe).
static bool parValeur(const Item& a, const Item& b) {
    if (a.valeur != b.valeur) return a.valeur > b.valeur;   // decroissant
    return a.index < b.index;
}
static bool parPoids(const Item& a, const Item& b) {
    if (a.poids != b.poids) return a.poids < b.poids;       // croissant
    return a.index < b.index;
}
static bool parRatio(const Item& a, const Item& b) {
    if (a.ratio != b.ratio) return a.ratio > b.ratio;       // decroissant
    return a.index < b.index;
}

const char* nomStrategie(Strategie s) {
    switch (s) {
        case VALEUR_MAX: return "valeur_max";
        case POIDS_MIN:  return "poids_min";
        default:         return "ratio_max";
    }
}

ResultatGlouton glouton(const std::vector<Item>& items, double W, Strategie s) {
    // 1) copie + tri selon la strategie : O(n log n)
    std::vector<Item> t(items);
    switch (s) {
        case VALEUR_MAX: std::sort(t.begin(), t.end(), parValeur); break;
        case POIDS_MIN:  std::sort(t.begin(), t.end(), parPoids);  break;
        default:         std::sort(t.begin(), t.end(), parRatio);  break;
    }

    // 2) remplissage dans cet ordre : O(n)
    ResultatGlouton r;
    r.valeur = 0.0;
    r.poidsPris = 0.0;
    double reste = W;
    for (size_t i = 0; i < t.size(); ++i) {
        Prise p;
        p.index = t[i].index;
        if (t[i].poids <= reste) {            // l'objet rentre en entier
            p.fraction = 1.0;
            r.prises.push_back(p);
            reste       -= t[i].poids;
            r.poidsPris += t[i].poids;
            r.valeur    += t[i].valeur;
        } else {                              // on en prend une fraction et le sac est plein
            double f = reste / t[i].poids;
            if (f > 0.0) {
                p.fraction = f;
                r.prises.push_back(p);
                r.poidsPris += f * t[i].poids;
                r.valeur    += f * t[i].valeur;
            }
            break;
        }
    }
    return r;
}
