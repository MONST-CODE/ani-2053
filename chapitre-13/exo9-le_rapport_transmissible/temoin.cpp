#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <iostream>
#include <string>

using nkentseu::threading::NkSemaphore;
using nkentseu::threading::NkThreadPool;

void essai(bool hautePremiere, const char* etiquette) {
    NkThreadPool pool(1);
    NkSemaphore feu(0);
    NkSemaphore demarre(0);
    std::string ordre;
    pool.Enqueue([&] { (void)demarre.Release(); feu.Acquire(); });
    demarre.Acquire();
    auto basse = [&] { ordre += ordre.empty() ? "basse" : " puis basse"; };
    auto haute = [&] { ordre += ordre.empty() ? "haute" : " puis haute"; };
    if (hautePremiere) {
        pool.EnqueuePriority(haute, 2);
        pool.EnqueuePriority(basse, -2);
    } else {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, 2);
    }
    (void)feu.Release();
    pool.Join();
    const bool ok = ordre == "haute puis basse";
    std::cout << etiquette << " : obtenu " << ordre
              << ", attendu haute puis basse " << (ok ? "OK" : "ECHEC") << '\n';
}

int main() {
    essai(false, "basse soumise en premier");
    essai(true, "haute soumise en premier");
    return 0;
}
