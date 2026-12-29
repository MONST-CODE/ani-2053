#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

struct Note {
    std::string heure, genre, nom;
    int secondes, valeur, cout, ordre;
};
struct Correction {
    std::string nom;
    int valeur, cout, ordre;
};

int enSecondes(const std::string &heure) {
    if (heure.size() != 5 || heure[2] != ':') return 0;
    return std::stoi(heure.substr(0, 2)) * 60 + std::stoi(heure.substr(3, 2));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Note> notes;
    std::string heure, genre, nom;
    int secondes, valeur, cout;
    int premiereAnnulation = -1;
    while (std::cin >> heure >> genre >> secondes >> valeur >> cout >> nom) {
        if (genre == "HESITATION" && secondes < 3) continue;
        Note n{heure, genre, nom, secondes, valeur, cout, static_cast<int>(notes.size())};
        if (genre == "ANNULATION" && premiereAnnulation == -1) premiereAnnulation = static_cast<int>(notes.size());
        notes.push_back(n);
    }

    int hesitations = 0, questions = 0, contournements = 0, nonEssayes = 0, abandons = 0, annulations = 0;
    std::vector<std::string> plusGrave;
    std::vector<Correction> corrections;
    std::unordered_map<std::string, int> index;
    for (const Note &n : notes) {
        if (n.genre == "HESITATION") ++hesitations;
        else if (n.genre == "QUESTION") ++questions;
        else if (n.genre == "CONTOURNEMENT") ++contournements;
        else if (n.genre == "NON_ESSAYE") ++nonEssayes;
        else if (n.genre == "ABANDON") { ++abandons; plusGrave.push_back(n.nom); }
        else if (n.genre == "ANNULATION") ++annulations;

        auto it = index.find(n.nom);
        if (it == index.end()) {
            index[n.nom] = static_cast<int>(corrections.size());
            corrections.push_back({n.nom, n.valeur, n.cout, n.ordre});
        } else {
            Correction &c = corrections[it->second];
            c.valeur = std::max(c.valeur, n.valeur);
        }
    }

    std::vector<Correction> jourMeme, ensuite;
    for (const Correction &c : corrections)
        if (c.cout <= 5) jourMeme.push_back(c);
        else ensuite.push_back(c);
    std::stable_sort(ensuite.begin(), ensuite.end(), [](const Correction &a, const Correction &b) {
        if (a.valeur != b.valeur) return a.valeur > b.valeur;
        if (a.cout != b.cout) return a.cout < b.cout;
        return a.ordre < b.ordre;
    });

    std::cout << "NOTES " << notes.size() << '\n';
    std::cout << "HESITATIONS " << hesitations << '\n';
    std::cout << "QUESTIONS " << questions << '\n';
    std::cout << "CONTOURNEMENTS " << contournements << '\n';
    std::cout << "NON_ESSAYES " << nonEssayes << '\n';
    std::cout << "ABANDONS " << abandons << '\n';
    std::cout << "ANNULATIONS " << annulations << '\n';
    std::cout << "PREMIERE_ANNULATION " << (premiereAnnulation == -1 ? "AUCUNE" : notes[premiereAnnulation].heure) << '\n';
    std::cout << "LE_PLUS_GRAVE";
    if (plusGrave.empty()) std::cout << " AUCUN";
    else for (const std::string &s : plusGrave) std::cout << ' ' << s;
    std::cout << '\n';
    std::cout << "JOUR_MEME";
    if (jourMeme.empty()) std::cout << " AUCUN";
    else for (const Correction &c : jourMeme) std::cout << ' ' << c.nom;
    std::cout << '\n';
    std::cout << "ENSUITE";
    if (ensuite.empty()) std::cout << " AUCUN";
    else for (const Correction &c : ensuite) std::cout << ' ' << c.nom;
    std::cout << '\n';
    return 0;
}
