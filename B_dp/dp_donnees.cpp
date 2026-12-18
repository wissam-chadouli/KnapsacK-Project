// dp_donnees.cpp : lecture des benchmarks
#include "dp_donnees.h"

#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>

// Appelle f(champs) pour chaque ligne après l'en-tête, qui est vérifié.
template <class F>
static void readCsv(const std::string& path, const std::string& header, F f) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("impossible d'ouvrir " + path);
    std::string line, field;
    auto trim = [](std::string& l) { if (!l.empty() && l.back() == '\r') l.pop_back(); };
    std::getline(in, line);
    trim(line);
    if (line != header) throw std::runtime_error(path + " : en-tête attendu " + header);
    while (std::getline(in, line)) {
        trim(line);
        if (line.empty()) continue;
        std::vector<std::string> cols;
        std::stringstream ss(line);
        while (std::getline(ss, field, ',')) cols.push_back(field);
        f(cols);
    }
}

std::vector<Instance> readBenchmark(const std::string& itemsPath,
                                    const std::string& instancesPath) {
    std::vector<Instance> all;
    std::map<std::string, size_t> pos;
    std::vector<size_t> declared;
    readCsv(instancesPath, "instance_id,family,n,replicate,capacity",
            [&](const std::vector<std::string>& c) {
        Instance ins;
        ins.id = c.at(0);
        ins.family = c.at(1);
        ins.replicate = std::stoi(c.at(3));
        ins.W = std::stoll(c.at(4));
        pos[ins.id] = all.size();
        declared.push_back(std::stoul(c.at(2)));
        all.push_back(ins);
    });
    readCsv(itemsPath, "instance_id,item_index,weight,profit",
            [&](const std::vector<std::string>& c) {
        auto it = pos.find(c.at(0));
        if (it == pos.end()) throw std::runtime_error("instance inconnue : " + c.at(0));
        Instance& ins = all[it->second];
        if (std::stoul(c.at(1)) != ins.items.size() + 1)
            throw std::runtime_error("objets non ordonnés : " + ins.id);
        const long long w = std::stoll(c.at(2));      // poids AVANT profit dans le fichier
        const double v = std::stod(c.at(3));
        if (w < 0 || v < 0) throw std::runtime_error("donnée négative : " + ins.id);
        ins.items.push_back({v, w});
    });
    for (size_t k = 0; k < all.size(); ++k)
        if (all[k].items.size() != declared[k])
            throw std::runtime_error("nombre d'objets incorrect : " + all[k].id);
    return all;
}
