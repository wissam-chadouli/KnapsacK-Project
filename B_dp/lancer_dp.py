#!/usr/bin/env python3
"""Lance dp sur toutes les tailles du benchmark et produit :
     dp_nXXX.csv       une ligne par instance mesurée, pour la taille XXX
     resultats_dp.csv  toutes les tailles réunies
     synthese_dp.csv   moyennes par taille n

Usage :
  python lancer_dp.py DOSSIER_DONNEES [--tailles 50 100 ...] [--replicat 1]
                      [--limite-mo 2048] [--timeout 3600]
  python lancer_dp.py --seulement-agreger      (recalcule la synthèse)

DOSSIER_DONNEES est cherché récursivement : on y trouve items_nXXXX.csv
et instances_nXXXX.csv. Les tailles dont un fichier manque sont signalées
et ignorées. Compiler d'abord le programme (voir README.md).
"""
import argparse, csv, os, re, subprocess, sys
from pathlib import Path

ICI = Path(__file__).resolve().parent
EXE = ICI / ("dp.exe" if os.name == "nt" else "dp")
RESULTATS = ICI / "resultats_dp.csv"
SYNTHESE = ICI / "synthese_dp.csv"


def trouver(dossier):
    """Renvoie {n: (fichier_items, fichier_instances ou None)}."""
    items, inst = {}, {}
    for p in Path(dossier).rglob("*.csv"):
        m = re.fullmatch(r"(items|instances)_n(\d+)\.csv", p.name)
        if m:
            (items if m.group(1) == "items" else inst)[int(m.group(2))] = p
    return {n: (items[n], inst.get(n)) for n in sorted(items)}


def agreger():
    with open(RESULTATS, newline="", encoding="utf-8") as f:
        lignes = list(csv.DictReader(f))
    par_n = {}
    for r in lignes:
        par_n.setdefault(int(r["n"]), []).append(r)
    champs = ["n", "instances_traitees", "instances_non_traitees", "W_moyen",
              "td_ms_moyen", "bu_ms_moyen", "rapport_td_sur_bu",
              "etats_td_pct", "table_mo_moyenne"]
    with open(SYNTHESE, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(champs)
        for n in sorted(par_n):
            ok = [r for r in par_n[n] if r["status"] == "OK"]
            ko = len(par_n[n]) - len(ok)
            if not ok:
                w.writerow([n, 0, ko] + [""] * 6)
                continue
            m = lambda c: sum(float(r[c]) for r in ok) / len(ok)
            pct = sum(100 * float(r["td_states"]) / (n * (float(r["capacity"]) + 1))
                      for r in ok) / len(ok)
            td, bu = m("td_ms"), m("bu_ms")
            w.writerow([n, len(ok), ko, round(m("capacity")), round(td, 3),
                        round(bu, 3), round(td / bu, 2), round(pct, 1),
                        round(m("table_mb"), 1)])
    print("écrit :", SYNTHESE)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("donnees", nargs="?")
    ap.add_argument("--tailles", type=int, nargs="*")
    ap.add_argument("--replicat", type=int, default=1)
    ap.add_argument("--limite-mo", type=float, default=2048)
    ap.add_argument("--timeout", type=int, default=3600)
    ap.add_argument("--seulement-agreger", action="store_true")
    a = ap.parse_args()
    if a.seulement_agreger:
        return agreger()
    if not a.donnees:
        ap.error("indiquez le dossier des données")
    if not EXE.exists():
        sys.exit(f"{EXE.name} introuvable : compilez le programme d'abord (voir README.md)")

    fichiers = trouver(a.donnees)
    tailles = a.tailles or sorted(fichiers)
    entete, lignes = None, []
    for n in tailles:
        if n not in fichiers or fichiers[n][1] is None:
            print(f"n = {n:>5} : fichier items ou instances manquant, ignoré")
            continue
        items, inst = fichiers[n]
        reps = 5 if n <= 250 else 3
        sortie = ICI / f"dp_n{n}.csv"
        cmd = [str(EXE), str(items), str(inst), "--replicate", str(a.replicat),
               "--reps", str(reps), "--limit", str(a.limite_mo), "--out", str(sortie)]
        print(f"n = {n:>5} ...", end=" ", flush=True)
        try:
            p = subprocess.run(cmd, capture_output=True, text=True, timeout=a.timeout)
        except subprocess.TimeoutExpired:
            print("TIMEOUT")
            continue
        if p.returncode not in (0, 3) or not sortie.exists():
            print("erreur :", (p.stderr or p.stdout).strip())
            continue
        print(p.stdout.strip().splitlines()[-1])
        with open(sortie, newline="", encoding="utf-8") as f:
            lecteur = csv.reader(f)
            entete = next(lecteur)
            lignes += list(lecteur)
    if not lignes:
        sys.exit("aucun résultat")
    with open(RESULTATS, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(entete)
        w.writerows(lignes)
    print("écrit :", RESULTATS)
    agreger()


if __name__ == "__main__":
    main()
