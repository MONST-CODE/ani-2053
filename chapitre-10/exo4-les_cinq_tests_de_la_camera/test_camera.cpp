#include <cmath>
#include <iostream>
#include "NkRef/NkRefView.h"

static bool near(float a, float b, float epsilon = 0.001f) {
    return std::fabs(a - b) <= epsilon;
}

static bool aller_retour() {
    nkref::NkRefView view;
    view.center = {13.0f, -7.0f};
    view.zoom = 2.5f;
    const nkentseu::math::NkVec2f viewport{800.0f, 600.0f};
    const nkentseu::math::NkVec2f pixel{123.5f, 421.25f};
    const auto world = view.PixelToWorld(pixel, viewport);
    const auto returned = view.WorldToPixel(world, viewport);
    return near(returned.x, pixel.x) && near(returned.y, pixel.y);
}

static bool point_fixe() {
    nkref::NkRefView view;
    view.center = {-25.0f, 14.0f};
    view.zoom = 0.75f;
    const nkentseu::math::NkVec2f viewport{1024.0f, 768.0f};
    const nkentseu::math::NkVec2f pixel{137.0f, 211.0f};
    const auto before = view.PixelToWorld(pixel, viewport);
    view.ZoomAtPixel(1.7f, pixel, viewport);
    const auto after = view.PixelToWorld(pixel, viewport);
    return near(before.x, after.x) && near(before.y, after.y);
}

static bool bornes() {
    nkref::NkRefView view;
    const nkentseu::math::NkVec2f viewport{800.0f, 600.0f};
    const nkentseu::math::NkVec2f cursor{120.0f, 140.0f};
    view.ZoomAtPixel(1000.0f, cursor, viewport);
    const bool upper = near(view.zoom, nkref::NkRefView::kZoomMax);
    view.ZoomAtPixel(0.00001f, cursor, viewport);
    const bool lower = near(view.zoom, nkref::NkRefView::kZoomMin);
    return upper && lower;
}

static bool grille() {
    nkref::NkRefView view;
    view.zoom = 1.0f;
    const float before = view.GridSpacing(32.0f);
    view.zoom = 0.5f;
    const float after = view.GridSpacing(32.0f);
    return after >= before;
}

static bool origine() {
    nkref::NkRefView view;
    const nkentseu::math::NkVec2f viewport{800.0f, 600.0f};
    view.ZoomAtPixel(2.0f, {100.0f, 200.0f}, viewport);
    view.PanByPixels(31.0f, -17.0f);
    view.Reset();
    return near(view.center.x, 0.0f) && near(view.center.y, 0.0f) && near(view.zoom, 1.0f);
}

int main() {
    // Vérification visible dans main : ces deux méthodes publiques sont bien utilisées.
    nkref::NkRefView entryProbe;
    const nkentseu::math::NkVec2f probeViewport{800.0f, 600.0f};
    entryProbe.ZoomAtPixel(1.25f, {200.0f, 150.0f}, probeViewport);
    if (!(entryProbe.GridSpacing(24.0f) > 0.0f)) return 2;

    int failed = 0;
    const auto run = [&](const char* name, bool (*test)()) {
        const bool ok = test();
        std::cout << "TEST " << name << " : " << (ok ? "OK" : "ECHEC") << '\n';
        if (!ok) ++failed;
    };
    run("aller_retour", aller_retour);
    run("point_fixe", point_fixe);
    run("bornes", bornes);
    run("grille", grille);
    run("origine", origine);
    return failed == 0 ? 0 : 1;
}
