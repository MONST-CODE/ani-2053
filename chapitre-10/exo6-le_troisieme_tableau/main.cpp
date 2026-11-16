#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> readNames(const std::string& line) {
    std::istringstream in(line);
    std::string first;
    in >> first;
    std::vector<std::string> names;
    std::string name;
    while (in >> name) {
        if (name == "textures" || name == "sources") names.push_back(name);
    }
    return names;
}

static void removeAtIfPresent(std::vector<std::string>& values, int index) {
    if (index >= 0 && static_cast<std::size_t>(index) < values.size())
        values.erase(values.begin() + index);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string addLine, removeLine, swapLine;
    if (!std::getline(std::cin, addLine)) return 0;
    if (!std::getline(std::cin, removeLine)) return 0;
    if (!std::getline(std::cin, swapLine)) return 0;

    const auto addTargets = readNames(addLine);
    const auto removeTargets = readNames(removeLine);
    const auto swapTargets = readNames(swapLine);

    std::vector<std::string> model, textures, sources;
    int n = 0;
    std::cin >> n;
    for (int op = 0; op < n; ++op) {
        std::string command;
        std::cin >> command;
        if (command == "AJOUTE") {
            std::string name;
            std::cin >> name;
            model.push_back(name);
            if (std::find(addTargets.begin(), addTargets.end(), "textures") != addTargets.end()) textures.push_back(name);
            if (std::find(addTargets.begin(), addTargets.end(), "sources") != addTargets.end()) sources.push_back(name);
        } else if (command == "SUPPRIME") {
            int count = 0;
            std::cin >> count;
            std::vector<int> indices(count);
            for (int& index : indices) std::cin >> index;
            for (auto it = indices.rbegin(); it != indices.rend(); ++it) {
                removeAtIfPresent(model, *it);
                if (std::find(removeTargets.begin(), removeTargets.end(), "textures") != removeTargets.end()) removeAtIfPresent(textures, *it);
                if (std::find(removeTargets.begin(), removeTargets.end(), "sources") != removeTargets.end()) removeAtIfPresent(sources, *it);
            }
        } else if (command == "MONTE" || command == "DESCEND") {
            int index = 0;
            std::cin >> index;
            const int neighbor = command == "MONTE" ? index + 1 : index - 1;
            if (index >= 0 && neighbor >= 0
                && static_cast<std::size_t>(index) < model.size()
                && static_cast<std::size_t>(neighbor) < model.size()) {
                std::swap(model[static_cast<std::size_t>(index)], model[static_cast<std::size_t>(neighbor)]);
                if (std::find(swapTargets.begin(), swapTargets.end(), "textures") != swapTargets.end()
                    && static_cast<std::size_t>(std::max(index, neighbor)) < textures.size())
                    std::swap(textures[static_cast<std::size_t>(index)], textures[static_cast<std::size_t>(neighbor)]);
                if (std::find(swapTargets.begin(), swapTargets.end(), "sources") != swapTargets.end()
                    && static_cast<std::size_t>(std::max(index, neighbor)) < sources.size())
                    std::swap(sources[static_cast<std::size_t>(index)], sources[static_cast<std::size_t>(neighbor)]);
            }
        }
    }

    const std::size_t length = std::max(model.size(), std::max(textures.size(), sources.size()));
    int shifted = 0;
    for (std::size_t i = 0; i < length; ++i) {
        const bool hasModel = i < model.size();
        const bool hasTexture = i < textures.size();
        const bool hasSource = i < sources.size();
        const std::string m = hasModel ? model[i] : "-";
        const std::string t = hasTexture ? textures[i] : "-";
        const std::string s = hasSource ? sources[i] : "-";
        if (!hasModel || !hasTexture || !hasSource || m != t || m != s) ++shifted;
        std::cout << i << ' ' << m << ' ' << t << ' ' << s << '\n';
    }
    std::cout << "DECALES " << shifted << '\n';
    return 0;
}
