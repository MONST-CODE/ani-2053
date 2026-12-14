#include <iostream>
#include <map>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::map<std::string, long long> folders;
    long long rootFiles = 0;
    long long totalFiles = 0;
    std::string path;

    while (std::cin >> path) {
        ++totalFiles;
        const std::size_t slash = path.find('/');
        if (slash == std::string::npos) {
            ++rootFiles;
        } else {
            ++folders[path.substr(0, slash)];
        }
    }

    long long largest = 0;
    long long secondLargest = 0;
    std::string largestFolder;
    for (const auto& entry : folders) {
        if (entry.second > largest) {
            secondLargest = largest;
            largest = entry.second;
            largestFolder = entry.first;
        } else if (entry.second > secondLargest) {
            secondLargest = entry.second;
        }
        std::cout << entry.first << ' ' << entry.second << '\n';
    }

    const bool overflow = folders.size() >= 2 && largest >= 6 && largest >= 3 * secondLargest;
    std::cout << "RACINE " << rootFiles << '\n';
    std::cout << "DOSSIERS " << folders.size() << '\n';
    std::cout << "FICHIERS " << totalFiles << '\n';
    std::cout << "DEBORDE " << (overflow ? largestFolder : "AUCUN") << '\n';
    return 0;
}
