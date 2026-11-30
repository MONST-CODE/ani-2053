#include "NkRefAutosave.h"

#include <iostream>

namespace {

void report(int number, const char *description, bool passed, bool &allPassed) {
    std::cout << number << ' ' << description << ' ' << (passed ? "OK" : "ECHEC") << '\n';
    allPassed = allPassed && passed;
}

bool sameString(const nkentseu::NkString &left, const char *right) {
    return left == right;
}

} // namespace

int main() {
    using nkentseu::NkString;
    using nkentseu::float32;
    bool allPassed = true;

    // 1 — aucune modification : aucune sauvegarde, même après une heure.
    {
        nkref::NkRefAutosave autosave(60.0f);
        bool triggered = false;
        for (int i = 0; i < 3600; ++i) triggered = autosave.Tick(1.0f) || triggered;
        report(1, "sans_modification", !triggered, allPassed);
    }

    // 2 et 3 — même composant : 59 secondes ne suffisent pas, la 60e suffit.
    {
        nkref::NkRefAutosave autosave(60.0f);
        autosave.Touch();
        bool early = false;
        for (int i = 0; i < 59; ++i) early = autosave.Tick(1.0f) || early;
        report(2, "avant_intervalle", !early, allPassed);
        report(3, "a_intervalle", autosave.Tick(1.0f), allPassed);
    }

    // 4 et 5 — même composant : Saved remet les deux états à zéro, mais pas
    // le temps accumulé après la sauvegarde ; Touch ne repart pas de zéro.
    {
        nkref::NkRefAutosave autosave(60.0f);
        autosave.Touch();
        for (int i = 0; i < 60; ++i) (void)autosave.Tick(1.0f);
        autosave.Saved();
        bool afterSave = false;
        for (int i = 0; i < 120; ++i) afterSave = autosave.Tick(1.0f) || afterSave;
        report(4, "apres_sauvegarde_pas_de_repetition", !afterSave, allPassed);
        autosave.Touch();
        report(5, "premiere_modification_apres_longue_attente", autosave.Tick(0.0f), allPassed);
    }

    // 6 — Saved annule aussi une demande qui attendait.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        autosave.Saved();
        bool triggered = false;
        for (int i = 0; i < 100; ++i) triggered = autosave.Tick(1.0f) || triggered;
        report(6, "saved_annule_attente", !triggered, allPassed);
    }

    const NkString document("D:/planches/personnages.nkref");
    const NkString backup = nkref::NkRefAutosave::BackupPath(document);
    report(7, "secours_distinct_du_document", !(backup == document), allPassed);
    report(8, "secours_a_cote_du_document", backup.CStr() != nullptr &&
           backup.Size() > document.Size() && backup.CStr()[document.Size()] == '.', allPassed);
    const NkString unnamed = nkref::NkRefAutosave::BackupPath(NkString());
    report(9, "secours_planche_sans_nom", !unnamed.Empty() &&
           sameString(unnamed, "planche-sans-nom.nkref.auto"), allPassed);

    // 10 — delta négatif : il ne doit ni déclencher ni faire reculer le temps.
    {
        nkref::NkRefAutosave autosave(10.0f);
        autosave.Touch();
        const bool negativeTriggered = autosave.Tick(-5.0f);
        const bool tooEarly = autosave.Tick(9.0f);
        const bool atBoundary = autosave.Tick(1.0f);
        report(10, "delta_negatif_ignore", !negativeTriggered && !tooEarly && atBoundary, allPassed);
    }

    std::cout << (allPassed ? "TOUS LES TESTS PASSENT" : "DES TESTS ECHOUENT") << '\n';
    return allPassed ? 0 : 1;
}
