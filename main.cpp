#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "donnees.h"
#include "glouton.h"

// --------- reglages ---------
static const double DUREE_MIN_MESURE = 0.005;  // on repete l'algo pendant au moins 5 ms
static const int    REPS_MIN = 5, REPS_MAX = 100000;
static const int    N_SOLUTIONS_DETAIL = 30;   // on ecrit le detail des solutions si n <= 30
static const int    LISTE_N[] = { 10, 20, 30, 50, 75, 100, 150, 250, 400,
                                  650, 1000, 1600, 2500, 4000, 10000 };

static volatile double puits = 0.0;   // empeche le compilateur de supprimer les appels mesures

// Temps moyen (en secondes) d'UNE execution de glouton(). Le chargement des fichiers est exclu.
static double mesurer(const std::vector<Item>& items, double W, Strategie s) {
    typedef std::chrono::steady_clock horloge;
    int reps = 0;
    double ecoule = 0.0;
    horloge::time_point t0 = horloge::now();
    do {
        ResultatGlouton r = glouton(items, W, s);
        puits = puits + r.valeur;
        ++reps;
        ecoule = std::chrono::duration<double>(horloge::now() - t0).count();
    } while ((ecoule < DUREE_MIN_MESURE || reps < REPS_MIN) && reps < REPS_MAX);
    return ecoule / reps;
}

// Test sur l'exemple fait a la main : W=10, A(5,10) B(4,40) C(6,30) D(3,50)
// attendu : valeur_max = 105, poids_min = 96, ratio_max = 105
static bool testExemple() {
    std::vector<Item> v;
    double poids[4]  = { 5, 4, 6, 3 };
    double valeur[4] = { 10, 40, 30, 50 };
    for (int i = 0; i < 4; ++i) {
        Item it; it.index = i; it.poids = poids[i]; it.valeur = valeur[i];
        it.ratio = valeur[i] / poids[i];
        v.push_back(it);
    }
    double attendu[3] = { 105, 96, 105 };
    bool ok = true;
    std::printf("=== Test sur l'exemple (W = 10) ===\n");
    for (int s = 0; s < 3; ++s) {
        ResultatGlouton r = glouton(v, 10, (Strategie)s);
        bool bon = std::fabs(r.valeur - attendu[s]) < 1e-9;
        ok = ok && bon;
        std::printf("%-11s valeur = %7.3f (attendu %g) %s | ", nomStrategie((Strategie)s),
                    r.valeur, attendu[s], bon ? "OK" : "ERREUR");
        for (size_t k = 0; k < r.prises.size(); ++k)
            std::printf("objet %d x%.2f  ", r.prises[k].index, r.prises[k].fraction);
        std::printf("\n");
    }
    std::printf("\n");
    return ok;
}

int main(int argc, char** argv) {
    std::string racine = (argc > 1) ? argv[1] : "data";   // dossier qui contient les knapsack_nXXXX

    if (!testExemple()) {
        std::printf("Le test de l'exemple echoue : corriger glouton.cpp avant de continuer.\n");
        return 1;
    }

    FILE* fCsv = std::fopen("resultats_glouton.csv", "w");
    FILE* fSol = std::fopen("solutions_glouton.txt", "w");
    if (!fCsv || !fSol) { std::printf("Impossible de creer les fichiers de sortie.\n"); return 1; }
    std::fprintf(fCsv, "instance_id,famille,n,replicat,capacite,strategie,temps_s,valeur,ecart_rel,nb_objets,poids_pris\n");

    int nbErreurs = 0, nbInstances = 0;
    const int nDossiers = (int)(sizeof(LISTE_N) / sizeof(LISTE_N[0]));
    for (int d = 0; d < nDossiers; ++d) {
        int n = LISTE_N[d];
        std::vector<Instance> instances;
        std::string erreur;
        if (!chargerDossier(racine, n, instances, erreur)) {
            std::printf("[n=%d] ignore : %s\n", n, erreur.c_str());
            continue;
        }
        std::printf("[n=%d] %d instances\n", n, (int)instances.size());

        for (size_t k = 0; k < instances.size(); ++k) {
            const Instance& in = instances[k];
            ResultatGlouton res[3];
            double temps[3];
            for (int s = 0; s < 3; ++s) {
                res[s]   = glouton(in.items, in.capacite, (Strategie)s);
                temps[s] = mesurer(in.items, in.capacite, (Strategie)s);
            }
            double ref = res[RATIO_MAX].valeur;     // le ratio est optimal : c'est notre reference

            // verifications
            for (int s = 0; s < 3; ++s) {
                if (res[s].valeur > ref + 1e-6 * (1 + ref) ||
                    res[s].poidsPris > in.capacite + 1e-6 * (1 + in.capacite)) {
                    std::printf("  ERREUR instance %s strategie %s\n", in.id.c_str(), nomStrategie((Strategie)s));
                    ++nbErreurs;
                }
            }

            for (int s = 0; s < 3; ++s) {
                double ecart = (ref > 0) ? (ref - res[s].valeur) / ref : 0.0;
                std::fprintf(fCsv, "%s,%s,%d,%d,%.6f,%s,%.9e,%.6f,%.9f,%d,%.6f\n",
                             in.id.c_str(), in.famille.c_str(), in.n, in.replicat, in.capacite,
                             nomStrategie((Strategie)s), temps[s], res[s].valeur, ecart,
                             (int)res[s].prises.size(), res[s].poidsPris);
                if (in.n <= N_SOLUTIONS_DETAIL) {
                    std::fprintf(fSol, "%s | %s | valeur=%.4f | ", in.id.c_str(),
                                 nomStrategie((Strategie)s), res[s].valeur);
                    for (size_t j = 0; j < res[s].prises.size(); ++j)
                        std::fprintf(fSol, "%d:%.4f ", res[s].prises[j].index, res[s].prises[j].fraction);
                    std::fprintf(fSol, "\n");
                }
            }
            ++nbInstances;
        }
    }
    std::fclose(fCsv);
    std::fclose(fSol);
    std::printf("\nTermine : %d instances traitees, %d erreur(s).\n", nbInstances, nbErreurs);
    std::printf("Fichiers ecrits : resultats_glouton.csv et solutions_glouton.txt\n");
    return nbErreurs == 0 ? 0 : 2;
}
