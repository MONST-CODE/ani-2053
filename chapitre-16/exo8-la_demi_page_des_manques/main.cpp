#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <locale>
#include <codecvt>
#include <cwctype>

wchar_t minusculeFrancais(wchar_t c) {
    if ((c >= 0x00C0 && c <= 0x00D6) || (c >= 0x00D8 && c <= 0x00DE))
        return static_cast<wchar_t>(c + 0x20);
    return std::towlower(c);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::wstring_convert<std::codecvt_utf8<wchar_t>> conversion;
    const std::unordered_set<std::wstring> excuses = {
        L"désolé", L"désolée", L"désolés", L"malheureusement", L"pardon", L"excusez", L"hélas"
    };
    const std::unordered_set<std::wstring> promesses = {
        L"bientôt", L"prochaine", L"prochainement", L"futur", L"future", L"ultérieurement"
    };
    const std::unordered_set<std::wstring> jargon = {
        L"texture", L"sérialiser", L"sérialisation", L"importer", L"instance",
        L"compiler", L"pointeur", L"mémoire", L"bibliothèque", L"shader"
    };

    std::string ligneUtf8;
    int lignes = 0, nbExcuses = 0, nbPromesses = 0, nbJargons = 0;
    while (std::getline(std::cin, ligneUtf8)) {
        std::wstring ligne;
        try { ligne = conversion.from_bytes(ligneUtf8); }
        catch (...) { ligne.clear(); }
        bool nonVide = false;
        for (wchar_t c : ligne) if (!std::iswspace(c)) { nonVide = true; break; }
        if (!nonVide) continue;
        ++lignes;

        std::wstring mot;
        std::unordered_set<std::wstring> mots;
        auto terminerMot = [&]() {
            if (!mot.empty()) { mots.insert(mot); mot.clear(); }
        };
        for (wchar_t c : ligne) {
            if (std::iswalnum(c) || (c >= 0x00C0 && c <= 0x024F)) mot.push_back(minusculeFrancais(c));
            else terminerMot();
        }
        terminerMot();

        std::vector<std::string> fautes;
        bool excuse = false, promesse = false, motJargon = false, annee = false;
        for (const std::wstring &w : mots) {
            if (excuses.count(w)) excuse = true;
            if (promesses.count(w)) promesse = true;
            if (jargon.count(w)) motJargon = true;
            if (w.size() == 4 && w[0] == L'2' && w[1] == L'0' &&
                std::iswdigit(w[2]) && std::iswdigit(w[3])) annee = true;
        }
        if (excuse) { fautes.push_back("EXCUSE"); ++nbExcuses; }
        if (promesse || annee) { fautes.push_back("PROMESSE"); ++nbPromesses; }
        if (motJargon) { fautes.push_back("JARGON"); ++nbJargons; }

        std::cout << lignes;
        if (fautes.empty()) std::cout << " OK";
        else for (const std::string &f : fautes) std::cout << ' ' << f;
        std::cout << '\n';
    }

    std::cout << "LIGNES " << lignes << '\n';
    std::cout << "EXCUSES " << nbExcuses << '\n';
    std::cout << "PROMESSES " << nbPromesses << '\n';
    std::cout << "JARGONS " << nbJargons << '\n';
    std::cout << "LONGUEUR " << (lignes > 20 ? "TROP_LONG" : "OK") << '\n';
    const std::string verdict = lignes == 0 ? "VIDE" :
        (nbExcuses == 0 && nbPromesses == 0 && nbJargons == 0 && lignes <= 20 ? "HONNETE" : "A_RECRIRE");
    std::cout << "VERDICT " << verdict << '\n';
    return 0;
}
