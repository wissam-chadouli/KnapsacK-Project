#ifndef DONNEES_H
#define DONNEES_H

#include <string>
#include <vector>

// Un objet du sac a dos
struct Item {
    int    index; 
    double poids;  
    double valeur; 
    double ratio;  
};

// Une instance du benchmark (une ligne du fichier instances_nXXXX)
struct Instance {
    std::string id;     
    std::string famille; 
    int    n;         
    int    replicat;   
    double capacite;  
    std::vector<Item> items;
};


// Retourne false et remplit 'erreur' si un fichier est introuvable ou mal forme.
bool chargerDossier(const std::string& racine, int n,
                    std::vector<Instance>& instances, std::string& erreur);

#endif
