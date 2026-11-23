#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> expectedStack;
    std::vector<int> visibleStrokes;
    int nextStroke = 0;
    int operations = 0;
    int undoCount = 0;
    int correct = 0;
    int nothing = 0;
    int betrayed = 0;

    std::string op;
    while (std::cin >> op) {
        if (op == "ANNULE") {
            ++undoCount;
            std::string expected = "AUCUNE";
            if (!expectedStack.empty()) {
                expected = expectedStack.back();
                expectedStack.pop_back();
            }

            std::string obtained = "RIEN";
            if (!visibleStrokes.empty()) {
                obtained = "TRAIT " + std::to_string(visibleStrokes.back());
                visibleStrokes.pop_back();
            }

            const bool isCorrect =
                (expected == "AUCUNE" && obtained == "RIEN") || expected == obtained;
            const char* verdict = nullptr;
            if (isCorrect) {
                verdict = "JUSTE";
                ++correct;
            } else if (obtained == "RIEN") {
                verdict = "RIEN";
                ++nothing;
            } else {
                verdict = "TRAHI";
                ++betrayed;
            }

            std::cout << "ANNULE " << undoCount << " ATTENDU " << expected
                      << " OBTENU " << obtained << " " << verdict << '\n';
            continue;
        }

        ++operations;
        if (op == "DEPOSE" || op == "DEPLACE" || op == "SUPPRIME" || op == "MIROIR") {
            std::string name;
            std::cin >> name;
            expectedStack.push_back(op + " " + name);
        } else if (op == "RANGE") {
            expectedStack.push_back("RANGE");
        } else if (op == "TRAIT") {
            ++nextStroke;
            visibleStrokes.push_back(nextStroke);
            expectedStack.push_back("TRAIT " + std::to_string(nextStroke));
        } else if (op == "EFFACE") {
            visibleStrokes.clear();
            expectedStack.push_back("EFFACE");
        }
    }

    std::cout << "JUSTES " << correct << '\n'
              << "RIENS " << nothing << '\n'
              << "TRAHIS " << betrayed << '\n'
              << "ANNULABLES " << nextStroke << " SUR " << operations << '\n';
    return 0;
}
