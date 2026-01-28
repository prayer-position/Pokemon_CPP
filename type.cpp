#include "type.h"
#include <vector>
#include <memory>
#include <algorithm>

// Map statique
map<string, pair<vector<string>, vector<string>>> type::data_types;

// Fonction utilitaire pour découper chaine avec point virgule
vector<string> split_pointv(const string& str, char delim) 
{
    vector<string> result;
    stringstream ss(str);
    string item;
    while (getline(ss, item, delim)) 
    {
        if (!item.empty()) result.push_back(item);
    }
    return result;
}

void type::chargerTypes() 
{
    if (!data_types.empty()) return;
    ifstream fichier("csv/Types.csv");
    if (!fichier.is_open()) 
    {
        cout << "Erreur dans la lecture du fichier" << endl;
        return;
    }

    string ligne;
    getline(fichier, ligne); // ignore header

    while (getline(fichier, ligne)) 
    {
        stringstream ss(ligne);
        vector<string> ligneData;
        string cellule;

        while (getline(ss, cellule, ';')) 
        {
            ligneData.push_back(cellule);
        }

        // ligneData[0] : nom du type
        // ligneData[1] : faiblesses
        // ligneData[2] : résistances

        auto faib = split_pointv(ligneData[1], ',');
        auto res = split_pointv(ligneData[2], ',');
        data_types.insert({ligneData[0], { res, faib }});
    }
}

type::type() {}

type::type(string nom): type1(nom)
{
    chargerTypes();
    type2 = "";
    if (data_types.find(nom) != data_types.end()) 
    {
        resistance = data_types[nom].first;
        cout << "res initialisee" << endl;
        faiblesse = data_types[nom].second;
    } 
    else 
    {
        resistance.push_back("Inconnu");
        faiblesse.push_back("Inconnu");
    }
}

type::type(string nom1, string nom2): type1(nom1), type2(nom2) 
{
    chargerTypes();

    resistance = vector<string>();
    faiblesse = vector<string>();

    try
    {
        for(string nom : data_types.at(nom1).first) 
            resistance.push_back(nom);
        for(string nom : data_types.at(nom1).second) 
            faiblesse.push_back(nom);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    try
    {
        for(string nom : data_types.at(nom2).first)
            resistance.push_back(nom);
        for(string nom : data_types.at(nom2).second)
            faiblesse.push_back(nom);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    if (resistance.empty()) resistance.push_back("Inconnu");  
    if (faiblesse.empty()) faiblesse.push_back("Inconnu"); 
}

bool type::resist(type subir)
{
    for (const auto& res : subir.getresistance()) 
    {
        if (res == type1 || res == type2) return true;
    }
    return false;
}

bool type::faib(type subir)
{
    for (const auto& faib : subir.getfaiblesse())
    {
        if (faib == type1 || faib == type2) return true;
    }
    return false;
}

// Getters
vector<string> type::getfaiblesse() {return faiblesse;}
vector<string> type::getresistance() {return resistance;}
