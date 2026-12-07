#include "NkRenderer2DTypes.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdint>

using nkentseu::float32;

namespace {

struct Mesure {
    float32 ecartMax = 0.0f;
    unsigned long long exacts = 0;
    unsigned long long total = 0;
};

Mesure mesurer(const int largeur, const int hauteur, const float32 tailleVueX,
               const float32 tailleVueY) {
    nkentseu::renderer::NkView2D vue{};
    vue.center = {static_cast<float32>(largeur) * 0.5f,
                  static_cast<float32>(hauteur) * 0.5f};
    vue.size = {tailleVueX, tailleVueY};

    float32 matrice[16]{};
    vue.ToProjectionMatrix(matrice);

    Mesure resultat;
    resultat.total = static_cast<unsigned long long>(largeur + 1) *
                     static_cast<unsigned long long>(hauteur + 1);

    for (int y = 0; y <= hauteur; ++y) {
        for (int x = 0; x <= largeur; ++x) {
            const float32 fx = static_cast<float32>(x);
            const float32 fy = static_cast<float32>(y);
            const float32 nx = matrice[0] * fx + matrice[4] * fy + matrice[12];
            const float32 ny = matrice[1] * fx + matrice[5] * fy + matrice[13];
            const float32 px = (nx + 1.0f) * 0.5f * static_cast<float32>(largeur);
            const float32 py = (1.0f - ny) * 0.5f * static_cast<float32>(hauteur);
            const float32 ecart = std::max(std::fabs(px - fx), std::fabs(py - fy));
            resultat.ecartMax = std::max(resultat.ecartMax, ecart);
            if (ecart == 0.0f) {
                ++resultat.exacts;
            }
        }
    }
    return resultat;
}

void afficher(const int largeur, const int hauteur, const Mesure& mesure, bool& toutPasse) {
    const bool ok = mesure.ecartMax < 0.001f;
    toutPasse = toutPasse && ok;
    std::printf("identite %dx%d : ecart max %.9g pixel, %llu exacts sur %llu %s\n",
                largeur, hauteur, static_cast<double>(mesure.ecartMax),
                mesure.exacts, mesure.total, ok ? "OK" : "ECHEC");
}

} // namespace

int main() {
    bool toutPasse = true;
    afficher(800, 600, mesurer(800, 600, 800.0f, 600.0f), toutPasse);
    afficher(1280, 720, mesurer(1280, 720, 1280.0f, 720.0f), toutPasse);
    afficher(1920, 1080, mesurer(1920, 1080, 1920.0f, 1080.0f), toutPasse);
    afficher(333, 217, mesurer(333, 217, 333.0f, 217.0f), toutPasse);

    const Mesure zoom = mesurer(800, 600, 400.0f, 300.0f);
    const bool temoinOk = zoom.ecartMax > 1.0f;
    toutPasse = toutPasse && temoinOk;
    std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
                static_cast<double>(zoom.ecartMax), temoinOk ? "OK" : "ECHEC");
    std::puts(toutPasse ? "TOUS LES TESTS PASSENT" : "AU MOINS UN TEST ECHOUE");
    return toutPasse ? 0 : 1;
}
