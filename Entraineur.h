#ifndef ENTRAINEUR_H
#define ENTRAINEUR_H

#include <optional>
#include "type.h"
#include "pokemon.h"

using namespace std;

class Entraineur 
{
protected: 
    string name;
    vector<pokemon> compo;

public: 
    Entraineur(string Name);
    Entraineur(string name, vector<pokemon> compo);
    ~Entraineur(); // important : on alloue dynamiquement

    string getName() const { return name; }

    vector<pokemon> getCompo() const;
    vector<pokemon>& getCompo() ; 

    virtual string attaque(Entraineur& e, int i, int j);

    friend bool operator==(const Entraineur& e1, const Entraineur& e2);
};

#endif
