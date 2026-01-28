#include "entraineur.h"

class Leader : public Entraineur
{
    private:
        string badge;
    public:
        Leader(string name, string badge, vector<pokemon> compo) : Entraineur(name, compo), badge(badge) {}
        Leader(string name) : Entraineur(name) {}
        string getBadge() const {return badge;}
};