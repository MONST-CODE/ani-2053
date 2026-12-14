#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct MethodInfo {
    std::string name;
    bool isPublic = false;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> members;
    std::set<std::string> seenMembers;
    std::vector<MethodInfo> methods;
    std::map<std::string, std::size_t> methodIndex;
    std::set<std::string> callerFiles;
    std::set<std::string> callerApplications;
    bool calledByEngine = false;
    long long avoidedLines = 0;
    std::string kind;

    while (std::cin >> kind) {
        if (kind == "MEMBRE") {
            std::string name;
            std::cin >> name;
            if (seenMembers.insert(name).second) {
                members.push_back(name);
            }
        } else if (kind == "METHODE") {
            std::string name;
            std::string access;
            std::cin >> name >> access;
            const bool isPublic = access == "PUBLIQUE";
            const auto found = methodIndex.find(name);
            if (found == methodIndex.end()) {
                methodIndex[name] = methods.size();
                methods.push_back({name, isPublic});
            } else {
                methods[found->second].isPublic = methods[found->second].isPublic || isPublic;
            }
        } else if (kind == "CORPS") {
            std::string name;
            long long lines = 0;
            std::cin >> name >> lines;
            avoidedLines += lines;
        } else if (kind == "APPEL") {
            std::string path;
            std::cin >> path;
            if (!callerFiles.insert(path).second) {
                continue;
            }
            if (path.compare(0, 7, "Engine/") == 0 || path.compare(0, 7, "Kernel/") == 0) {
                calledByEngine = true;
            } else if (path.compare(0, 13, "Applications/") == 0) {
                const std::size_t start = 13;
                const std::size_t end = path.find('/', start);
                callerApplications.insert(path.substr(start, end - start));
            }
        }
    }

    std::cout << "POSSEDE " << members.size();
    for (const std::string& name : members) {
        std::cout << ' ' << name;
    }
    std::cout << '\n';

    if (callerFiles.empty()) {
        std::cout << "APPELE_PAR PERSONNE\n";
    } else if (calledByEngine) {
        std::cout << "APPELE_PAR MOTEUR\n";
    } else if (callerApplications.size() == 1) {
        std::cout << "APPELE_PAR UNE_APPLICATION " << *callerApplications.begin() << '\n';
    } else {
        std::cout << "APPELE_PAR APPLICATIONS " << callerApplications.size() << '\n';
    }
    std::cout << "APPELANTS " << callerFiles.size() << '\n';

    std::cout << "PROMET ";
    std::size_t publicCount = 0;
    for (const MethodInfo& method : methods) {
        if (method.isPublic) {
            ++publicCount;
        }
    }
    std::cout << publicCount;
    for (const MethodInfo& method : methods) {
        if (method.isPublic) {
            std::cout << ' ' << method.name;
        }
    }
    std::cout << '\n';
    std::cout << "CORPS_EVITES " << avoidedLines << '\n';
    std::cout << "VERDICT " << (members.size() <= 3 ? "SIMPLE" : "RICHE") << '\n';
    return 0;
}
