#include "NKRenderer/Mesh/NkDAELoader.h"

#include <iostream>

int main() {
    // Les deux fichiers ont la même géométrie ; seule la convention d'axe change.
    const char *fichiers[] = {"zup.dae", "yup.dae"};

    for (const char *nom : fichiers) {
        nkentseu::renderer::NkGLTFMeshData maillage;
        if (!nkentseu::renderer::LoadDAE(nkentseu::NkString(nom), maillage)) {
            std::cout << nom << " : REFUSE\n";
            continue;
        }

        std::cout << nom << " : " << maillage.vertices.Size() << " sommets\n";
        for (nkentseu::uint32 i = 0; i < maillage.vertices.Size(); ++i) {
            const auto &p = maillage.vertices[i].pos;
            std::cout << '(' << p.x << ", " << p.y << ", " << p.z << ")\n";
        }
    }
    return 0;
}
