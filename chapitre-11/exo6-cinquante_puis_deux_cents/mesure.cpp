#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"

#include <array>
#include <cstdlib>
#include <iomanip>
#include <iostream>

using nkentseu::NkChrono;
using nkentseu::uint8;
using nkentseu::uint32;
using nkentseu::usize;

static bool measure(int count) {
    nkref::NkRefBoard board;
    nkref::NkRefView view;
    nkentseu::NkVector<nkref::NkRefFileImage> imageData;

    std::array<uint8, 1000> source{};
    for (usize i = 0; i < source.size(); ++i) {
        source[i] = static_cast<uint8>((i * 37U + 13U) & 0xFFU);
    }

    for (int i = 0; i < count; ++i) {
        board.AddItem({static_cast<float>(i) * 3.0f,
                       static_cast<float>(i) * -2.0f},
                      100U, 80U, nkentseu::NkString());
        nkref::NkRefFileImage image;
        image.data = source.data();
        image.size = source.size();
        imageData.PushBack(image);
    }

    nkentseu::NkVector<uint8> bytes;
    NkChrono writeTimer;
    for (int i = 0; i < 20; ++i) {
        nkref::NkRefSerialize(bytes, board, imageData.Data(), view, false, true);
    }
    const double writeMs = writeTimer.Elapsed().ToMilliseconds() / 20.0;

    nkentseu::NkVector<nkref::NkRefLoadedItem> loadedItems;
    nkentseu::NkVector<nkref::NkRefStroke> loadedStrokes;
    nkref::NkRefView loadedView;
    bool dark = false;
    bool grid = true;

    NkChrono readTimer;
    for (int i = 0; i < 20; ++i) {
        if (!nkref::NkRefDeserialize(bytes.Data(), bytes.Size(), loadedItems,
                                     loadedStrokes, loadedView, dark, grid)) {
            std::cerr << "Deserialisation failed\n";
            return false;
        }
    }
    const double readMs = readTimer.Elapsed().ToMilliseconds() / 20.0;

    const usize expectedBytes = static_cast<usize>(32) +
        static_cast<usize>(count) * static_cast<usize>(1036);
    if (bytes.Size() != expectedBytes) {
        std::cerr << "Unexpected serialized size: " << bytes.Size()
                  << " expected " << expectedBytes << '\n';
        return false;
    }

    std::cout << "images : " << count
              << ", octets : " << bytes.Size()
              << ", ecrire : " << std::fixed << std::setprecision(3) << writeMs << " ms"
              << ", relire : " << std::fixed << std::setprecision(3) << readMs << " ms\n";
    return true;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const int count = std::atoi(argv[1]);
    if (count != 50 && count != 200) return 2;
    return measure(count) ? 0 : 1;
}
