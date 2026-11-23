#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Commit {
    std::string hash;
    std::string action;
    std::vector<std::string> functions;
};

struct Announcement {
    std::string hash;
    std::string state;
    std::string function;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h = 0;
    if (!(std::cin >> h)) return 0;

    std::vector<Commit> commits(static_cast<std::size_t>(h));
    std::unordered_map<std::string, int> commitIndex;
    for (int i = 0; i < h; ++i) {
        Commit& c = commits[static_cast<std::size_t>(i)];
        int k = 0;
        std::cin >> c.hash >> c.action >> k;
        commitIndex[c.hash] = i;
        c.functions.resize(static_cast<std::size_t>(k));
        for (std::string& f : c.functions) std::cin >> f;
    }

    int a = 0;
    std::cin >> a;
    std::vector<Announcement> announcements(static_cast<std::size_t>(a));
    std::unordered_set<std::string> tracked;
    for (Announcement& item : announcements) {
        std::cin >> item.hash >> item.state >> item.function;
        tracked.insert(item.function);
    }

    std::unordered_map<std::string, std::vector<unsigned char>> history;
    for (const std::string& f : tracked) {
        history.emplace(f, std::vector<unsigned char>(static_cast<std::size_t>(h), 0));
    }

    std::unordered_set<std::string> present;
    for (int i = 0; i < h; ++i) {
        const Commit& c = commits[static_cast<std::size_t>(i)];
        for (const std::string& f : c.functions) {
            if (c.action == "AJOUTE") present.insert(f);
            else if (c.action == "RETIRE") present.erase(f);
        }
        for (auto& entry : history) {
            entry.second[static_cast<std::size_t>(i)] =
                static_cast<unsigned char>(present.count(entry.first) != 0U);
        }
    }

    int lies = 0;
    for (int i = 0; i < a; ++i) {
        const Announcement& item = announcements[static_cast<std::size_t>(i)];
        const int writtenAt = commitIndex[item.hash];
        const bool shouldExist = item.state == "DISPONIBLE";
        const std::vector<unsigned char>& states = history[item.function];
        auto isTrueAt = [&](int at) {
            const bool exists = states[static_cast<std::size_t>(at)] != 0U;
            return shouldExist ? exists : !exists;
        };

        const int last = h - 1;
        if (isTrueAt(last)) {
            std::cout << "ANNONCE " << (i + 1) << " VRAI\n";
        } else {
            ++lies;
            int firstFalse = last;
            while (firstFalse > writtenAt && !isTrueAt(firstFalse - 1)) {
                --firstFalse;
            }
            std::cout << "ANNONCE " << (i + 1) << " MENT "
                      << commits[static_cast<std::size_t>(firstFalse)].hash << '\n';
        }
    }
    std::cout << "MENSONGES " << lies << '\n';
    return 0;
}
