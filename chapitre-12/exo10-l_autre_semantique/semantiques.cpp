#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <iostream>

int main() {
    using nkentseu::float32;

    nkref::NkRefAutosave sinceSave(60.0f);
    nkref::NkRefAutosaveModif sinceChange(60.0f);
    for (int i = 0; i < 600; ++i) {
        (void)sinceSave.Tick(1.0f);
        (void)sinceChange.Tick(1.0f);
    }
    sinceSave.Touch();
    sinceChange.Touch();
    const bool saveSemanticsDistinguishes = sinceSave.Tick(1.0f);
    const bool modificationSemanticsDistinguishes = sinceChange.Tick(1.0f);
    std::cout << "distingue : sauvegarde " << (saveSemanticsDistinguishes ? "OK" : "ECHEC")
              << ", modification " << (modificationSemanticsDistinguishes ? "OK" : "ECHEC") << '\n';

    // Scénario déjeuner : Touch juste avant l'appel 150, sortie après 170.
    nkref::NkRefAutosave saveBased(60.0f);
    nkref::NkRefAutosaveModif changeBased(60.0f);
    int saveBackup = 0;
    int changeBackup = 0;
    for (int call = 1; call <= 3600; ++call) {
        if (call == 150) {
            saveBased.Touch();
            changeBased.Touch();
        }
        if (saveBackup == 0 && saveBased.Tick(1.0f)) {
            saveBackup = call;
            saveBased.Saved();
        }
        if (changeBackup == 0 && changeBased.Tick(1.0f)) {
            changeBackup = call;
            changeBased.Saved();
        }
    }

    const int saveWindow = saveBackup - 150;
    const int changeWindow = changeBackup - 150;
    std::cout << "depuis la sauvegarde : touche 150, secours " << saveBackup
              << ", fenetre " << saveWindow << ", avant le depart : "
              << (saveBackup <= 170 ? "oui" : "non") << '\n';
    std::cout << "depuis la modification : touche 150, secours " << changeBackup
              << ", fenetre " << changeWindow << ", avant le depart : "
              << (changeBackup <= 170 ? "oui" : "non") << '\n';
    return (saveSemanticsDistinguishes && !modificationSemanticsDistinguishes &&
            saveBackup == 150 && changeBackup == 209) ? 0 : 1;
}
