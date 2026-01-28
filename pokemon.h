#ifndef POKEMON_H
#define POKEMON_H

#include "type.h"
#include <iostream>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
using namespace std;


class pokemon : public type
{
    private:
        string nomPokemon;
        int pv;
        int pv_actuel;
        string atk;
        int degats_atk;

    public:
        pokemon(string nomPokemon, string type1, string type2, int pv, string atk, int degats_atk);
        pokemon(string nomPokemon, string type1, int pv, string atk, int degats_atk);
        pokemon();
        
        //getteurs
        string getNomPokemon() const;
        int getPv() const;
        int getPv_actuel() const;
        string getAtk() const; 
        int getDegats_atk() const;

        //setteurs
        void setPv_actuel(int pv);
        void resetPv();

        friend bool operator==(const pokemon& p1, const pokemon& p2);

};

#endif