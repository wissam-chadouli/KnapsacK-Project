#pragma once
#include <vector>
#include "exhaustif_donnees.h"
struct Solution {
    double maxValue, totalWeight;
    std::vector<int> selectedItems; // positions internes, a partir de 0
};
Solution recursiveDFS(const std::vector<Item>&, double);
Solution iterativeDFS(const std::vector<Item>&, double);
Solution iterativeBFS(const std::vector<Item>&, double);
