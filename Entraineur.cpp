#include "Entraineur.h"

Entraineur::Entraineur(string Name) : name(Name) {}

Entraineur::Entraineur(string name, vector<pokemon> compo) : name(name), compo(compo) {}

Entraineur::~Entraineur()
{}

vector<pokemon> Entraineur::getCompo() const
{
    return compo;
}
vector<pokemon>& Entraineur::getCompo() {
    return compo;
}


bool operator==(const Entraineur& e1, const Entraineur e2)
{
    return e1.getCompo() == e2.getCompo() && e1.getName() == e2.getName();
}

string Entraineur::attaque(Entraineur& e, int i, int j)
{
    if(i >= getCompo().size() || j >= e.getCompo().size())
    {
        cout << "out of range" << endl;
    }
    else
    {
        pokemon& attaquer = getCompo()[i];
        pokemon& subir = e.getCompo()[j];
        int degats = attaquer.getDegats_atk();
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