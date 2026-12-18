#ifndef DONNEES_H
#define DONNEES_H

#include <string>
#include <vector>

// Un objet du sac a dos
struct Item {
    int    index;   // item_index tel qu'il est dans le fichier
    double poids;   // weight
    double valeur;  // profit
    double ratio;   // valeur / poids (calcule au chargement)
};

// Une instance du benchmark (une ligne du fichier instances_nXXXX)
struct Instance {
    std::string id;       // instance_id
    std::string famille;  // family
    int    n;             // nombre d'objets
    int    replicat;      // replicate
    double capacite;      // capacity (= W)
    std::vector<Item> items;
};

// Charge le dossier "<racine>/knapsack_nXXXX/" (ex: n = 10 -> knapsack_n0010).
// Retourne false et remplit 'erreur' si un fichier est introuvable ou mal forme.
bool chargerDossier(const std::string& racine, int n,
                    std::vector<Instance>& instances, std::string& erreur);

#endif
