#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Observation {
    std::string name;
    int seconds = 0;
    int inputOrder = 0;
};

struct Aggregate {
    std::string name;
    int count = 0;
    int earliest = 0;
    int firstInput = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string label;
    int n = 0;
    std::cin >> label >> n;
    std::unordered_map<std::string, Aggregate> observed;
    int outside = 0;

    for (int i = 0; i < n; ++i) {
        std::string stamp, name;
        std::cin >> stamp >> name;
        const std::size_t colon = stamp.find(':');
        int minutes = 0, seconds = 0;
        if (colon == std::string::npos) continue;
        try {
            minutes = std::stoi(stamp.substr(0, colon));
            seconds = std::stoi(stamp.substr(colon + 1));
        } catch (...) { continue; }
        const int totalSeconds = minutes * 60 + seconds;
        if (totalSeconds > 20 * 60) {
            ++outside;
            continue;
        }
        auto it = observed.find(name);
        if (it == observed.end()) {
            observed.emplace(name, Aggregate{name, 1, totalSeconds, i});
        } else {
            ++it->second.count;
            it->second.earliest = std::min(it->second.earliest, totalSeconds);
        }
    }

    int m = 0;
    std::cin >> label >> m;
    std::unordered_set<std::string> said;
    std::vector<std::string> saidOrder;
    for (int i = 0; i < m; ++i) {
        std::string name;
        std::cin >> name;
        said.insert(name);
        saidOrder.push_back(name);
    }

    std::vector<Aggregate> rows;
    rows.reserve(observed.size());
    int totalObservations = 0;
    int unmentionedOccurrences = 0;
    int notSaidCount = 0;
    for (const auto& entry : observed) {
        rows.push_back(entry.second);
        totalObservations += entry.second.count;
        if (said.count(entry.first) == 0U) {
            ++notSaidCount;
            unmentionedOccurrences += entry.second.count;
        }
    }

    std::sort(rows.begin(), rows.end(), [&](const Aggregate& a, const Aggregate& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.earliest != b.earliest) return a.earliest < b.earliest;
        return a.firstInput < b.firstInput;
    });

    for (const Aggregate& row : rows) {
        std::cout << row.name << ' ' << row.count << ' '
                  << (said.count(row.name) != 0U ? "DIT" : "NON_DIT") << '\n';
    }

    const int missedPart = totalObservations == 0 ? 0 :
        (100 * unmentionedOccurrences) / totalObservations;
    std::cout << "NON_DITS " << notSaidCount << '\n'
              << "PART_NON_DITE " << missedPart << '\n'
              << "DIT_SANS_VU";
    bool foundUnseen = false;
    for (const std::string& name : saidOrder) {
        if (observed.count(name) == 0U) {
            std::cout << ' ' << name;
            foundUnseen = true;
        }
    }
    if (!foundUnseen) std::cout << " AUCUN";
    std::cout << '\n'
              << "HORS_SEANCE " << outside << '\n';
    return 0;
}
