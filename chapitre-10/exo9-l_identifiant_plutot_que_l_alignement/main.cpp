#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    std::vector<int> board;
    int nextId = 1;
    long long occasions = 0;
    long long repeatedActions = 0;
    long long searches = 0;

    for (int operation = 0; operation < n; ++operation) {
        std::string command;
        std::cin >> command;
        if (command == "AJOUTE") {
            board.push_back(nextId++);
        } else if (command == "SUPPRIME") {
            int count = 0;
            std::cin >> count;
            std::vector<int> indices(count);
            for (int& index : indices) std::cin >> index;
            // L'énoncé garantit des index croissants qui existent.
            for (auto it = indices.rbegin(); it != indices.rend(); ++it)
                board.erase(board.begin() + *it);
            if (count > 0) {
                ++occasions;
                repeatedActions += 2LL * count;
            }
        } else if (command == "MONTE" || command == "DESCEND") {
            int index = 0;
            std::cin >> index;
            const int neighbor = command == "MONTE" ? index + 1 : index - 1;
            if (index >= 0 && neighbor >= 0
                && static_cast<std::size_t>(index) < board.size()
                && static_cast<std::size_t>(neighbor) < board.size()) {
                std::swap(board[static_cast<std::size_t>(index)], board[static_cast<std::size_t>(neighbor)]);
                ++occasions;
                repeatedActions += 2;
            }
        } else if (command == "DESSINE") {
            searches += static_cast<long long>(board.size());
        }
    }

    std::cout << "ORDRE";
    if (board.empty()) std::cout << " AUCUN";
    else for (int id : board) std::cout << ' ' << id;
    std::cout << '\n';
    std::cout << "OCCASIONS " << occasions << '\n';
    std::cout << "REPERCUTES " << repeatedActions << '\n';
    std::cout << "RECHERCHES " << searches << '\n';
    return 0;
}
