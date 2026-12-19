#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;

    int format = 0, exportateur = 0, chargeur = 0, inexpliques = 0;
    int aVerifier = 0, questions = 0, chargeurHorsCause = 0;

    for (int i = 0; i < n; ++i) {
        std::string propriete, r1, r2, r3;
        std::cin >> propriete >> r1 >> r2 >> r3;

        std::string cause, action;
        int posees = 0;

        // On avance dans l'ordre du diagnostic et on s'arrête dès qu'une réponse tranche.
        ++posees; // Première question : le format peut-il porter cette propriété ?
        if (r1 == "NON") {
            cause = "FORMAT";
            action = "CHANGER_DE_FORMAT";
            ++format;
            ++chargeurHorsCause;
        } else if (r1 == "?") {
            cause = "A_VERIFIER";
            action = "LIRE_LA_NORME";
            ++aVerifier;
        } else {
            ++posees; // Deuxième question : l'exportateur l'a-t-il réellement écrite ?
            if (r2 == "NON") {
                cause = "EXPORTATEUR";
                action = "PARLER_A_L_ARTISTE";
                ++exportateur;
                ++chargeurHorsCause;
            } else if (r2 == "?") {
                cause = "A_VERIFIER";
                action = "OUVRIR_LES_OCTETS";
                ++aVerifier;
            } else {
                ++posees; // Troisième question : le chargeur sait-il la lire ?
                if (r3 == "NON") {
                    cause = "CHARGEUR";
                    action = "CORRIGER_LE_CHARGEUR";
                    ++chargeur;
                } else if (r3 == "?") {
                    cause = "A_VERIFIER";
                    action = "LIRE_LE_CHARGEUR";
                    ++aVerifier;
                } else {
                    cause = "INEXPLIQUE";
                    action = "CHERCHER_AILLEURS";
                    ++inexpliques;
                }
            }
        }

        questions += posees;
        std::cout << propriete << ' ' << cause << ' ' << action << ' ' << posees << '\n';
    }

    std::cout << "FORMAT " << format << '\n';
    std::cout << "EXPORTATEUR " << exportateur << '\n';
    std::cout << "CHARGEUR " << chargeur << '\n';
    std::cout << "INEXPLIQUE " << inexpliques << '\n';
    std::cout << "A_VERIFIER " << aVerifier << '\n';
    std::cout << "QUESTIONS " << questions << '\n';
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << chargeurHorsCause << '\n';
    return 0;
}
