#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Fichier {
    std::string nom;
    std::string lieu;
    long long lignes;
    std::vector<int> inclus;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;

    std::vector<Fichier> fichiers(n);
    std::unordered_map<std::string, int> indice;
    std::vector<std::string> lieux;
    std::unordered_set<std::string> lieuxVus;
    long long total = 0;

    for (int i = 0; i < n; ++i) {
        std::cin >> fichiers[i].nom >> fichiers[i].lieu >> fichiers[i].lignes;
        indice[fichiers[i].nom] = i;
        total += fichiers[i].lignes;
        if (lieuxVus.insert(fichiers[i].lieu).second)
            lieux.push_back(fichiers[i].lieu);
    }

    int m;
    std::cin >> m;
    std::vector<int> nombreInclue(n, 0);
    for (int i = 0; i < m; ++i) {
        std::string a, b;
        std::cin >> a >> b;
        const int source = indice[a];
        const int cible = indice[b];
        fichiers[source].inclus.push_back(cible);
        ++nombreInclue[cible];
    }

    std::vector<int> entrees;
    long long sommeEntrees = 0;
    for (int i = 0; i < n; ++i) {
        if (nombreInclue[i] == 0) {
            entrees.push_back(i);
            sommeEntrees += fichiers[i].lignes;
        }
    }

    long long meilleurAvec = -1;
    int meilleur = -1;
    for (int depart : entrees) {
        std::vector<bool> visite(n, false);
        std::vector<int> pile{depart};
        long long avec = 0;
        while (!pile.empty()) {
            const int courant = pile.back();
            pile.pop_back();
            if (visite[courant]) continue;
            visite[courant] = true;
            avec += fichiers[courant].lignes;
            for (int suivant : fichiers[courant].inclus)
                if (!visite[suivant]) pile.push_back(suivant);
        }
        std::cout << fichiers[depart].nom << " SEUL " << fichiers[depart].lignes
                  << " AVEC " << avec << '\n';
        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            meilleur = depart;
        }
    }

    for (const std::string &lieu : lieux) {
        long long somme = 0;
        for (const Fichier &f : fichiers)
            if (f.lieu == lieu) somme += f.lignes;
        std::cout << "LIEU " << lieu << ' ' << somme << '\n';
    }

    std::cout << "TOTAL " << total << '\n';
    std::cout << "ENTREES " << sommeEntrees << '\n';
    std::cout << "CACHEES " << total - sommeEntrees << '\n';
    std::cout << "COMMENCER_PAR " << (meilleur == -1 ? "AUCUN" : fichiers[meilleur].nom) << '\n';
    const long long part = (meilleur == -1 || total == 0) ? 0 : (100 * meilleurAvec) / total;
    std::cout << "PART " << part << '\n';
    return 0;
}
