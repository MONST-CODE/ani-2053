#include <cstdint>
#include <cstdio>
#include <string>
#include "Dames/NkDamesRegles.h"
using namespace nkentseu;
using namespace nkentseu::jeux;
struct Result { uint32 turns=0; std::string trace; int32 white=0, black=0; NkDamesCamp winner=NkDamesCamp::NK_BLANC; bool ok=false; };
static void Add(std::string& s, int v) { s.push_back(static_cast<char>(static_cast<std::uint8_t>(v))); }
static Result Play() {
    NkDamesPartie game; Result r; bool accepted=true;
    while (r.turns<1000 && !game.EstTerminee(r.winner)) {
        NkVector<NkDamesCoup> legal; game.CoupsLegaux(legal); if (!legal.Size()) break;
        const NkDamesCoup& m=legal[0]; Add(r.trace,m.depR); Add(r.trace,m.depC); Add(r.trace,m.arrR); Add(r.trace,m.arrC); Add(r.trace,m.nbPrises); Add(r.trace,m.nbEtapes);
        for (uint32 i=0;i<m.nbPrises;++i) { Add(r.trace,m.prisR[i]); Add(r.trace,m.prisC[i]); }
        for (uint32 i=0;i<m.nbEtapes;++i) { Add(r.trace,m.etapeR[i]); Add(r.trace,m.etapeC[i]); }
        if (!game.Jouer(m)) { accepted=false; break; } ++r.turns;
    }
    const bool finished=game.EstTerminee(r.winner); NkVector<NkDamesCoup> remaining; game.CoupsLegaux(remaining);
    r.white=game.CompterPieces(NkDamesCamp::NK_BLANC); r.black=game.CompterPieces(NkDamesCamp::NK_NOIR);
    r.ok=accepted && finished && r.turns<=1000 && remaining.Size()==0 && r.winner!=game.Trait(); return r;
}
int main() {
    const Result a=Play(), b=Play(); const bool same=a.ok && b.ok && a.turns==b.turns && a.trace==b.trace && a.white==b.white && a.black==b.black && a.winner==b.winner;
    const char* winner=a.winner==NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR";
    std::printf("partie : %u coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n",a.turns,a.white,a.black,winner,a.ok?"OK":"ECHEC");
    std::printf("rejouee : %s\n",same?"identique OK":"differente ECHEC");
    if (a.ok && same) { std::puts("TOUS LES TESTS PASSENT"); return 0; } std::puts("TESTS ECHEC"); return 1;
}
