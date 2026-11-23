#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    int value = 0;
    int cost = 0;
    std::string label;
    std::string kind;
    std::string target;
    int inputOrder = 0;
    bool kept = false;
    std::string reason;
    std::string bucket;
};

static int labelRank(const std::string& label) {
    if (label == "MESUREE") return 0;
    if (label == "OBSERVEE") return 1;
    return 2;
}

static std::string bucketFor(int value, int cost) {
    const bool strong = value >= 3;
    const bool expensive = cost >= 3;
    if (strong && !expensive) return "MAINTENANT";
    if (strong && expensive) return "DECOUPER";
    if (!strong && !expensive) return "EN_PASSANT";
    return "ON_NE_LE_FAIT_PAS";
}

static int bucketRank(const std::string& bucket) {
    if (bucket == "MAINTENANT") return 0;
    if (bucket == "DECOUPER") return 1;
    if (bucket == "EN_PASSANT") return 2;
    return 3;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<Entry> entries;
    entries.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        Entry e;
        e.inputOrder = i;
        std::cin >> e.name >> e.value >> e.cost >> e.label >> e.kind;
        if (e.kind == "SOCLE") std::cin >> e.target;
        if (e.kind == "REECRITURE") e.reason = "reecriture";
        else if (e.kind == "CHOIX") e.reason = "choix";
        else if (e.label == "-") e.reason = "sans_etiquette";
        else e.kept = true;
        entries.push_back(e);
    }

    for (Entry& base : entries) {
        if (!base.kept || base.kind != "SOCLE") continue;
        for (const Entry& target : entries) {
            if (target.name == base.target && target.kept && target.kind == "MANQUE") {
                base.value = std::max(base.value, target.value);
                break;
            }
        }
    }
    for (Entry& e : entries) {
        if (e.kept) e.bucket = bucketFor(e.value, e.cost);
    }

    std::vector<Entry> kept;
    std::vector<Entry> rejected;
    for (const Entry& e : entries) {
        if (e.kept) kept.push_back(e);
        else rejected.push_back(e);
    }
    std::stable_sort(kept.begin(), kept.end(), [](const Entry& a, const Entry& b) {
        const int ba = bucketRank(a.bucket), bb = bucketRank(b.bucket);
        if (ba != bb) return ba < bb;
        const int la = labelRank(a.label), lb = labelRank(b.label);
        if (la != lb) return la < lb;
        if (a.value != b.value) return a.value > b.value;
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.inputOrder < b.inputOrder;
    });

    bool refused = false;
    for (const Entry& e : kept) {
        std::cout << e.bucket << ' ' << e.name << ' ' << e.label << '\n';
        if (e.bucket == "ON_NE_LE_FAIT_PAS") refused = true;
    }
    for (const Entry& e : rejected) {
        std::cout << "HORS_LISTE " << e.name << ' ' << e.reason << '\n';
    }
    std::cout << "VERDICT " << (refused ? "HONNETE" : "COMPLAISANT") << '\n';
    return 0;
}
