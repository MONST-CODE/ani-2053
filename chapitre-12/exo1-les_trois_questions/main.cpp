#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string label;
    int protectedCount = 0;
    if (!(std::cin >> label >> protectedCount) || label != "INTOUCHABLES" || protectedCount < 0) {
        return 0;
    }

    std::unordered_set<std::string> protectedParts;
    for (int i = 0; i < protectedCount; ++i) {
        std::string part;
        std::cin >> part;
        protectedParts.insert(part);
    }

    int count = 0;
    if (!(std::cin >> count) || count < 0) {
        return 0;
    }

    int pureCount = 0;
    int reviewCount = 0;
    int netsToAdd = 0;
    std::vector<std::string> ready;

    for (int index = 0; index < count; ++index) {
        std::string name;
        int needCount = 0;
        if (!(std::cin >> name >> needCount) || needCount < 0) {
            return 0;
        }

        bool needsGlue = false;
        bool needsSplit = false;
        for (int i = 0; i < needCount; ++i) {
            std::string need;
            std::cin >> need;
            if (need == "FENETRE" || need == "SOURIS" || need == "CLAVIER" || need == "GPU") {
                needsGlue = true;
            }
            if (need == "DISQUE" || need == "HORLOGE" || need == "RESEAU") {
                needsSplit = true;
            }
        }

        int modifiedCount = 0;
        std::cin >> modifiedCount;
        if (modifiedCount < 0) {
            return 0;
        }
        std::string firstProtected;
        for (int i = 0; i < modifiedCount; ++i) {
            std::string part;
            std::cin >> part;
            if (firstProtected.empty() && protectedParts.find(part) != protectedParts.end()) {
                firstProtected = part;
            }
        }

        int existingTests = 0;
        std::cin >> existingTests;

        const std::string place = needsGlue ? "GLUE" : (needsSplit ? "DECOUPER" : "FICHIER_PUR");
        if (place == "FICHIER_PUR") {
            ++pureCount;
        }

        const bool intact = firstProtected.empty();
        if (!intact) {
            ++reviewCount;
        }

        const std::string net = existingTests == 0 ? "FILET_D_ABORD" : "FILET_EXISTANT";
        if (existingTests == 0) {
            ++netsToAdd;
        }
        if (intact && existingTests > 0) {
            ready.push_back(name);
        }

        std::cout << name << ' ' << place << ' ';
        if (intact) {
            std::cout << "INTACT";
        } else {
            std::cout << "REVOIR " << firstProtected;
        }
        std::cout << ' ' << net << '\n';
    }

    std::cout << "PURS " << pureCount << '\n';
    std::cout << "A_REVOIR " << reviewCount << '\n';
    std::cout << "FILETS_A_POSER " << netsToAdd << '\n';
    std::cout << "PRETS";
    if (ready.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string &name : ready) {
            std::cout << ' ' << name;
        }
    }
    std::cout << '\n';
    return 0;
}
