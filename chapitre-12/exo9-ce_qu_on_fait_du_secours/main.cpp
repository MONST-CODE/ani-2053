#include <iostream>
#include <string>

static std::string formatDuration(long long seconds) {
    const long long minutes = seconds / 60;
    const long long remainder = seconds % 60;
    std::string result = std::to_string(minutes) + ":";
    if (remainder < 10) result += '0';
    result += std::to_string(remainder);
    return result;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string name;
    std::string docLabel;
    std::string docTime;
    std::string backupLabel;
    std::string backupTime;
    std::string lockLabel;
    std::string lockState;

    long long proposals = 0;
    long long deletions = 0;
    long long readOnly = 0;

    while (std::cin >> name >> docLabel >> docTime >> backupLabel >> backupTime >> lockLabel >> lockState) {
        if (docLabel != "DOC" || backupLabel != "SECOURS" || lockLabel != "VERROU") break;

        const bool hasDocument = (docTime != "-");
        const bool hasBackup = (backupTime != "-");
        const long long documentInstant = hasDocument ? std::stoll(docTime) : 0;
        const long long backupInstant = hasBackup ? std::stoll(backupTime) : 0;

        std::cout << name << ' ';
        if (lockState == "PRIS") {
            std::cout << "LECTURE_SEULE\n";
            ++readOnly;
        } else if (!hasBackup) {
            std::cout << (hasDocument ? "OUVRIR_DOCUMENT" : "PLANCHE_VIDE") << '\n';
        } else if (!hasDocument) {
            std::cout << "PROPOSER SANS_NOM\n";
            ++proposals;
        } else if (backupInstant <= documentInstant) {
            std::cout << "EFFACER_SECOURS\n";
            ++deletions;
        } else {
            std::cout << "PROPOSER " << formatDuration(backupInstant - documentInstant) << '\n';
            ++proposals;
        }
    }

    std::cout << "PROPOSES " << proposals << '\n';
    std::cout << "EFFACES " << deletions << '\n';
    std::cout << "LECTURE_SEULE " << readOnly << '\n';
    return 0;
}
