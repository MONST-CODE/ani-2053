#include <iostream>
#include <string>
#include <vector>
#include <limits>

struct FilePatch {
    bool isNew = false;
    long long additions = 0;
    long long removals = 0;
    long long contacts = 0;
    long long touched = 0;
};

struct Patch {
    std::string name;
    long long lines = 0;
    long long contacts = 0;
    long long touched = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Patch> patches;
    std::string line;
    Patch *currentPatch = nullptr;
    bool currentFileIsNew = false;
    bool contactOpen = false;

    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        if (line.rfind("PATCH ", 0) == 0) {
            Patch patch;
            patch.name = line.substr(6);
            patches.push_back(patch);
            currentPatch = &patches.back();
            currentFileIsNew = false;
            contactOpen = false;
        } else if (line.rfind("FICHIER ", 0) == 0) {
            if (currentPatch == nullptr) continue;
            std::size_t split = line.find_last_of(' ');
            if (split == std::string::npos) continue;
            currentFileIsNew = (line.substr(split + 1) == "NEUF");
            contactOpen = false; // un nouveau fichier ouvre une nouvelle zone
        } else if (currentPatch != nullptr) {
            const char mark = line[0];
            if (mark == '+' || mark == '-') {
                ++currentPatch->lines;
                if (!currentFileIsNew) {
                    if (!contactOpen) {
                        ++currentPatch->contacts;
                        contactOpen = true;
                    }
                    if (mark == '-') {
                        ++currentPatch->touched;
                    }
                }
            } else if (mark == '=') {
                contactOpen = false;
            }
        }
    }

    if (patches.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::size_t safest = 0;
    std::size_t shortest = 0;
    for (std::size_t i = 0; i < patches.size(); ++i) {
        const Patch &patch = patches[i];
        const long long risk = patch.contacts + patch.touched;
        std::cout << patch.name << " LIGNES " << patch.lines
                  << " CONTACTS " << patch.contacts
                  << " TOUCHEES " << patch.touched
                  << " RISQUE " << risk
                  << " VERDICT " << (patch.touched == 0 ? "AJOUT" : "MODIFICATION") << '\n';

        if (risk < patches[safest].contacts + patches[safest].touched) safest = i;
        if (patch.lines < patches[shortest].lines) shortest = i;
    }

    std::cout << "LE_PLUS_SUR " << patches[safest].name << '\n';
    std::cout << "LE_PLUS_COURT " << patches[shortest].name << '\n';
    return 0;
}
