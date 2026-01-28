#ifndef TYPE_H
#define TYPE_H

#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
using namespace std;

class type
{
    private : 
    static map<string, pair<vector<string>, vector<string>>> data_types;
    static void chargerTypes();
    protected: 
        string type1;
        string type2;
        vector<string> faiblesse;
        vector<string> resistance;
    public:
        type();
        type(string nom);
        type(string nom1, string nom2);
    
        //getteurs :
        vector<string> getfaiblesse();
        vector<string> getresistance();
        string getType1() const {return type1;}
        string getType2() const {return type2;}

        bool resist(type subir);
        bool faib(type subir);
};

#endif