#include "entraineur.h"

class Leader : public Entraineur
{
    private:
        string badge;
    public:
        Leader(string name, string badge, vector<optional<pokemon>> compo) : Entraineur(name, compo), badge(badge) {}
        string getBadge() {return badge;}
};