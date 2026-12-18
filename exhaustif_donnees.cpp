#include "exhaustif_donnees.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unordered_map>

// ---------- petits outils de lecture ----------

// enleve espaces, \r, \n, guillemets et le BOM UTF-8 eventuel
static std::string nettoyer(std::string s) {
    if (s.size() >= 3 && (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF)
        s = s.substr(3);
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '\r' || c == '\n' || c == '"') continue;
        r += c;
    }
    size_t a = r.find_first_not_of(" \t");
    size_t b = r.find_last_not_of(" \t");
    if (a == std::string::npos) return "";
    return r.substr(a, b - a + 1);
}

static std::string minuscules(std::string s) {
    for (size_t i = 0; i < s.size(); ++i)
        s[i] = (char)std::tolower((unsigned char)s[i]);
    return s;
}

static std::vector<std::string> decouper(const std::string& ligne, char sep) {
    std::vector<std::string> champs;
    std::string cur;
    for (size_t i = 0; i < ligne.size(); ++i) {
        if (ligne[i] == sep) { champs.push_back(nettoyer(cur)); cur.clear(); }
        else cur += ligne[i];
    }
    champs.push_back(nettoyer(cur));
    return champs;
}

// Excel en francais ecrit souvent ';' comme separateur et ',' comme virgule decimale
static char detecterSeparateur(const std::string& entete) {
    return (entete.find(';') != std::string::npos) ? ';' : ',';
}

static double versDouble(std::string s, char sep) {
    if (sep == ';')                       // virgule decimale possible
        for (size_t i = 0; i < s.size(); ++i) if (s[i] == ',') s[i] = '.';
    return std::atof(s.c_str());
}

static int trouverColonne(const std::vector<std::string>& entete, const std::string& nom) {
    for (size_t i = 0; i < entete.size(); ++i)
        if (minuscules(entete[i]) == nom) return (int)i;
    return -1;
}

// essaie base+".csv", base, base+".txt"
static bool ouvrir(std::ifstream& f, const std::string& base, std::string& tente) {
    const char* ext[3] = { ".csv", "", ".txt" };
    for (int i = 0; i < 3; ++i) {
        f.clear();
        f.open((base + ext[i]).c_str());
        if (f.is_open()) return true;
    }
    tente = base + ".csv";
    return false;
}

// ---------- chargement d'un dossier ----------

bool chargerDossier(const std::string& racine, int n,
                    std::vector<Instance>& instances, std::string& erreur) {
    instances.clear();
    char suffixe[32];
    std::snprintf(suffixe, sizeof suffixe, "n%04d", n);
    std::string dossier = racine + "/knapsack_" + suffixe + "/";

    std::ifstream fInst, fItems;
    std::string tente;
    if (!ouvrir(fInst, dossier + "instances_" + suffixe, tente)) {
        erreur = "fichier introuvable : " + tente; return false;
    }
    if (!ouvrir(fItems, dossier + "items_" + suffixe, tente)) {
        erreur = "fichier introuvable : " + tente; return false;
    }

    // 1) les items, groupes par instance_id
    std::unordered_map<std::string, std::vector<Item> > parInstance;
    std::string ligne;
    if (!std::getline(fItems, ligne)) { erreur = "items vide"; return false; }
    char sep = detecterSeparateur(ligne);
    std::vector<std::string> ent = decouper(ligne, sep);
    int cId = trouverColonne(ent, "instance_id"), cIdx = trouverColonne(ent, "item_index"),
        cW = trouverColonne(ent, "weight"), cP = trouverColonne(ent, "profit");
    if (cId < 0 || cIdx < 0 || cW < 0 || cP < 0) {
        erreur = "colonnes attendues dans items : instance_id,item_index,weight,profit"; return false;
    }
    while (std::getline(fItems, ligne)) {
        if (nettoyer(ligne).empty()) continue;
        std::vector<std::string> c = decouper(ligne, sep);
        if ((int)c.size() <= cP) continue;
        Item it;
        it.index  = (int)versDouble(c[cIdx], sep);
        it.poids  = versDouble(c[cW], sep);
        it.valeur = versDouble(c[cP], sep);
        if (it.poids > 0)       it.ratio = it.valeur / it.poids;
        else                    it.ratio = (it.valeur > 0) ? 1e300 : 0.0;
        parInstance[c[cId]].push_back(it);
    }

    // 2) les instances
    if (!std::getline(fInst, ligne)) { erreur = "instances vide"; return false; }
    sep = detecterSeparateur(ligne);
    ent = decouper(ligne, sep);
    int iId = trouverColonne(ent, "instance_id"), iFam = trouverColonne(ent, "family"),
        iN = trouverColonne(ent, "n"), iRep = trouverColonne(ent, "replicate"),
        iCap = trouverColonne(ent, "capacity");
    if (iId < 0 || iCap < 0) {
        erreur = "colonnes attendues dans instances : instance_id,family,n,replicate,capacity"; return false;
    }
    while (std::getline(fInst, ligne)) {
        if (nettoyer(ligne).empty()) continue;
        std::vector<std::string> c = decouper(ligne, sep);
        if ((int)c.size() <= iCap) continue;
        Instance in;
        in.id       = c[iId];
        in.famille  = (iFam >= 0) ? c[iFam] : "";
        in.n        = (iN >= 0)   ? (int)versDouble(c[iN], sep) : 0;
        in.replicat = (iRep >= 0) ? (int)versDouble(c[iRep], sep) : 0;
        in.capacite = versDouble(c[iCap], sep);
        in.items.swap(parInstance[in.id]);   // deplace les items sans les copier
        if (in.n == 0) in.n = (int)in.items.size();
        instances.push_back(in);
    }
    return true;
}
