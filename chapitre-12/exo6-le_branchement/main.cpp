#include <iostream>
#include <string>
#include <vector>
#include <sstream>

struct Event {
    long long second = 0;
    std::string kind;
};

static std::string formatPath(const std::string &path) {
    return path + ".auto";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string token;
    std::string mode;
    long long interval = 0;
    std::string documentPath;
    if (!(std::cin >> token >> mode) || token != "MODE") return 0;
    if (!(std::cin >> token >> interval) || token != "INTERVALLE" || interval <= 0) return 0;
    if (!(std::cin >> token >> documentPath) || token != "DOCUMENT") return 0;
    if (mode != "NAIF" && mode != "SEPARE") return 0;

    std::vector<Event> events;
    Event event;
    while (std::cin >> event.second >> event.kind) {
        events.push_back(event);
        if (event.kind == "FIN") break;
    }

    std::string currentPath = documentPath;
    long long totalChanges = 0;
    long long originalDocumentChanges = 0;
    long long elapsedSinceSave = 0;
    bool componentDirty = false;
    bool star = false;
    bool finished = false;
    long long finishAt = 0;
    std::size_t eventIndex = 0;

    long long finalSecond = 0;
    if (!events.empty()) finalSecond = events.back().second;

    for (long long second = 0; second <= finalSecond && !finished; ++second) {
        while (eventIndex < events.size() && events[eventIndex].second == second) {
            const std::string &kind = events[eventIndex].kind;
            if (kind == "FIN") {
                finished = true;
                finishAt = second;
                break;
            }
            if (kind == "CHANGE") {
                ++totalChanges;
                componentDirty = true;
                star = true;
            } else if (kind == "CTRL_S") {
                std::cout << second << " MANUEL " << currentPath << ' ' << totalChanges << '\n';
                if (currentPath == documentPath) originalDocumentChanges = totalChanges;
                star = false;
                componentDirty = false;
                elapsedSinceSave = 0;
            }
            ++eventIndex;
        }
        if (finished) break;

        if (second >= 1) {
            ++elapsedSinceSave;
            if (componentDirty && elapsedSinceSave >= interval) {
                const std::string backupPath = formatPath(currentPath);
                std::cout << second << " AUTO " << backupPath << ' ' << totalChanges << '\n';
                componentDirty = false;
                elapsedSinceSave = 0;
                if (mode == "NAIF") {
                    currentPath = backupPath;
                    star = false;
                }
            }
        }
    }

    std::cout << "FIN " << finishAt << '\n';
    std::cout << "CHEMIN_COURANT " << currentPath << '\n';
    std::cout << "ETOILE " << (star ? "OUI" : "NON") << '\n';
    std::cout << "DOCUMENT " << originalDocumentChanges << " SUR " << totalChanges << '\n';
    std::cout << "HORS_DOCUMENT " << (totalChanges - originalDocumentChanges) << '\n';
    return 0;
}
