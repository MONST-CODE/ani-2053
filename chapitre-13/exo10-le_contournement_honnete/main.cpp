#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Defaut {
    std::string nom;
    std::string droit;
    std::string temoin;
    std::string genre;
    long long correction = 0;
    long long livraison = 0;
    long long fichiers = 0;
    std::string commentaire;
    std::string reversible;
    std::string retrait;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n) || n < 0) {
        return 0;
    }

    std::vector<Defaut> defauts;
    defauts.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        Defaut d;
        std::string cle;
        if (!(std::cin >> d.nom)) {
            return 0;
        }
        for (int champ = 0; champ < 9; ++champ) {
            std::string valeur;
            if (!(std::cin >> cle >> valeur)) {
                return 0;
            }
            if (cle == "DROIT") d.droit = valeur;
            else if (cle == "TEMOIN") d.temoin = valeur;
            else if (cle == "GENRE") d.genre = valeur;
            else if (cle == "CORRECTION") d.correction = std::stoll(valeur);
            else if (cle == "LIVRAISON") d.livraison = std::stoll(valeur);
            else if (cle == "FICHIERS") d.fichiers = std::stoll(valeur);
            else if (cle == "COMMENTAIRE") d.commentaire = valeur;
            else if (cle == "REVERSIBLE") d.reversible = valeur;
            else if (cle == "RETRAIT") d.retrait = valeur;
        }
        defauts.push_back(d);
    }

    long long descendre = 0;
    long long contourner = 0;
    long long chercher = 0;
    long long honnetes = 0;

    for (const Defaut& d : defauts) {
        std::string decision;
        std::string qualite;
        bool estContournement = false;

        if (d.droit == "NON") {
            decision = "CONTOURNER";
            estContournement = true;
        } else if (d.temoin == "NON") {
            decision = "CHERCHER";
        } else if (d.correction > d.livraison) {
            decision = "CONTOURNER_ET_TICKET";
            estContournement = true;
        } else {
            decision = "DESCENDRE";
        }

        if (decision == "DESCENDRE") {
            ++descendre;
        } else if (decision == "CHERCHER") {
            ++chercher;
        } else if (estContournement) {
            ++contourner;
            if (d.commentaire != "OUI") {
                qualite = "SILENCIEUX";
            } else if (d.fichiers > 1 || d.reversible != "OUI") {
                qualite = "DEUXIEME_COUCHE";
            } else if (d.retrait != "OUI") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                ++honnetes;
            }
        }

        std::cout << d.nom << ' ' << decision;
        if (estContournement) {
            std::cout << ' ' << qualite;
        }
        if (decision != "CHERCHER" && d.genre == "CONCEPTION") {
            std::cout << " ANNONCER";
        }
        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << descendre << '\n';
    std::cout << "CONTOURNER " << contourner << '\n';
    std::cout << "CHERCHER " << chercher << '\n';
    std::cout << "HONNETES " << honnetes << '\n';
    return 0;
}
