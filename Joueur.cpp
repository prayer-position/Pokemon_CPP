#include "entraineur.h"

class Joueur : public Entraineur
{
    private:
        int nb_defaite;
        int nb_gain;
        vector<string> badges;
    public: 
        Joueur(string name, vector<pokemon> compo): Entraineur(name, compo)
        {
            nb_defaite = 0;
            nb_gain = 0;
        }
        void changerCompo(int i, int j) 
        {
            if (i >= 0 && j >= 0 && i < compo.size() && j < compo.size()) 
            {
                swap(compo[i], compo[j]);
            }
        }

        int getDefaites() {return nb_defaite;}
        int getGains() {return nb_gain;}
        vector<string> getBadges_liste() {return badges;}

        //les statistiques du joueur ne devraient pas monter de plus de un à chaque fois
        void upDefaites() {nb_defaite ++;}
        void upGains() {nb_gain ++;}
        void setBadges_liste(string badge) 
        {
            for(string b : badges)
            {
                //si le badge est déjà dans la liste, la chaine de caratère est mise à nulle ce qui n'ajoute rien au vector
                if(b == badge) badge = "";
            }
            if(badge != "")
                badges.push_back(badge);
        }

};