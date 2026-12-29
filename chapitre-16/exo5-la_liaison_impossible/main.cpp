#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct Socket {
    std::string name;
    std::string type;
};

struct Node {
    std::string name;
    std::vector<Socket> inputs;
    std::vector<Socket> outputs;
};

struct Link {
    int sourceNode;
    int sourceSocket;
    int targetNode;
    int targetSocket;
    bool hasTypeError;
};

struct LinkRequest {
    std::string sourceNode;
    std::string sourceSocket;
    std::string targetNode;
    std::string targetSocket;
};

int findSocket(const std::vector<Socket>& sockets, const std::string& name) {
    for (std::size_t i = 0; i < sockets.size(); ++i) {
        if (sockets[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool hasPath(int start, int destination, const std::vector<Link>& links,
             std::size_t nodeCount) {
    std::vector<bool> visited(nodeCount, false);
    std::vector<int> pending;
    pending.push_back(start);

    while (!pending.empty()) {
        const int current = pending.back();
        pending.pop_back();

        if (current == destination) {
            return true;
        }
        if (visited[static_cast<std::size_t>(current)]) {
            continue;
        }
        visited[static_cast<std::size_t>(current)] = true;

        for (const Link& link : links) {
            if (link.sourceNode == current &&
                !visited[static_cast<std::size_t>(link.targetNode)]) {
                pending.push_back(link.targetNode);
            }
        }
    }

    return false;
}

bool isConversionAllowed(const std::vector<std::pair<std::string, std::string>>& conversions,
                         const std::string& sourceType,
                         const std::string& targetType) {
    for (const auto& conversion : conversions) {
        if (conversion.first == sourceType && conversion.second == targetType) {
            return true;
        }
    }
    return false;
}

void printLinkResult(const LinkRequest& request, const std::string& result) {
    std::cout << "LIER " << request.sourceNode << ' ' << request.sourceSocket << ' '
              << request.targetNode << ' ' << request.targetSocket << ' '
              << result << '\n';
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string policy;
    if (!(std::cin >> policy)) {
        return 0;
    }

    std::vector<Node> nodes;
    std::unordered_map<std::string, int> nodeIds;
    std::vector<std::pair<std::string, std::string>> conversions;
    std::vector<Link> links;

    std::string command;
    while (std::cin >> command) {
        if (command == "NOEUD") {
            std::string name;
            std::cin >> name;

            // L'énoncé garantit l'unicité des noms de nœuds.
            nodeIds[name] = static_cast<int>(nodes.size());
            nodes.push_back({name, {}, {}});
        } else if (command == "ENTREE" || command == "SORTIE") {
            std::string nodeName;
            std::string socketName;
            std::string socketType;
            std::cin >> nodeName >> socketName >> socketType;

            const auto node = nodeIds.find(nodeName);
            if (node == nodeIds.end()) {
                continue;
            }

            Node& owner = nodes[static_cast<std::size_t>(node->second)];
            std::vector<Socket>& sockets = (command == "ENTREE")
                ? owner.inputs
                : owner.outputs;
            sockets.push_back({socketName, socketType});
        } else if (command == "CONVERSION") {
            std::string sourceType;
            std::string targetType;
            std::cin >> sourceType >> targetType;
            conversions.push_back({sourceType, targetType});
        } else if (command == "LIER") {
            LinkRequest request;
            std::cin >> request.sourceNode >> request.sourceSocket
                     >> request.targetNode >> request.targetSocket;

            const auto source = nodeIds.find(request.sourceNode);
            const auto target = nodeIds.find(request.targetNode);
            std::string result;

            // Les contrôles suivent exactement l'ordre imposé par l'énoncé.
            if (source == nodeIds.end() || target == nodeIds.end()) {
                result = "REFUSE NOEUD_INCONNU";
            } else if (source->second == target->second) {
                result = "REFUSE MEME_NOEUD";
            } else {
                Node& sourceNode = nodes[static_cast<std::size_t>(source->second)];
                Node& targetNode = nodes[static_cast<std::size_t>(target->second)];

                const int outputIndex = findSocket(sourceNode.outputs, request.sourceSocket);
                const int inputIndex = findSocket(targetNode.inputs, request.targetSocket);

                if (outputIndex < 0 || inputIndex < 0) {
                    const bool wrongDirection =
                        findSocket(sourceNode.inputs, request.sourceSocket) >= 0 ||
                        findSocket(targetNode.outputs, request.targetSocket) >= 0;
                    result = wrongDirection
                        ? "REFUSE SENS"
                        : "REFUSE PRISE_INCONNUE";
                } else {
                    const std::string& sourceType =
                        sourceNode.outputs[static_cast<std::size_t>(outputIndex)].type;
                    const std::string& targetType =
                        targetNode.inputs[static_cast<std::size_t>(inputIndex)].type;

                    const bool compatible = sourceType == targetType ||
                        isConversionAllowed(conversions, sourceType, targetType);
                    const bool typeError = !compatible;

                    if (typeError && policy == "EMPECHER") {
                        result = "REFUSE TYPE";
                    } else if (hasPath(target->second, source->second, links, nodes.size())) {
                        // La recherche de cycle se fait avant le remplacement,
                        // comme le prescrit l'ordre des règles de l'exercice.
                        result = "REFUSE BOUCLE";
                    } else {
                        bool replaced = false;

                        if (policy == "SIGNALER" && typeError) {
                            result = "ROUGE";
                        } else {
                            result = "ACCEPTE";
                        }

                        // Une entrée de données ne garde qu'une source :
                        // la nouvelle liaison remplace l'ancienne.
                        links.erase(
                            std::remove_if(links.begin(), links.end(),
                                [&](const Link& link) {
                                    if (link.targetNode == target->second &&
                                        link.targetSocket == inputIndex) {
                                        replaced = true;
                                        return true;
                                    }
                                    return false;
                                }),
                            links.end());

                        links.push_back({source->second, outputIndex,
                                         target->second, inputIndex, typeError});
                        if (replaced) {
                            result += " REMPLACE";
                        }
                    }
                }
            }

            printLinkResult(request, result);
        }
    }

    int faultyLinks = 0;
    for (const Link& link : links) {
        if (link.hasTypeError) {
            ++faultyLinks;
        }
    }

    const int signalledLinks = (policy == "SIGNALER") ? faultyLinks : 0;

    // Le parcours par passes respecte l'ordre de déclaration : un nœud
    // devient disponible dès qu'il a été écrit, même pendant la passe courante.
    std::vector<bool> written(nodes.size(), false);
    std::vector<int> evaluationOrder;

    bool madeProgress = true;
    while (madeProgress && evaluationOrder.size() < nodes.size()) {
        madeProgress = false;

        for (std::size_t nodeIndex = 0; nodeIndex < nodes.size(); ++nodeIndex) {
            if (written[nodeIndex]) {
                continue;
            }

            bool sourcesAreReady = true;
            for (const Link& link : links) {
                if (link.targetNode == static_cast<int>(nodeIndex) &&
                    !written[static_cast<std::size_t>(link.sourceNode)]) {
                    sourcesAreReady = false;
                    break;
                }
            }

            if (sourcesAreReady) {
                written[nodeIndex] = true;
                evaluationOrder.push_back(static_cast<int>(nodeIndex));
                madeProgress = true;
            }
        }
    }

    std::cout << "LIENS " << links.size() << '\n';
    std::cout << "FAUTIFS " << faultyLinks << '\n';
    std::cout << "SIGNALES " << signalledLinks << '\n';

    std::cout << "ORDRE";
    if (evaluationOrder.empty()) {
        std::cout << " AUCUN";
    } else {
        for (int nodeIndex : evaluationOrder) {
            std::cout << ' ' << nodes[static_cast<std::size_t>(nodeIndex)].name;
        }
    }
    std::cout << '\n';

    const bool allNodesOrdered = evaluationOrder.size() == nodes.size();
    const bool executionSucceeded = faultyLinks == 0 && allNodesOrdered;
    std::cout << "EXECUTION " << (executionSucceeded ? "OK" : "ECHEC") << '\n';

    return 0;
}
