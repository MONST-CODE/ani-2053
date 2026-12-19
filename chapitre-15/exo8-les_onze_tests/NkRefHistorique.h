#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

// L'historique ne connaît que le modèle : ni texture, ni fenêtre, ni fichier.
// Une copie des items suffit pour les gestes de planche ; les traits de crayon
// restent volontairement hors de cet instantané.
class NkRefHistorique {
    public:
        explicit NkRefHistorique(nkentseu::uint32 profondeur = 50)
            : mProfondeur(profondeur == 0 ? 1 : profondeur) {}

        // À appeler avant la première modification d'un geste.
        // Le même numéro fusionne les événements successifs d'un glisser.
        void Avant(const NkRefBoard &planche, nkentseu::uint32 geste = 0) {
            if (geste != 0 && geste == mDernierGeste && !mPasses.Empty()) {
                return;
            }

            mDernierGeste = geste;
            mPasses.PushBack(Capturer(planche));
            mFuturs.Clear();
            while (mPasses.Size() > mProfondeur) {
                mPasses.RemoveAt(0); // On retire le plus ancien, jamais le dernier.
            }
        }

        void FinDuGeste() noexcept {
            mDernierGeste = 0;
        }

        bool PeutAnnuler() const noexcept {
            return !mPasses.Empty();
        }

        bool PeutRefaire() const noexcept {
            return !mFuturs.Empty();
        }

        bool Annuler(NkRefBoard &planche) {
            if (mPasses.Empty()) return false;

            mFuturs.PushBack(Capturer(planche));
            const Instantane precedent = mPasses.Back();
            mPasses.PopBack();
            Restaurer(planche, precedent);
            mDernierGeste = 0;
            return true;
        }

        bool Refaire(NkRefBoard &planche) {
            if (mFuturs.Empty()) return false;

            mPasses.PushBack(Capturer(planche));
            const Instantane suivant = mFuturs.Back();
            mFuturs.PopBack();
            Restaurer(planche, suivant);
            mDernierGeste = 0;
            return true;
        }

        void Vider() noexcept {
            mPasses.Clear();
            mFuturs.Clear();
            mDernierGeste = 0;
        }

    private:
        struct Instantane {
            nkentseu::NkVector<NkRefItem> items;
            nkentseu::int32 active = -1;

            explicit Instantane(const NkRefBoard &planche)
                : items(planche.items), active(planche.active) {}
        };

        static Instantane Capturer(const NkRefBoard &planche) {
            return Instantane(planche);
        }

        static void Restaurer(NkRefBoard &planche, const Instantane &instantane) {
            planche.items = instantane.items;
            planche.active = instantane.active;
        }

        nkentseu::NkVector<Instantane> mPasses;
        nkentseu::NkVector<Instantane> mFuturs;
        nkentseu::uint32 mProfondeur;
        nkentseu::uint32 mDernierGeste = 0;
};

} // namespace nkref
