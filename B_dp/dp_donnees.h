// dp_donnees.h : lecture des benchmarks (fichiers CSV items et instances)
#pragma once

#include <string>
#include <vector>

struct Item {
    double value;        // profit
    long long weight;    // poids (entier : il indexe la table)
};

struct Instance {
    std::string id, family;
    int replicate = 0;
    long long W = 0;     // capacité
    std::vector<Item> items;
};

// items.csv     : instance_id,item_index,weight,profit   (le poids vient avant le profit)
// instances.csv : instance_id,family,n,replicate,capacity
// Lève std::runtime_error si un fichier est absent ou incohérent.
std::vector<Instance> readBenchmark(const std::string& itemsPath,
                                    const std::string& instancesPath);
