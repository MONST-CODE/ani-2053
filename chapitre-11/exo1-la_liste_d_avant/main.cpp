#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string label, key;
    int n = 0;

    std::cin >> label >> n;
    std::vector<std::string> avant;
    avant.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::cin >> key;
        avant.push_back(key);
    }

    std::cin >> label >> n;
    std::unordered_set<std::string> corrige;
    for (int i = 0; i < n; ++i) {
        std::cin >> key;
        corrige.insert(key);
    }

    std::cin >> label >> n;
    std::unordered_set<std::string> apres;
    for (int i = 0; i < n; ++i) {
        std::cin >> key;
        apres.insert(key);
    }

    int vraies = 0;
    int fausses = 0;
    int oubliees = 0;
    int nouvelles = 0;

    for (const std::string& oldKey : avant) {
        if (corrige.count(oldKey) != 0U) {
            ++fausses;
        } else if (apres.count(oldKey) != 0U) {
            ++vraies;
        } else {
            ++oubliees;
        }
    }

    for (const std::string& currentKey : apres) {
        if (std::find(avant.begin(), avant.end(), currentKey) == avant.end()) {
            ++nouvelles;
        }
    }

    const int denominator = vraies + oubliees;
    const int partOubliee = denominator == 0 ? 0 : (100 * oubliees) / denominator;

    int index = 0;
    for (const std::string& oldKey : avant) {
        ++index;
        const char* category = corrige.count(oldKey) != 0U
            ? "DEVENUE_FAUSSE"
            : (apres.count(oldKey) != 0U ? "ENCORE_VRAIE" : "OUBLIEE");
        std::cout << index << ' ' << oldKey << ' ' << category << '\n';
    }

    std::cout << "VRAIES " << vraies << '\n'
              << "FAUSSES " << fausses << '\n'
              << "OUBLIEES " << oubliees << '\n'
              << "NOUVELLES " << nouvelles << '\n'
              << "PART_OUBLIEE " << partOubliee << '\n';
    return 0;
}
