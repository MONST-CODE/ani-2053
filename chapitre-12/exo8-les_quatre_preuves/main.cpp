
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr int COMPILATION_COST = 30;
constexpr int TESTS_COST = 60;
constexpr int CAPTURES_COST = 180;
constexpr int USAGE_COST = 600;

struct CaptureResult {
    std::size_t differences = 0;
    std::size_t firstLine = 0;
    std::size_t firstColumn = 0;
};

CaptureResult compareCaptures(
    const std::vector<std::string>& before,
    const std::vector<std::string>& after,
    std::size_t height,
    std::size_t width
) {
    CaptureResult result;

    for (std::size_t line = 0; line < height; ++line) {
        for (std::size_t column = 0; column < width; ++column) {
            if (before[line][column] == after[line][column]) {
                continue;
            }

            ++result.differences;

            if (result.firstLine == 0) {
                result.firstLine = line + 1;
                result.firstColumn = column + 1;
            }
        }
    }

    return result;
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string label;

    long long warningsBefore = 0;
    long long warningsAfter = 0;

    if (!(std::cin >> label >> warningsBefore >> warningsAfter)) {
        return 0;
    }

    long long testTotal = 0;
    long long testFailures = 0;

    if (!(std::cin >> label >> testTotal >> testFailures)) {
        return 0;
    }

    std::size_t height = 0;
    std::size_t width = 0;

    if (!(std::cin >> label >> height >> width)) {
        return 0;
    }

    // Lire intégralement les deux captures avant de jouer les preuves.
    std::vector<std::string> before(height);
    std::vector<std::string> after(height);

    for (std::string& row : before) {
        std::cin >> row;
    }

    for (std::string& row : after) {
        std::cin >> row;
    }

    std::string usage;

    if (!(std::cin >> label >> usage)) {
        return 0;
    }

    std::array<std::string, 4> results;
    int totalCost = 0;
    int failedProof = 0;

    // PREUVE 1 : compilation.
    totalCost += COMPILATION_COST;

    if (warningsAfter <= warningsBefore) {
        results[0] = "1 COMPILATION OK";
    } else {
        const long long newWarnings =
            warningsAfter - warningsBefore;

        results[0] =
            "1 COMPILATION ECHEC +" +
            std::to_string(newWarnings);

        failedProof = 1;
    }

    // PREUVE 2 : tests.
    if (failedProof == 0) {
        totalCost += TESTS_COST;

        if (testTotal == 0) {
            results[1] = "2 TESTS ECHEC AUCUN_TEST";
            failedProof = 2;
        } else if (testFailures > 0) {
            results[1] =
                "2 TESTS ECHEC " +
                std::to_string(testFailures);

            failedProof = 2;
        } else {
            results[1] =
                "2 TESTS OK " +
                std::to_string(testTotal);
        }
    } else {
        results[1] = "2 TESTS NON_JOUEE";
    }

    // PREUVE 3 : comparaison des captures.
    if (failedProof == 0) {
        totalCost += CAPTURES_COST;

        const CaptureResult comparison =
            compareCaptures(before, after, height, width);

        if (comparison.differences == 0) {
            results[2] = "3 CAPTURES OK";
        } else {
            results[2] =
                "3 CAPTURES ECHEC " +
                std::to_string(comparison.differences) + " " +
                std::to_string(comparison.firstLine) + " " +
                std::to_string(comparison.firstColumn);

            failedProof = 3;
        }
    } else {
        results[2] = "3 CAPTURES NON_JOUEE";
    }

    // PREUVE 4 : dix minutes d'utilisation.
    if (failedProof == 0) {
        totalCost += USAGE_COST;

        if (usage == "RAS") {
            results[3] = "4 USAGE OK";
        } else {
            results[3] = "4 USAGE ECHEC";
            failedProof = 4;
        }
    } else {
        results[3] = "4 USAGE NON_JOUEE";
    }

    // Résultat final : exactement quatre lignes de preuves.
    for (const std::string& result : results) {
        std::cout << result << '\n';
    }

    std::cout << "COUT " << totalCost << '\n';

    if (failedProof == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << failedProof << '\n';
    }

    return 0;
}
