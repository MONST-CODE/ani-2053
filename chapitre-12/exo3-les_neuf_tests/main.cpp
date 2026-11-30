#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

struct AutosaveVariant {
    long long interval = 60;
    long long elapsed = 0;
    bool dirty = false;
    std::unordered_set<std::string> faults;

    bool has(const std::string &fault) const {
        return faults.find(fault) != faults.end();
    }

    void touch() {
        dirty = true;
        if (has("DEPUIS_MODIF")) {
            elapsed = 0;
        }
    }

    bool tick(long long delta) {
        if (has("ZERO_IGNORE") && delta <= 0) {
            return false;
        }
        if (delta > 0 || has("NEGATIF_COMPTE")) {
            elapsed += delta;
        }
        const bool changeGate = has("SANS_SALETE") || dirty;
        const bool timeGate = has("STRICT") ? elapsed > interval : elapsed >= interval;
        return changeGate && timeGate;
    }

    void saved() {
        if (!has("SAVED_GARDE_SALETE")) {
            dirty = false;
        }
        if (!has("SAVED_GARDE_TEMPS")) {
            elapsed = 0;
        }
    }

    std::string backupPath(const std::string &document) const {
        if (has("SECOURS_FIXE")) {
            return "secours.nkref.auto";
        }
        if (has("SECOURS_EST_DOC")) {
            return document;
        }
        if (document.empty() && has("SANS_NOM_VIDE")) {
            return "";
        }
        return document.empty() ? "planche-sans-nom.nkref.auto" : document + ".auto";
    }
};

static std::vector<int> runTests(const AutosaveVariant &variant) {
    std::vector<int> failed;

    // Test 1 : sans Touch, un composant sain ne demande aucune sauvegarde.
    {
        AutosaveVariant a = variant;
        a.interval = 60;
        bool unexpected = false;
        for (int i = 0; i < 3600; ++i) {
            unexpected = a.tick(1) || unexpected;
        }
        if (unexpected) failed.push_back(1);
    }

    // Tests 2 et 3 : même instance, juste avant puis exactement à l'intervalle.
    {
        AutosaveVariant a = variant;
        a.interval = 60;
        a.touch();
        bool early = false;
        for (int i = 0; i < 59; ++i) early = a.tick(1) || early;
        if (early) failed.push_back(2);
        if (!a.tick(1)) failed.push_back(3);
    }

    // Tests 4 et 5 : même instance après Saved ; l'horloge n'est pas remise à zéro par Touch.
    {
        AutosaveVariant a = variant;
        a.interval = 60;
        a.touch();
        for (int i = 0; i < 60; ++i) (void)a.tick(1);
        a.saved();
        bool unexpected = false;
        for (int i = 0; i < 120; ++i) unexpected = a.tick(1) || unexpected;
        if (unexpected) failed.push_back(4);
        a.touch();
        if (!a.tick(0)) failed.push_back(5);
    }

    // Test 6 : une sauvegarde nettoie aussi le drapeau de modification.
    {
        AutosaveVariant a = variant;
        a.interval = 10;
        a.touch();
        a.saved();
        bool unexpected = false;
        for (int i = 0; i < 100; ++i) unexpected = a.tick(1) || unexpected;
        if (unexpected) failed.push_back(6);
    }

    const std::string document = "D:/planches/personnages.nkref";
    const std::string path = variant.backupPath(document);
    if (path == document) failed.push_back(7);
    if (path.compare(0, document.size(), document) != 0) failed.push_back(8);
    if (variant.backupPath("").empty()) failed.push_back(9);

    return failed;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    std::vector<std::string> blindSpots;
    int detected = 0;
    int undetected = 0;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        std::istringstream input(line);
        std::string name;
        input >> name;
        AutosaveVariant variant;
        std::string fault;
        while (input >> fault) {
            if (fault != "AUCUN") variant.faults.insert(fault);
        }
        const std::vector<int> failures = runTests(variant);
        if (failures.empty()) {
            std::cout << name << " PASSE\n";
            if (!variant.faults.empty()) {
                ++undetected;
                blindSpots.push_back(name);
            }
        } else {
            std::cout << name << " ECHOUE";
            for (int test : failures) std::cout << ' ' << test;
            std::cout << '\n';
            if (!variant.faults.empty()) ++detected;
        }
    }

    std::cout << "DETECTES " << detected << '\n';
    std::cout << "NON_DETECTES " << undetected << '\n';
    std::cout << "ANGLE_MORT";
    if (blindSpots.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &name : blindSpots) std::cout << ' ' << name;
    }
    std::cout << '\n';
    return 0;
}
