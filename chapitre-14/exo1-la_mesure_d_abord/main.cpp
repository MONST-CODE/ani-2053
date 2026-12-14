#include <iostream>
#include <set>
#include <string>

static long long roundedRatio(long long numerator, long long denominator) {
    long long quotient = numerator / denominator;
    const long long remainder = numerator % denominator;
    if (remainder >= denominator - remainder) {
        ++quotient;
    }
    return quotient;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long files = 0;
    long long rules = 0;
    long long glue = 0;
    std::set<std::string> directories;

    for (long long i = 0; i < n; ++i) {
        std::string path;
        long long lines = 0;
        std::string kind;
        if (!(std::cin >> path >> lines >> kind)) {
            return 0;
        }
        if (kind == "PROJET") {
            continue;
        }
        if (kind != "REGLES" && kind != "GLUE") {
            continue;
        }

        ++files;
        if (kind == "REGLES") {
            rules += lines;
        } else {
            glue += lines;
        }

        const std::size_t slash = path.find_last_of('/');
        directories.insert(slash == std::string::npos ? "." : path.substr(0, slash));
    }

    std::string ratio;
    if (rules == 0 && glue == 0) {
        ratio = "AUCUN";
    } else if (rules == 0) {
        ratio = "SANS_REGLES";
    } else if (glue == 0) {
        ratio = "SANS_GLUE";
    } else if (glue >= rules) {
        ratio = "1:" + std::to_string(roundedRatio(glue, rules));
    } else {
        ratio = std::to_string(roundedRatio(rules, glue)) + ":1";
    }

    const long long totalLines = rules + glue;
    const std::string reading = files == 0 ? "AUCUNE"
                                : directories.size() >= 2 ? "PAR_DOSSIERS"
                                                          : "BOUT_EN_BOUT";

    std::cout << "FICHIERS " << files << '\n';
    std::cout << "LIGNES " << totalLines << '\n';
    std::cout << "REGLES " << rules << '\n';
    std::cout << "GLUE " << glue << '\n';
    std::cout << "RAPPORT " << ratio << '\n';
    std::cout << "DOSSIERS " << directories.size() << '\n';
    std::cout << "LECTURE " << reading << '\n';
    return 0;
}
