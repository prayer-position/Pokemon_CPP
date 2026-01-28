#include "entraineur.h"

class Maitre : public Entraineur
{
    public:
        Maitre(string name, vector<pokemon> compo) : Entraineur(name, compo) {}
        Maitre(string name) : Entraineur(name) {}
    //créer fonction polymorphée de tour() d'un entraineur mais où les degats_atk sont multipliés par 0.25
        string attaque(Entraineur& e, int i, int j) override
        {
            if(i >= getCompo().size() || j >= e.getCompo().size())
            {
                cout << "out of range" << endl;
            }
            else
            {
                pokemon& attaquer = getCompo()[i];
                pokemon& subir = e.getCompo()[j];
                int degats = attaquer.getDegats_atk()*1.25;
                if(attaquer.resist(subir))
                {
                    degats = degats/2;
                    subir.setPv_actuel(degats);
                    return "Ce n'est pas très efficace";
                }
                else if(attaquer.faib(subir))
                {
                    degats = degats*2;
                    subir.setPv_actuel(degats);
                    return "C'est très efficace";
                }
                subir.setPv_actuel(degats);
                return "";
            }
        }
};