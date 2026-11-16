#include <iostream>
#include <vector>
#include <utility>
#include "NkRef/NkRefFile.h"

int main() {
    nkref::NkRefBoard board;

    nkref::NkRefItem first;
    first.id = 41;
    first.pos = {12.5f, -40.0f};
    first.scale = 0.5f;
    first.rotationDeg = 90.0f;
    first.opacity = 0.75f;
    first.mirrorX = true;
    first.texW = 128;
    first.texH = 96;
    first.selected = true; // volontairement non sérialisé
    board.items.PushBack(first);

    nkref::NkRefItem second;
    second.id = 42;
    second.pos = {-8.0f, 3.25f};
    second.scale = 1.25f;
    second.rotationDeg = -15.0f;
    second.opacity = 1.0f;
    second.mirrorY = true;
    second.texW = 64;
    second.texH = 48;
    board.items.PushBack(second);

    nkref::NkRefStroke stroke;
    stroke.r = 255; stroke.g = 32; stroke.b = 16; stroke.a = 220;
    stroke.widthWorld = 2.5f;
    stroke.points.PushBack({0.0f, 0.0f});
    stroke.points.PushBack({10.0f, 5.0f});
    stroke.points.PushBack({-2.0f, 8.0f});
    board.strokes.PushBack(stroke);

    const nkentseu::uint8 sourceA[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A};
    const nkentseu::uint8 sourceB[] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00};
    nkref::NkRefFileImage sources[2] = {
        {sourceA, sizeof(sourceA)}, {sourceB, sizeof(sourceB)}
    };

    nkref::NkRefView view;
    view.center = {12.5f, -40.0f};
    view.zoom = 2.0f;
    const bool darkTheme = true;
    const bool showGrid = false;

    nkentseu::NkVector<nkentseu::uint8> originalBytes;
    nkref::NkRefSerialize(originalBytes, board, sources, view, darkTheme, showGrid);

    nkentseu::NkVector<nkref::NkRefLoadedItem> loadedItems;
    nkentseu::NkVector<nkref::NkRefStroke> loadedStrokes;
    nkref::NkRefView loadedView;
    bool loadedDark = false;
    bool loadedGrid = true;
    const bool readBack = nkref::NkRefDeserialize(
        originalBytes.Data(), originalBytes.Size(), loadedItems, loadedStrokes,
        loadedView, loadedDark, loadedGrid);

    nkref::NkRefBoard restoredBoard;
    std::vector<nkref::NkRefFileImage> restoredSources;
    if (readBack) {
        restoredSources.reserve(loadedItems.Size());
        for (nkentseu::usize i = 0; i < loadedItems.Size(); ++i) {
            const nkref::NkRefItem& sourceItem = loadedItems[i].item;
            nkref::NkRefItem restoredItem;
            restoredItem.pos = sourceItem.pos;
            restoredItem.scale = sourceItem.scale;
            restoredItem.rotationDeg = sourceItem.rotationDeg;
            restoredItem.opacity = sourceItem.opacity;
            restoredItem.mirrorX = sourceItem.mirrorX;
            restoredItem.mirrorY = sourceItem.mirrorY;
            restoredItem.texW = sourceItem.texW;
            restoredItem.texH = sourceItem.texH;
            restoredBoard.items.PushBack(std::move(restoredItem));
            restoredSources.push_back({loadedItems[i].src.Data(), loadedItems[i].src.Size()});
        }
        for (nkentseu::usize i = 0; i < loadedStrokes.Size(); ++i) {
            const nkref::NkRefStroke& sourceStroke = loadedStrokes[i];
            nkref::NkRefStroke restoredStroke;
            restoredStroke.r = sourceStroke.r;
            restoredStroke.g = sourceStroke.g;
            restoredStroke.b = sourceStroke.b;
            restoredStroke.a = sourceStroke.a;
            restoredStroke.widthWorld = sourceStroke.widthWorld;
            for (nkentseu::usize p = 0; p < sourceStroke.points.Size(); ++p)
                restoredStroke.points.PushBack(sourceStroke.points[p]);
            restoredBoard.strokes.PushBack(std::move(restoredStroke));
        }
    }

    nkentseu::NkVector<nkentseu::uint8> rewrittenBytes;
    if (readBack && !restoredSources.empty()) {
        nkref::NkRefSerialize(rewrittenBytes, restoredBoard, restoredSources.data(),
                              loadedView, loadedDark, loadedGrid);
    }

    bool identical = readBack && originalBytes.Size() == rewrittenBytes.Size();
    if (identical) {
        for (nkentseu::usize i = 0; i < originalBytes.Size(); ++i) {
            if (originalBytes[i] != rewrittenBytes[i]) { identical = false; break; }
        }
    }

    std::cout << "octets : " << originalBytes.Size()
              << ", relu : " << (readBack ? "OUI" : "NON")
              << ", identiques : " << (identical ? "OUI" : "NON") << '\n';
    return identical ? 0 : 1;
}
