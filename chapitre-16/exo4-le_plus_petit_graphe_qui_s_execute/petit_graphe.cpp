#include "NKGraph/NkGraphDocument.h"
#include <stdio.h>
#include <string.h>

using namespace nkentseu;
using namespace nkentseu::graph;

int main() {
    NkGraphDocument document;
    const uint32 racine = document.AddGraph("racine");
    document.SetRoot(racine);
    NkNodeGraph &graph = document.GraphAt(racine);

    const NkTypeId reel = graph.RegisterType("reel");
    const NkTypeId texte = graph.RegisterType("texte");

    // Première tentative : sans cette conversion, Connect refuse reel -> texte.
    // Elle est la correction demandée après le constat du premier essai.
    graph.AllowConversion(reel, texte);

    const NkNodeId evenement = graph.AddNode("evenement", "Evenement");
    graph.AddSocket(evenement, "apres", reel, NkSocketDir::NK_SocketDir_Output,
                    NkSocketFamily::NK_SocketFamily_Exec);

    const NkNodeId addition = graph.AddNode("addition", "Addition");
    graph.AddSocket(addition, "A", reel, NkSocketDir::NK_SocketDir_Input);
    graph.AddSocket(addition, "B", reel, NkSocketDir::NK_SocketDir_Input);
    graph.AddSocket(addition, "resultat", reel, NkSocketDir::NK_SocketDir_Output);
    graph.SetSocketDefault(addition, "A", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 2.0f));
    graph.SetSocketDefault(addition, "B", NkSocketDir::NK_SocketDir_Input, NkValueReal(reel, 3.0f));

    const NkNodeId afficher = graph.AddNode("afficher", "Afficher");
    graph.AddSocket(afficher, "avant", reel, NkSocketDir::NK_SocketDir_Input,
                    NkSocketFamily::NK_SocketFamily_Exec);
    graph.AddSocket(afficher, "texte", texte, NkSocketDir::NK_SocketDir_Input);

    const NkLinkError executionLink = graph.Connect(evenement, "apres", afficher, "avant");
    const NkLinkError dataLink = graph.Connect(addition, "resultat", afficher, "texte");

    NkEvalPlan plan;
    const NkPlanError planError = document.BuildPlan(plan);

    printf("lien execution : %s\n", NkLinkErrorName(executionLink));
    printf("lien donnees : %s\n", NkLinkErrorName(dataLink));
    printf("plan : %s ; etapes=%u\n", NkPlanErrorName(planError), plan.Size());

    // La sémantique des nœuds n'existe pas dans NkNodeGraph : elle appartient
    // au consommateur. Cette boucle minimale interprète donc explicitement
    // l'addition puis l'affichage, tout en parcourant l'ordre fourni par le plan.
    float resultat = 0.0f;
    float valeurAffichee = 0.0f;
    bool additionExecutee = false;
    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &etape = plan.steps[i];
        const NkNode *node = document.GraphAt(etape.graph).Find(etape.node);
        if (!node) continue;
        if (strcmp(node->type.CStr(), "addition") == 0) {
            const NkGraphValue *a = graph.SocketDefault(etape.node, "A", NkSocketDir::NK_SocketDir_Input);
            const NkGraphValue *b = graph.SocketDefault(etape.node, "B", NkSocketDir::NK_SocketDir_Input);
            const float va = a && a->numbers.Size() ? a->numbers[0] : 0.0f;
            const float vb = b && b->numbers.Size() ? b->numbers[0] : 0.0f;
            resultat = va + vb;
            additionExecutee = true;
        } else if (strcmp(node->type.CStr(), "afficher") == 0 && additionExecutee) {
            valeurAffichee = resultat;
        }
    }

    const NkGraphValue *a = graph.SocketDefault(addition, "A", NkSocketDir::NK_SocketDir_Input);
    const NkGraphValue *b = graph.SocketDefault(addition, "B", NkSocketDir::NK_SocketDir_Input);
    const float seul = (a && a->numbers.Size() ? a->numbers[0] : 0.0f) +
                       (b && b->numbers.Size() ? b->numbers[0] : 0.0f);

    printf("through the graph : %.1f\n", valeurAffichee);
    printf("the node alone : %.1f\n", seul);
    printf("after the fix : %.1f\n", valeurAffichee);
    return 0;
}
