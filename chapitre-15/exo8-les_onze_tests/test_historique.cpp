#include "NkRefHistorique.h"

#include <iostream>

namespace {

bool Verifier(int numero, bool ok) {
    std::cout << numero << ' ' << (ok ? "OK" : "ECHEC") << '\n';
    return ok;
}

void AjouterUneImage(nkref::NkRefBoard &planche) {
    planche.AddItem(nkentseu::math::NkVec2f{10.0f, 20.0f}, 64, 48, nkentseu::NkString());
    planche.Select(0, false);
}

bool MemePosition(const nkref::NkRefBoard &planche, float x, float y) {
    return planche.items.Size() == 1 && planche.items[0].pos.x == x && planche.items[0].pos.y == y;
}

} // namespace

int main() {
    bool tousPassent = true;

    // 1. Un document neuf n'a rien à annuler.
    nkref::NkRefBoard planche;
    nkref::NkRefHistorique historique;
    tousPassent &= Verifier(1, !historique.PeutAnnuler() && !historique.Annuler(planche));

    // 2. La suppression est bien appliquée après la prise d'instantané.
    AjouterUneImage(planche);
    historique.Avant(planche);
    nkentseu::NkVector<nkentseu::int32> supprimes;
    planche.RemoveSelected(supprimes);
    tousPassent &= Verifier(2, planche.items.Empty() && supprimes.Size() == 1);

    // 3. Annuler remet l'image et l'index actif à leur état précédent.
    const bool annuleSuppression = historique.Annuler(planche);
    tousPassent &= Verifier(3, annuleSuppression && planche.items.Size() == 1 && planche.active == 0);

    // 4. Refaire réapplique la suppression.
    const bool refaitSuppression = historique.Refaire(planche);
    tousPassent &= Verifier(4, refaitSuppression && planche.items.Empty());

    // 5. Une annulation crée bien un futur disponible.
    const bool secondeAnnulation = historique.Annuler(planche);
    tousPassent &= Verifier(5, secondeAnnulation && historique.PeutRefaire() && planche.items.Size() == 1);

    // 6. Une nouvelle modification après l'annulation rend l'ancien futur inaccessible.
    historique.Avant(planche);
    planche.MoveSelected(nkentseu::math::NkVec2f{3.0f, 0.0f});
    tousPassent &= Verifier(6, !historique.PeutRefaire() && MemePosition(planche, 13.0f, 20.0f));

    // 7 et 8. Cent déplacements portant le même identifiant ne font qu'un geste.
    historique.Vider();
    planche.items[0].pos = {10.0f, 20.0f};
    for (int i = 0; i < 100; ++i) {
        historique.Avant(planche, 42);
        planche.MoveSelected(nkentseu::math::NkVec2f{1.0f, 0.0f});
    }
    historique.FinDuGeste();
    const bool uneAnnulation = historique.Annuler(planche);
    tousPassent &= Verifier(7, uneAnnulation && !historique.PeutAnnuler());
    tousPassent &= Verifier(8, MemePosition(planche, 10.0f, 20.0f));

    // 9. Deux identifiants différents donnent deux étapes d'annulation.
    historique.Vider();
    historique.Avant(planche, 51);
    planche.MoveSelected(nkentseu::math::NkVec2f{5.0f, 0.0f});
    historique.FinDuGeste();
    historique.Avant(planche, 52);
    planche.MoveSelected(nkentseu::math::NkVec2f{0.0f, 7.0f});
    historique.FinDuGeste();
    const bool retourDeuxieme = historique.Annuler(planche);
    const bool retourPremier = historique.Annuler(planche);
    tousPassent &= Verifier(9, retourDeuxieme && retourPremier && MemePosition(planche, 10.0f, 20.0f));

    // 10. Avec une profondeur de trois, les deux plus vieux états sont oubliés.
    nkref::NkRefBoard plancheBorne;
    AjouterUneImage(plancheBorne);
    nkref::NkRefHistorique borne(3);
    for (nkentseu::uint32 geste = 1; geste <= 5; ++geste) {
        borne.Avant(plancheBorne, geste);
        plancheBorne.MoveSelected(nkentseu::math::NkVec2f{1.0f, 0.0f});
        borne.FinDuGeste();
    }
    const bool u1 = borne.Annuler(plancheBorne);
    const bool u2 = borne.Annuler(plancheBorne);
    const bool u3 = borne.Annuler(plancheBorne);
    const bool u4 = borne.Annuler(plancheBorne);
    tousPassent &= Verifier(10, u1 && u2 && u3 && !u4 && MemePosition(plancheBorne, 12.0f, 20.0f));

    // 11. Annuler puis refaire restitue les propriétés du modèle à l'identique.
    nkref::NkRefHistorique allerRetour;
    plancheBorne.items[0].scale = 1.5f;
    plancheBorne.items[0].rotationDeg = 30.0f;
    plancheBorne.items[0].mirrorX = true;
    const auto avant = plancheBorne.items[0];
    allerRetour.Avant(plancheBorne, 77);
    plancheBorne.MoveSelected(nkentseu::math::NkVec2f{8.0f, -2.0f});
    plancheBorne.items[0].scale = 2.0f;
    plancheBorne.items[0].rotationDeg = 45.0f;
    plancheBorne.items[0].mirrorX = false;
    allerRetour.FinDuGeste();
    const bool a = allerRetour.Annuler(plancheBorne);
    const bool b = allerRetour.Refaire(plancheBorne);
    const auto &apres = plancheBorne.items[0];
    const bool exact = a && b && plancheBorne.active == 0 &&
                       apres.pos.x == avant.pos.x + 8.0f && apres.pos.y == avant.pos.y - 2.0f &&
                       apres.scale == 2.0f && apres.rotationDeg == 45.0f && !apres.mirrorX &&
                       apres.id == avant.id && apres.opacity == avant.opacity &&
                       apres.mirrorY == avant.mirrorY && apres.texW == avant.texW &&
                       apres.texH == avant.texH && apres.selected == avant.selected;
    tousPassent &= Verifier(11, exact);

    if (tousPassent) std::cout << "TOUS LES TESTS PASSENT\n";
    return tousPassent ? 0 : 1;
}
