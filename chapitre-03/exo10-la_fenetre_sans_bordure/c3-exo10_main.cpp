#include "NKWindow/NKWindow.h"
#include "NKWindow/NKMain.h"
using namespace nkentseu ;

int nkmain(const nkentseu::NkEntryState &state)
{
    NkWindowConfig config1;
    config1.title = "EXO10";
    config1.width = 800;
    config1.height = 600;
    config1.resizable;

    NkWindow fenetre(config1);

    while (fenetre.IsOpen())
    {
        
    }
    

}