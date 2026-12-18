// dp_main.cpp : programme principal (options, boucle sur les instances, CSV)
//
// Compilation :  g++ -O2 -std=c++17 dp_main.cpp dp_donnees.cpp dp_algos.cpp -o dp -pthread   (Linux / macOS)
//                g++ -O2 -std=c++17 dp_main.cpp dp_donnees.cpp dp_algos.cpp -o dp.exe        (Windows, MinGW)
// Utilisation :  ./dp items.csv instances.csv [options]
//   --id KB005001     une seule instance, avec affichage des objets choisis
//   --replicate 1     seulement le réplicat donné de chaque famille
//   --reps 5          nombre d'exécutions moyennées
//   --limit 2048      limite mémoire de la table, en Mo
//   --out res.csv     fichier des résultats (mode lot)
//
// items.csv     : instance_id,item_index,weight,profit
// instances.csv : instance_id,family,n,replicate,capacity

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

#include "dp_algos.h"
#include "dp_donnees.h"

static std::string join(const std::vector<int>& v) {
    std::string s;
    for (int i : v) s += (s.empty() ? "" : " ") + std::to_string(i);
    return s;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage : " << argv[0] << " items.csv instances.csv "
                     "[--id ID] [--replicate R] [--reps K] [--limit Mo] [--out res.csv]\n";
        return 1;
    }
    try {
        std::string onlyId, out = "resultats_dp.csv";
        int replicate = 0, reps = 5;
        double limitMB = 2048;
        for (int a = 3; a + 1 < argc; a += 2) {
            const std::string k = argv[a], v = argv[a + 1];
            if (k == "--id") onlyId = v;
            else if (k == "--replicate") replicate = std::stoi(v);
            else if (k == "--reps") reps = std::max(1, std::stoi(v));
            else if (k == "--limit") limitMB = std::stod(v);
            else if (k == "--out") out = v;
            else throw std::runtime_error("option inconnue : " + k);
        }

        const std::vector<Instance> all = readBenchmark(argv[1], argv[2]);
        std::ofstream csv;
        if (onlyId.empty()) {
            csv.open(out);
            if (!csv) throw std::runtime_error("impossible d'écrire " + out);
            csv << "instance_id,family,n,capacity,status,optimal,weight,td_ms,bu_ms,"
                   "td_states,table_mb,same_value,same_items,valid,selected_items\n";
        }
        int done = 0, skipped = 0, failures = 0;

        for (const Instance& ins : all) {
            if (!onlyId.empty() && ins.id != onlyId) continue;
            if (replicate && ins.replicate != replicate) continue;
            const size_t n = ins.items.size();
            const double needMB = (n + 1.0) * (ins.W + 1.0) * sizeof(double) / (1 << 20);

            Result td, bu;
            bool ran = needMB <= limitMB;
            if (ran) {
                try {
                    td = average(topDown, ins, reps);
                    bu = average(bottomUp, ins, reps);
                } catch (const std::bad_alloc&) { ran = false; }
            }
            if (!ran) {
                ++skipped;
                if (csv.is_open()) csv << ins.id << ',' << ins.family << ',' << n << ',' << ins.W
                             << ",NON_TRAITE_MEMOIRE,,,,,," << needMB << ",,,,\n";
                else std::printf("%s NON TRAITÉ : table de %.0f Mo\n", ins.id.c_str(), needMB);
                continue;
            }

            long long weight = 0;
            for (int i : bu.chosen) weight += ins.items[i - 1].weight;
            const bool sameValue = td.best == bu.best, sameItems = td.chosen == bu.chosen;
            const bool ok = valid(ins, td) && valid(ins, bu);
            ++done;
            if (!sameValue || !ok) ++failures;

            if (csv.is_open()) {
                csv << ins.id << ',' << ins.family << ',' << n << ',' << ins.W << ",OK,"
                    << static_cast<long long>(bu.best) << ',' << weight << ','
                    << td.ms << ',' << bu.ms << ',' << td.states << ',' << needMB << ','
                    << sameValue << ',' << sameItems << ',' << ok << ',' << join(bu.chosen) << '\n';
            } else {
                std::printf("%s (%s) n=%zu W=%lld\n", ins.id.c_str(), ins.family.c_str(), n, ins.W);
                std::printf("valeur optimale : %.10g   poids : %lld\n", bu.best, weight);
                std::printf("Top-Down  : %.3f ms\nBottom-Up : %.3f ms\n", td.ms, bu.ms);
                std::printf("mêmes valeurs : %s | solutions valides : %s\n",
                            sameValue ? "oui" : "NON", ok ? "oui" : "NON");
                std::printf("objet  poids  valeur\n");
                for (int i : bu.chosen)
                    std::printf("%5d  %5lld  %6.0f\n", i, ins.items[i - 1].weight, ins.items[i - 1].value);
            }
        }
        std::printf("traitées : %d | non traitées : %d | anomalies : %d\n", done, skipped, failures);
        if (done + skipped == 0) throw std::runtime_error("aucune instance ne correspond");
        return failures ? 3 : 0;
    } catch (const std::exception& e) {
        std::cerr << "erreur : " << e.what() << "\n";
        return 1;
    }
}
