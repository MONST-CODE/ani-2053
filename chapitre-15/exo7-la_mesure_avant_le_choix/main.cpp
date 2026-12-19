#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t taille = 0, profondeur = 0, budget = 0;
    if (!(std::cin >> taille >> profondeur >> budget)) return 0;

    const std::uint64_t parElement = taille * profondeur;
    const std::uint64_t seuil = budget / parElement;
    const std::uint64_t uniteMio = 1048576;
    std::uint64_t planches = 0;

    std::uint64_t n = 0;
    while (std::cin >> n) {
        const std::uint64_t cout = parElement * n;
        // L'arrondi entier ajoute une demi-unité avant la division : 0,125 devient 0,13.
        const std::uint64_t centiemes = (cout * 100 + uniteMio / 2) / uniteMio;
        std::cout << n << " COUT " << cout << " MIO "
                  << (centiemes / 100) << '.';
        if (centiemes % 100 < 10) std::cout << '0';
        std::cout << (centiemes % 100) << " VERDICT "
                  << (cout <= budget ? "INSTANTANE" : "INVERSE") << '\n';
        ++planches;
    }

    std::cout << "PLANCHES " << planches << '\n';
    std::cout << "PAR_ELEMENT " << parElement << '\n';
    std::cout << "SEUIL " << seuil << '\n';
    return 0;
}
