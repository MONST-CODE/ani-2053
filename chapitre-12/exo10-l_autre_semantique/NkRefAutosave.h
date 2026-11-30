#pragma once

#include "NKCore/NkTypes.h"
#include "NKContainers/String/NkString.h"

namespace nkref {

using nkentseu::float32;
using nkentseu::NkString;

// Composant pur : il décide quand un secours est nécessaire, mais n'effectue
// aucune écriture et ne connaît ni fenêtre, ni disque, ni horloge système.
class NkRefAutosave {
public:
    explicit NkRefAutosave(float32 intervalSeconds = 60.0f) noexcept
        : mInterval(intervalSeconds > 0.0f ? intervalSeconds : 1.0f) {}

    void Touch() noexcept {
        mChanged = true;
    }

    bool Tick(float32 dt) noexcept {
        // Un delta nul ou négatif ne fait pas reculer l'horloge logique.
        if (dt > 0.0f) {
            mElapsed += dt;
        }
        return mChanged && mElapsed >= mInterval;
    }

    void Saved() noexcept {
        mChanged = false;
        mElapsed = 0.0f;
    }

    static NkString BackupPath(const NkString &document) {
        if (document.Empty()) {
            return NkString("planche-sans-nom.nkref.auto");
        }
        NkString backup(document);
        backup += ".auto";
        return backup;
    }

private:
    float32 mInterval;
    float32 mElapsed = 0.0f;
    bool mChanged = false;
};

} // namespace nkref
