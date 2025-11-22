#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"

int main()
{
#ifdef MAP
    cout << "=== Début du programme de test ===" << endl;
#endif

    char dep[] = "Valence";
    char arr[] = "Cherbourg";
    char moy[] = "Velo";

    TrajetSimple TS1(dep,arr,moy);

    cout << TS1.getDepart() << endl;
    cout << TS1.getArrivee() << endl;
    cout << TS1.getMoyen() << endl;
    TS1.afficheTrajet();

}