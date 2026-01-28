#include "pokemon.h"

//L'utilisation de type(type1, type2) permet de trouver toutes les faiblesses d'un seul coup au lieu de faire la recherche plusieurs fois 
pokemon::pokemon(string nomPokemon, string type1, string type2, int pv, string atk, int degats_atk): type(type1, type2), nomPokemon(nomPokemon), pv(pv), atk(atk), degats_atk(degats_atk) 
{
    pv_actuel = pv;
}
pokemon::pokemon(string nomPokemon, string type1, int pv, string atk, int degats_atk) : type(type1), nomPokemon(nomPokemon), pv(pv), atk(atk), degats_atk(degats_atk) 
{
    pv_actuel = pv;
}
pokemon::pokemon(): type() {}

//getteurs et setteurs:
string pokemon::getNomPokemon() const {return this->nomPokemon;}
int pokemon::getPv() const {return this->pv;}
int pokemon::getPv_actuel() const {return pv_actuel;}
string pokemon::getAtk() const {return this->atk;}
int pokemon::getDegats_atk() const {return this->degats_atk;}

void pokemon::setPv_actuel(int degats)
{
    if(degats > this->pv_actuel)
    {
        this->pv_actuel = 0;
    }
    else 
    {
        this->pv_actuel -= degats;
    }
}

void pokemon::resetPv()
{
    pv_actuel = pv;
}

bool operator==(const pokemon& p1, const pokemon& p2) {
    return p1.getNomPokemon() == p2.getNomPokemon(); 
}