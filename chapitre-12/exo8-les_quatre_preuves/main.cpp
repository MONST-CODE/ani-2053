#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string token;
    long long warningsBefore = 0;
    long long warningsAfter = 0;
    if (!(std::cin >> token >> warningsBefore >> warningsAfter) || token != "AVERTISSEMENTS") return 0;

    long long testTotal = 0;
    long long testFailures = 0;
    if (!(std::cin >> token >> testTotal >> testFailures) || token != "TESTS") return 0;

    int height = 0;
    int width = 0;
    if (!(std::cin >> token >> height >> width) || token != "CAPTURES" || height < 1 || width < 1) return 0;

    std::vector<std::string> before(static_cast<std::size_t>(height));
    std::vector<std::string> after(static_cast<std::size_t>(height));
    for (std::string &row : before) std::cin >> row;
    for (std::string &row : after) std::cin >> row;

    std::string usage;
    if (!(std::cin >> token >> usage) || token != "USAGE") return 0;

    int cost = 0;
    int failedStep = 0;
    std::vector<std::string> results(4);

    // 1 — Compilation (30 s), accept a reduction in warning count.
    cost += 30;
    if (warningsAfter <= warningsBefore) {
        results[0] = "1 COMPILATION OK";
    } else {
        results[0] = "1 COMPILATION ECHEC +" + std::to_string(warningsAfter - warningsBefore);
        failedStep = 1;
    }

    // 2 — Tests (60 s). Zero tests is not evidence.
    if (failedStep == 0) {
        cost += 60;
        if (testTotal == 0) {
            results[1] = "2 TESTS ECHEC AUCUN_TEST";
            failedStep = 2;
        } else if (testFailures > 0) {
            results[1] = "2 TESTS ECHEC " + std::to_string(testFailures);
            failedStep = 2;
        } else {
            results[1] = "2 TESTS OK " + std::to_string(testTotal);
        }
    } else {
        results[1] = "2 TESTS NON_JOUEE";
    }

    // 3 — Pixel comparison (180 s); count all different pixels and remember
    // the first in row-major order (1-based coordinates).
    if (failedStep == 0) {
        cost += 180;
        long long differences = 0;
        int firstLine = 0;
        int firstColumn = 0;
        for (int row = 0; row < height; ++row) {
            for (int column = 0; column < width; ++column) {
                if (before[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] !=
                    after[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)]) {
                    ++differences;
                    if (firstLine == 0) {
                        firstLine = row + 1;
                        firstColumn = column + 1;
                    }
                }
            }
        }
        if (differences == 0) {
            results[2] = "3 CAPTURES OK";
        } else {
            results[2] = "3 CAPTURES ECHEC " + std::to_string(differences) + ' ' +
                         std::to_string(firstLine) + ' ' + std::to_string(firstColumn);
            failedStep = 3;
        }
    } else {
        results[2] = "3 CAPTURES NON_JOUEE";
    }

    // 4 — Ten minutes of outside use (600 s).
    if (failedStep == 0) {
        cost += 600;
        if (usage == "RAS") {
            results[3] = "4 USAGE OK";
        } else {
            results[3] = "4 USAGE ECHEC";
            failedStep = 4;
        }
    } else {
        results[3] = "4 USAGE NON_JOUEE";
    }

    for (const std::string &result : results) std::cout << result << '\n';
    std::cout << "COUT " << cost << '\n';
    if (failedStep == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << failedStep << '\n';
    }
    return 0;
}
