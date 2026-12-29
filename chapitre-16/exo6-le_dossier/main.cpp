#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>

struct Fichier { std::string chemin; long long lignes; };

bool commencePar(const std::string &s, const std::string &p) {
    return s.size() >= p.size() && s.compare(0, p.size(), p) == 0;
}
bool seTerminePar(const std::string &s, const std::string &suffixe) {
    return s.size() >= suffixe.size() && s.compare(s.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}
const Fichier *trouverRacine(const std::vector<Fichier> &v, const std::string &nom) {
    for (const Fichier &f : v) if (f.chemin == nom) return &f;
    return nullptr;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n; if (!(std::cin >> n)) return 0;
    std::vector<Fichier> fichiers(n);
    for (auto &f : fichiers) std::cin >> f.chemin >> f.lignes;
    int m; std::cin >> m;
    std::vector<std::string> besoins(m);
    for (auto &b : besoins) std::cin >> b;

    const Fichier *programme = nullptr;
    for (const Fichier &f : fichiers)
        if (f.chemin.find('/') == std::string::npos && seTerminePar(f.chemin, ".exe")) { programme = &f; break; }

    bool besoinsOk = true;
    std::vector<std::string> absents;
    for (const std::string &b : besoins) {
        bool trouve = false;
        for (const Fichier &f : fichiers) if (f.chemin == b) { trouve = true; break; }
        if (!trouve) { besoinsOk = false; absents.push_back(b); }
    }

    bool exemple = false;
    for (const Fichier &f : fichiers)
        if (commencePar(f.chemin, "exemples/") && f.chemin.size() > 9) { exemple = true; break; }

    const Fichier *lisezMoi = trouverRacine(fichiers, "LISEZMOI.txt");
    std::string modeEmploi = "MANQUE";
    if (lisezMoi && lisezMoi->lignes > 0)
        modeEmploi = lisezMoi->lignes <= 11 ? "OK" : "TROP_LONG";
    const Fichier *manques = trouverRacine(fichiers, "MANQUES.txt");
    const Fichier *contact = trouverRacine(fichiers, "CONTACT.txt");

    std::vector<std::string> sources;
    for (const Fichier &f : fichiers) {
        const std::string &p = f.chemin;
        const bool extension = seTerminePar(p, ".cpp") || seTerminePar(p, ".h") ||
                               seTerminePar(p, ".hpp") || seTerminePar(p, ".inl");
        bool sousSrc = false;
        std::size_t pos = 0;
        while ((pos = p.find("src", pos)) != std::string::npos) {
            const bool debut = pos == 0 || p[pos - 1] == '/';
            const std::size_t fin = pos + 3;
            const bool finValide = fin == p.size() || p[fin] == '/';
            if (debut && finValide) { sousSrc = true; break; }
            pos = fin;
        }
        if (extension || sousSrc) sources.push_back(p);
    }

    bool programmeOk = programme != nullptr;
    bool programmeDouteux = false;
    if (programme) {
        std::string nom = programme->chemin;
        std::string minuscule = nom;
        std::transform(minuscule.begin(), minuscule.end(), minuscule.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        programmeDouteux = nom == "a.exe" || minuscule.find("debug") != std::string::npos;
    }
    const bool livrable = programmeOk && !programmeDouteux && besoinsOk && exemple &&
        modeEmploi == "OK" && manques && manques->lignes > 0 && contact && contact->lignes > 0 && sources.empty();

    if (!programme) std::cout << "PROGRAMME MANQUE\n";
    else std::cout << "PROGRAMME " << (programmeDouteux ? "DOUTEUX " : "OK ") << programme->chemin << '\n';
    if (besoinsOk) std::cout << "BESOINS OK\n";
    else {
        std::cout << "BESOINS MANQUE";
        for (const std::string &p : absents) std::cout << ' ' << p;
        std::cout << '\n';
    }
    std::cout << "EXEMPLE " << (exemple ? "OK" : "MANQUE") << '\n';
    std::cout << "MODE_D_EMPLOI " << modeEmploi << '\n';
    std::cout << "MANQUES " << (manques && manques->lignes > 0 ? "OK" : "MANQUE") << '\n';
    std::cout << "CONTACT " << (contact && contact->lignes > 0 ? "OK" : "MANQUE") << '\n';
    std::cout << "SOURCES " << sources.size() << '\n';
    std::cout << "A_RETIRER";
    if (sources.empty()) std::cout << " AUCUN";
    else for (const std::string &p : sources) std::cout << ' ' << p;
    std::cout << '\n';
    std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << '\n';
    return 0;
}
