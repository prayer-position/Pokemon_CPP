#include "pokemon.h"
#include "type.h"
#include "entraineur.h"
#include "Joueur.cpp"
#include "Maitre.cpp"
#include "Leader.cpp"

#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>



vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    stringstream ss(s);
    string item;
    while (getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }
    return tokens;
}

vector<vector<string>> lire_fichier(string filename, char sep)
{
    string ligne;
    vector<vector<string>> donnees;

    ifstream fichier(filename);
    if(!fichier.is_open())
    {
        cout << "Erreur : le fichier n'a pas pu s'ouvrir" << endl;
        return donnees;
    }

    getline(fichier, ligne);

    while(getline(fichier,ligne))
    {
        stringstream ss(ligne);
        string cellule;
        vector<string> ligneData;
        while(getline(ss, cellule, sep))
        {
            ligneData.push_back(cellule);
        }
        donnees.push_back(ligneData);
    }

    fichier.close();

    return donnees;
}

string to_lower(string val)
{
    string sortie;
    for(char el : val)
    {
        sortie += tolower(el);
    }
    return sortie;
}


//Afficher tous les pokemons
int renderCase1(SDL_Renderer* renderer, TTF_Font* font, TTF_Font* font_title, const map<string, pokemon>& pokedex, float scrollOffset) 
{
    float y = 0.0f - scrollOffset;
    const float spriteW = 40.0f;
    const float spriteH = 32.0f;

    if (y > 600.0f) return 0;
    if (y + spriteH < 0.0f) 
    {
        y += spriteH + 20.0f;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Fond noir
    SDL_RenderClear(renderer);
    SDL_Color blanc = {255, 255, 255, 255};

    // Titre
    y+= 30;
    SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, "Liste des pokemons",18, blanc);
    SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
    SDL_DestroySurface(titreSurface);
    SDL_FRect titreRect = {50.0f, y, 300.0f, 50.0f};
    SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
    SDL_DestroyTexture(titreTex);

    // Instruction
    y+=60;
    SDL_Surface* instructionSurface = TTF_RenderText_Solid(font, "Appuyez sur ECHAP pour revenir", 30, blanc);
    SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
    SDL_DestroySurface(instructionSurface);
    SDL_FRect instructionRect = {50.0f, y, 500.0f, 35.0f};
    SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
    SDL_DestroyTexture(instructionTex);

    // Pokémons
    y += 50;
    for (const auto& pair : pokedex) 
    {
        const pokemon& poke = pair.second;

        // Sprite
        string path = "sprite/" + to_lower(poke.getNomPokemon()) + ".png";
        SDL_Surface* spriteSurf = IMG_Load(path.c_str());
        if (spriteSurf) {
            SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
            SDL_DestroySurface(spriteSurf);
            SDL_FRect spriteRect = {50.0f, y, spriteW, spriteH};
            SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
            SDL_DestroyTexture(spriteTex);
        }

        // Texte
        string ligne = "Nom: " + poke.getNomPokemon() + " | Atk: " + poke.getAtk() + " | Dégâts: " + to_string(poke.getDegats_atk()) + " | Pv: " + to_string(poke.getPv());
        SDL_Surface* textSurf = TTF_RenderText_Solid(font, ligne.c_str(),ligne.size(), blanc);
        SDL_Texture* textTex = SDL_CreateTextureFromSurface(renderer, textSurf);
        SDL_DestroySurface(textSurf);
        SDL_FRect textRect = {110.0f, y, 700.0f, 32.0f};
        SDL_RenderTexture(renderer, textTex, nullptr, &textRect);
        SDL_DestroyTexture(textTex);

        y += spriteH + 20.0f;
    }
    SDL_RenderPresent(renderer);
    return 0;
}

//Soigner les pokémons
void renderCase2(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font, Joueur joueur)
{
    float y = 0.0f;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Fond noir
    SDL_RenderClear(renderer);
    SDL_Color blanc = {255, 255, 255, 255};

    // Titre
    y += 30;
    string ligne = "Les pokemons de " + joueur.getName() + " ont etes soignes";
    SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, ligne.c_str(), ligne.length(), blanc);
    SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
    SDL_DestroySurface(titreSurface);
    SDL_FRect titreRect = {50.0f, y, 600.0f, 50.0f};
    SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
    SDL_DestroyTexture(titreTex);

    // Instruction
    y += 60;
    SDL_Surface* instructionSurface = TTF_RenderText_Solid(font_title, "Appuyez sur ECHAP pour revenir", 30, blanc);
    SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
    SDL_DestroySurface(instructionSurface);
    SDL_FRect instructionRect = {50.0f, y, 500.0f, 35.0f};
    SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
    SDL_DestroyTexture(instructionTex);

    //image de sacha
    y+=50;
    string path = "sprite/Sacha.png";
    SDL_Surface* spriteSurf = IMG_Load(path.c_str());
    if (spriteSurf) 
    {
        SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
        SDL_DestroySurface(spriteSurf);
        SDL_FRect spriteRect = {50.0f, y, 200, 400};
        SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
        SDL_DestroyTexture(spriteTex);
    }


    SDL_RenderPresent(renderer);
}

//Changer les pokémons de position
Joueur renderCase3(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font, Joueur joueur)
{
    int curseur = 0;
    bool echap = false;
    vector<pokemon> Pokemons = joueur.getCompo();
    vector<int> remplacement;
    const SDL_Color blanc = {255, 255, 255, 255};
    const float spriteW = 40.0f;
    const float spriteH = 32.0f;
    const float curseurW = 348.0f;
    const float curseurH = 348.0f;
    SDL_Event event;
    while (remplacement.size() < 2 && SDL_WaitEvent(&event) && echap == false) 
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        float y = 30.0f;

        // Titre
        string ligne = "Liste des Pokemons de " + joueur.getName();
        SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, ligne.c_str(),ligne.size(), blanc);
        SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
        SDL_DestroySurface(titreSurface);
        SDL_FRect titreRect = {50.0f, y, 600.0f, 50.0f};
        SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
        SDL_DestroyTexture(titreTex);

        y += 60.0f;
        ligne = "Utilisez ↑ ↓ pour déplacer le curseur, ENTREE pour choisir";
        SDL_Surface* infoSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
        SDL_Texture* infoTex = SDL_CreateTextureFromSurface(renderer, infoSurface);
        SDL_DestroySurface(infoSurface);
        SDL_FRect infoRect = {50.0f, y, 1000.0f, 40.0f};
        SDL_RenderTexture(renderer, infoTex, nullptr, &infoRect);
        SDL_DestroyTexture(infoTex);

        y += 50.0f;
        SDL_Surface* instructionSurface = TTF_RenderText_Solid(font, "ECHAP pour revenir", 18, blanc);
        SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
        SDL_DestroySurface(instructionSurface);
        SDL_FRect instructionRect = {50.0f, y, 400.0f, 35.0f};
        SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
        SDL_DestroyTexture(instructionTex);

        y += 60.0f;

        for (int i = 0; i < Pokemons.size(); ++i) 
        {
            const pokemon& poke = Pokemons[i];

            // Sprite
            std::string path = "sprite/" + to_lower(poke.getNomPokemon()) + ".png";
            SDL_Surface* spriteSurf = IMG_Load(path.c_str());
            if (spriteSurf) 
            {
                SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
                SDL_DestroySurface(spriteSurf);
                SDL_FRect spriteRect = {50.0f, y, spriteW * 3, spriteH * 3};
                SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
                SDL_DestroyTexture(spriteTex);
            }

            // Texte
            std::string ligne = "Nom: " + poke.getNomPokemon() + " | Atk: " + poke.getAtk() +
                                " | Dégâts: " + std::to_string(poke.getDegats_atk()) +
                                " | PV: " + std::to_string(poke.getPv_actuel());
            SDL_Surface* textSurf = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
            SDL_Texture* textTex = SDL_CreateTextureFromSurface(renderer, textSurf);
            SDL_DestroySurface(textSurf);
            SDL_FRect textRect = {160.0f, y + 30.0f, 700.0f, 32.0f};
            SDL_RenderTexture(renderer, textTex, nullptr, &textRect);
            SDL_DestroyTexture(textTex);

            // Curseur
            if (i == curseur) 
            {
                path = "sprite/curseur.png";
                SDL_Surface* curseurSurf = IMG_Load(path.c_str());
                if (curseurSurf) {
                    SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, curseurSurf);
                    SDL_DestroySurface(curseurSurf);
                    SDL_FRect curseurRect = {900.0f, y, curseurW / 4, curseurH / 4};
                    SDL_RenderTexture(renderer, spriteTex, nullptr, &curseurRect);
                    SDL_DestroyTexture(spriteTex);
                }
            }

            y += spriteH * 3 + 20.0f;
        }

        SDL_RenderPresent(renderer);

        // Gestion des événements
        if (event.type == SDL_EVENT_KEY_DOWN) 
        {
            if (event.key.key == SDLK_UP) 
            {
                if (curseur > 0) curseur--;
            } 
            else if (event.key.key == SDLK_DOWN) 
            {
                if (curseur < Pokemons.size() - 1) curseur++;
            } 
            else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) 
            {
                remplacement.push_back(curseur);
            }
            if(event.key.key == SDLK_ESCAPE)
            {
                echap = true;
                return(joueur);
            }
        } 
        else if (event.type == SDL_EVENT_QUIT) 
        {
            break;
        }
    }
    vector<pokemon> n_compo = Pokemons;
    n_compo[remplacement[0]] = Pokemons[remplacement[1]];
    n_compo[remplacement[1]] = Pokemons[remplacement[0]];
    return Joueur(joueur.getName(), n_compo);
}

//Afficher les statistiques du joueur
void renderCase4(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font, Joueur joueur)
{
    //reinitialisation de la fenêtre
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Color blanc = {255, 255, 255, 255};

    float y = 30.0f;

    // Titre
    string ligne = "Statistiques de " + joueur.getName();
    SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, ligne.c_str(),ligne.size(), blanc);
    SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
    SDL_DestroySurface(titreSurface);
    SDL_FRect titreRect = {50.0f, y, 400.0f, 50.0f};
    SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
    SDL_DestroyTexture(titreTex);

    //Instruction
    y += 60.0f;
    SDL_Surface* instructionSurface = TTF_RenderText_Solid(font, "ECHAP pour revenir", 18, blanc);
    SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
    SDL_DestroySurface(instructionSurface);
    SDL_FRect instructionRect = {50.0f, y, 400.0f, 35.0f};
    SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
    SDL_DestroyTexture(instructionTex);

    //Lignes de statistiques
    y += 70.0f;
    ligne = "Nombre de Badges: " + to_string(joueur.getBadges_liste().size());
    SDL_Surface* statsSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
    SDL_Texture* statsTex = SDL_CreateTextureFromSurface(renderer, statsSurface);
    SDL_DestroySurface(statsSurface);
    SDL_FRect statsRect = {50.0f, y, 400.0f, 35.0f};
    SDL_RenderTexture(renderer, statsTex, nullptr, &statsRect);
    SDL_DestroyTexture(statsTex);

    y += 70.0f;
    ligne = "Nombre de Defaites: " + to_string(joueur.getDefaites());
    statsSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
    statsTex = SDL_CreateTextureFromSurface(renderer, statsSurface);
    SDL_DestroySurface(statsSurface);
    statsRect = {50.0f, y, 400.0f, 35.0f};
    SDL_RenderTexture(renderer, statsTex, nullptr, &statsRect);
    SDL_DestroyTexture(statsTex);

    y += 70.0f;
    ligne = "Nombre de Victoires: " + to_string(joueur.getGains());
    statsSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
    statsTex = SDL_CreateTextureFromSurface(renderer, statsSurface);
    SDL_DestroySurface(statsSurface);
    statsRect = {50.0f, y, 400.0f, 35.0f};
    SDL_RenderTexture(renderer, statsTex, nullptr, &statsRect);
    SDL_DestroyTexture(statsTex);

    y += 70.0f;
    ligne = "Badges obtenus : ";
    statsSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
    statsTex = SDL_CreateTextureFromSurface(renderer, statsSurface);
    SDL_DestroySurface(statsSurface);
    statsRect = {50.0f, y, 400.0f, 35.0f};
    SDL_RenderTexture(renderer, statsTex, nullptr, &statsRect);
    SDL_DestroyTexture(statsTex);

    y += 60.0f;
    for (string badge : joueur.getBadges_liste()) 
    {
        int spriteW = 40;
        int spriteH = 40;

        // Sprite
        string path = "sprite/badges/" + badge + ".png";
        SDL_Surface* spriteSurf = IMG_Load(path.c_str());
        if (spriteSurf) 
        {
            SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
            SDL_DestroySurface(spriteSurf);
            SDL_FRect spriteRect = {50.0f, y, spriteW * 2, spriteH * 2};
            SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
            SDL_DestroyTexture(spriteTex);
        }

        // Texte
        SDL_Surface* textSurf = TTF_RenderText_Solid(font, badge.c_str(), badge.size(), blanc);
        SDL_Texture* textTex = SDL_CreateTextureFromSurface(renderer, textSurf);
        SDL_DestroySurface(textSurf);
        SDL_FRect textRect = {160.0f, y + 30.0f, (float)badge.size()*20, 32.0f};
        SDL_RenderTexture(renderer, textTex, nullptr, &textRect);
        SDL_DestroyTexture(textTex);
        y += spriteH * 3 + 20.0f;
    }

    //image de sacha
    string path = "sprite/Sacha.png";
    SDL_Surface* spriteSurf = IMG_Load(path.c_str());
    if (spriteSurf) 
    {
        SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
        SDL_DestroySurface(spriteSurf);
        SDL_FRect spriteRect = {900, 100, 200, 400};
        SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
        SDL_DestroyTexture(spriteTex);
    }

    SDL_RenderPresent(renderer);
}

//Choix du Leader avec lequel le joueur va combattre
Leader renderCase5(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font, const map<string, Leader>& leaders)
{
    int curseur = 0;
    bool echap = false;
    const SDL_Color blanc = {255, 255, 255, 255};

    const float spriteW = 56.0f;
    const float spriteH = 56.0f;
    const float curseurW = 348.0f;
    const float curseurH = 348.0f;

    string nom;
    SDL_Event event;
    while (SDL_WaitEvent(&event) && echap == false) 
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        float y = 30.0f;

        // Titre
        string ligne = "Liste des Pokemons des Leaders de gymnase";
        SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, ligne.c_str(),ligne.size(), blanc);
        SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
        SDL_DestroySurface(titreSurface);
        SDL_FRect titreRect = {50.0f, y, ligne.size()*20, 50.0f};
        SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
        SDL_DestroyTexture(titreTex);

        y += 60.0f;
        ligne = "Utilisez ↑ ↓ pour déplacer le curseur, ENTREE pour choisir";
        SDL_Surface* infoSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
        SDL_Texture* infoTex = SDL_CreateTextureFromSurface(renderer, infoSurface);
        SDL_DestroySurface(infoSurface);
        SDL_FRect infoRect = {50.0f, y, ligne.size()*20, 40.0f};
        SDL_RenderTexture(renderer, infoTex, nullptr, &infoRect);
        SDL_DestroyTexture(infoTex);

        y += 50.0f;
        SDL_Surface* instructionSurface = TTF_RenderText_Solid(font, "ECHAP pour revenir", 18, blanc);
        SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
        SDL_DestroySurface(instructionSurface);
        SDL_FRect instructionRect = {50.0f, y, 400.0f, 35.0f};
        SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
        SDL_DestroyTexture(instructionTex);

        int i = 0;
        y += 60.0f;
        for (const auto& pair : leaders) 
        {
            const Leader& leader = pair.second;

            // Sprite
            string path = "sprite/leaders/" + pair.first + ".png";
            SDL_Surface* spriteSurf = IMG_Load(path.c_str());
            if (spriteSurf) 
            {
                SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
                SDL_DestroySurface(spriteSurf);
                SDL_FRect spriteRect = {50.0f, y, spriteW * 2, spriteH * 2};
                SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
                SDL_DestroyTexture(spriteTex);
            }

            // Texte
            std::string ligne = "Nom: " + pair.first + " | Badge: " + leader.getBadge(); 
            SDL_Surface* textSurf = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
            SDL_Texture* textTex = SDL_CreateTextureFromSurface(renderer, textSurf);
            SDL_DestroySurface(textSurf);
            SDL_FRect textRect = {160.0f, y + 30.0f, 700.0f, 32.0f};
            SDL_RenderTexture(renderer, textTex, nullptr, &textRect);
            SDL_DestroyTexture(textTex);

            // Curseur
            if (i == curseur) 
            {
                path = "sprite/curseur.png";
                SDL_Surface* curseurSurf = IMG_Load(path.c_str());
                if (curseurSurf) {
                    SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, curseurSurf);
                    SDL_DestroySurface(curseurSurf);
                    SDL_FRect curseurRect = {900.0f, y, curseurW / 4, curseurH / 4};
                    SDL_RenderTexture(renderer, spriteTex, nullptr, &curseurRect);
                    SDL_DestroyTexture(spriteTex);
                }
                nom = pair.first;
            }

            i++;
            y += spriteH * 2 + 20.0f;
        }

        SDL_RenderPresent(renderer);

        // Gestion des événements
        if (event.type == SDL_EVENT_KEY_DOWN) 
        {
            if (event.key.key == SDLK_UP) 
            {
                if (curseur > 0) curseur--;
            } 
            else if (event.key.key == SDLK_DOWN) 
            {
                if (curseur < leaders.size() - 1) curseur++;
            } 
            else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) 
            {
                return leaders.at(nom);
            }
            if(event.key.key == SDLK_ESCAPE)
            {
                return Leader("vide");
            }
        } 
        else if (event.type == SDL_EVENT_QUIT) 
        {
            break;
        }
    }
}

//Choix du Maitre avec lequel le joueur va combatte
Maitre renderCase6(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font, const map<string, Maitre>& maitres)
{
    int curseur = 0;
    bool echap = false;
    const SDL_Color blanc = {255, 255, 255, 255};

    const float spriteW = 56.0f;
    const float spriteH = 56.0f;
    const float curseurW = 348.0f;
    const float curseurH = 348.0f;

    string nom;
    SDL_Event event;
    while (SDL_WaitEvent(&event) && echap == false) 
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        float y = 30.0f;

        // Titre
        string ligne = "Liste des Pokemons des Maitres de ligue";
        SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, ligne.c_str(),ligne.size(), blanc);
        SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
        SDL_DestroySurface(titreSurface);
        SDL_FRect titreRect = {50.0f, y, ligne.size()*20, 50.0f};
        SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
        SDL_DestroyTexture(titreTex);

        y += 60.0f;
        ligne = "Utilisez ↑ ↓ pour déplacer le curseur, ENTREE pour choisir";
        SDL_Surface* infoSurface = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
        SDL_Texture* infoTex = SDL_CreateTextureFromSurface(renderer, infoSurface);
        SDL_DestroySurface(infoSurface);
        SDL_FRect infoRect = {50.0f, y, ligne.size()*20, 40.0f};
        SDL_RenderTexture(renderer, infoTex, nullptr, &infoRect);
        SDL_DestroyTexture(infoTex);

        y += 50.0f;
        SDL_Surface* instructionSurface = TTF_RenderText_Solid(font, "ECHAP pour revenir", 18, blanc);
        SDL_Texture* instructionTex = SDL_CreateTextureFromSurface(renderer, instructionSurface);
        SDL_DestroySurface(instructionSurface);
        SDL_FRect instructionRect = {50.0f, y, 400.0f, 35.0f};
        SDL_RenderTexture(renderer, instructionTex, nullptr, &instructionRect);
        SDL_DestroyTexture(instructionTex);

        int i = 0;
        y += 60.0f;
        for (const auto& pair : maitres) 
        {
            const Maitre& maitre = pair.second;

            // Sprite
            std::string path = "sprite/maitres/" + pair.first + ".png";
            SDL_Surface* spriteSurf = IMG_Load(path.c_str());
            if (spriteSurf) 
            {
                SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
                SDL_DestroySurface(spriteSurf);
                SDL_FRect spriteRect = {50.0f, y, spriteW * 2, spriteH * 2};
                SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
                SDL_DestroyTexture(spriteTex);
            }

            // Texte
            std::string ligne = "Nom: " + pair.first; 
            SDL_Surface* textSurf = TTF_RenderText_Solid(font, ligne.c_str(), ligne.size(), blanc);
            SDL_Texture* textTex = SDL_CreateTextureFromSurface(renderer, textSurf);
            SDL_DestroySurface(textSurf);
            SDL_FRect textRect = {160.0f, y + 30.0f, ligne.size()*20, 32.0f};
            SDL_RenderTexture(renderer, textTex, nullptr, &textRect);
            SDL_DestroyTexture(textTex);

            // Curseur
            if (i == curseur) 
            {
                path = "sprite/curseur.png";
                SDL_Surface* curseurSurf = IMG_Load(path.c_str());
                if (curseurSurf) {
                    SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, curseurSurf);
                    SDL_DestroySurface(curseurSurf);
                    SDL_FRect curseurRect = {900.0f, y, curseurW / 4, curseurH / 4};
                    SDL_RenderTexture(renderer, spriteTex, nullptr, &curseurRect);
                    SDL_DestroyTexture(spriteTex);
                }
                nom = pair.first;
            }

            i++;
            y += spriteH * 2 + 20.0f;
        }

        SDL_RenderPresent(renderer);

        // Gestion des événements
        if (event.type == SDL_EVENT_KEY_DOWN) 
        {
            if (event.key.key == SDLK_UP) 
            {
                if (curseur > 0) curseur--;
            } 
            else if (event.key.key == SDLK_DOWN) 
            {
                if (curseur < maitres.size() - 1) curseur++;
            } 
            else if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) 
            {
                return maitres.at(nom);
            }
            if(event.key.key == SDLK_ESCAPE)
            {
                return Maitre("vide");
            }
        } 
        else if (event.type == SDL_EVENT_QUIT) 
        {

            break;
        }
    }
}

//ecran de combat
void renderFight_screen(SDL_Renderer* renderer, pokemon& poke_joueur, pokemon& poke_leader, bool tour_joueur, string res = "")
{
    TTF_Font* combat_font = TTF_OpenFont("Police combat.ttf", 24);
    SDL_Color noir = {0, 0, 0, 255};

    SDL_RenderClear(renderer);
    
    SDL_Surface* surface = IMG_Load("image_combat.png");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_DestroyTexture(texture);

    //setup pour le joueur
    string ligne = poke_joueur.getNomPokemon() + " - " + to_string(poke_joueur.getPv_actuel());
    SDL_Surface* joueur_surf = TTF_RenderText_Solid(combat_font, ligne.c_str(), ligne.size(), noir);
    SDL_Texture* joueur_tex = SDL_CreateTextureFromSurface(renderer, joueur_surf);
    SDL_DestroySurface(joueur_surf);
    SDL_FRect joueur_rect = {250, 600, ligne.size()*10, 40};
    SDL_RenderTexture(renderer, joueur_tex, nullptr, &joueur_rect);
    SDL_DestroyTexture(joueur_tex);

    string filename_joueur = "sprite/back/" + poke_joueur.getNomPokemon() + ".png";
    joueur_surf = IMG_Load(filename_joueur.c_str());
    if(joueur_surf)
    {
        joueur_tex = SDL_CreateTextureFromSurface(renderer, joueur_surf);
        SDL_DestroySurface(joueur_surf);
        joueur_rect = {250, 700, 200, 200};
        SDL_RenderTexture(renderer, joueur_tex, nullptr, &joueur_rect);
        SDL_DestroyTexture(joueur_tex);
    }

    //setup pour le leader
    ligne = poke_leader.getNomPokemon() + " - " + to_string(poke_leader.getPv_actuel());
    SDL_Surface* leader_surf = TTF_RenderText_Solid(combat_font, ligne.c_str(), ligne.size(), noir);
    SDL_Texture* leader_tex = SDL_CreateTextureFromSurface(renderer, leader_surf);
    SDL_DestroySurface(leader_surf);
    SDL_FRect leader_rect = {1100, 250, ligne.size()*10, 40};
    SDL_RenderTexture(renderer, leader_tex, nullptr, &leader_rect);
    SDL_DestroyTexture(leader_tex);

    string filename_leader = "sprite/" + poke_leader.getNomPokemon() + ".png";
    leader_surf = IMG_Load(filename_leader.c_str());
    if(leader_surf)
    {
        leader_tex = SDL_CreateTextureFromSurface(renderer, leader_surf);
        SDL_DestroySurface(leader_surf);
        leader_rect = {1100, 350, 200, 200};
        SDL_RenderTexture(renderer, leader_tex, nullptr, &leader_rect);
        SDL_DestroyTexture(leader_tex);
    }
    
    //dimensions de la boite
    SDL_FRect rect_ligne1 = {100, 1000, 800, 80};
    SDL_FRect rect_ligne2 = {100, 1100, 800, 80};
    string texte;
    //attaque du tour
    //texte qui sera dans la boite
    if(res != "") texte = res;
    else
    {
        if(tour_joueur)
        {
            if(poke_leader.getPv_actuel() == 0)
            {
                texte = poke_leader.getNomPokemon() + " est mort!";
            }
            else{texte = poke_joueur.getNomPokemon() + " a utilise " + poke_joueur.getAtk();}
        }
        else 
        {
            if(poke_joueur.getPv_actuel() == 0)
            {
                texte = poke_joueur.getNomPokemon() + " est mort!";
            }
            else
            {
                texte = poke_leader.getNomPokemon() + " a utilise " + poke_leader.getAtk();
            }
        }
    }
    if (texte.length() >= 20) 
    {
        size_t coupure = texte.rfind(' ', 20); // size_t c'est unsigned integer qui est retourné par rfind(), sizeof(), 
        if (coupure != std::string::npos) //si npos == -1 alors ça veut dire que la recherche a échoué
        {
            string ligne1 = texte.substr(0, coupure);
            string ligne2 = texte.substr(coupure + 1); // ignorer l’espace
            //ligne 1
            rect_ligne1 = {100, 1000, ligne1.size()*20, 80};
            SDL_Surface* boite_surf = TTF_RenderText_Solid(combat_font, ligne1.c_str(), ligne1.size(), noir);
            SDL_Texture* boite_tex = SDL_CreateTextureFromSurface(renderer, boite_surf);
            SDL_DestroySurface(boite_surf);
            SDL_RenderTexture(renderer, boite_tex, nullptr, &rect_ligne1);
            SDL_DestroyTexture(boite_tex);
            //ligne 2
            rect_ligne2 = {100, 1100, ligne2.size()*20, 80};
            boite_surf = TTF_RenderText_Solid(combat_font, ligne2.c_str(), ligne2.size(), noir);
            boite_tex = SDL_CreateTextureFromSurface(renderer, boite_surf);
            SDL_DestroySurface(boite_surf);
            SDL_RenderTexture(renderer, boite_tex, nullptr, &rect_ligne2);
            SDL_DestroyTexture(boite_tex);
        }
    }
    else
    {
        SDL_Surface* boite_surf = TTF_RenderText_Solid(combat_font, texte.c_str(), texte.size(), noir);
        SDL_Texture* boite_tex = SDL_CreateTextureFromSurface(renderer, boite_surf);
        SDL_DestroySurface(boite_surf);
        SDL_RenderTexture(renderer, boite_tex, nullptr, &rect_ligne1);
        SDL_DestroyTexture(boite_tex);
    }
    SDL_RenderPresent(renderer);
    SDL_Delay(2000);    

}

//ecran de fin de combat
void renderFight_endScreen(SDL_Renderer* renderer, bool victoire)
{
    TTF_Font* combat_font = TTF_OpenFont("Police combat.ttf", 24);
    SDL_Color noir = {0, 0, 0, 255};

    SDL_RenderClear(renderer);
    
    SDL_Surface* surface = IMG_Load("image_fin_combat.png");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_DestroyTexture(texture);

    string texte;
    string path;
    SDL_FRect spriteRect;
    if(victoire) 
    {
        path = "sprite/Sacha.png";
        texte = "Bravo, vous avez gagne !!";
        spriteRect = {600, 100, 200, 400};
    }
    else 
    {
        texte = "Vous avez perdu :(";
        path = "sprite/sacha sad.png";
        spriteRect = {500, 100, 500, 400};
    }

    SDL_Surface* spriteSurf = IMG_Load(path.c_str());
    if (spriteSurf) 
    {
        SDL_Texture* spriteTex = SDL_CreateTextureFromSurface(renderer, spriteSurf);
        SDL_DestroySurface(spriteSurf);
        SDL_RenderTexture(renderer, spriteTex, nullptr, &spriteRect);
        SDL_DestroyTexture(spriteTex);
    }

    SDL_FRect rect_ligne1 = {100, 1000, texte.size()*20, 80};
    SDL_Surface* boite_surf = TTF_RenderText_Solid(combat_font, texte.c_str(), texte.size(), noir);
    SDL_Texture* boite_tex = SDL_CreateTextureFromSurface(renderer, boite_surf);
    SDL_DestroySurface(boite_surf);
    SDL_RenderTexture(renderer, boite_tex, nullptr, &rect_ligne1);
    SDL_DestroyTexture(boite_tex);

    SDL_RenderPresent(renderer);

}

//Menu avec toutes les options
void renderAccueil(SDL_Renderer* renderer, TTF_Font* font_title, TTF_Font* font) 
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Fond noir
    SDL_RenderClear(renderer);
    SDL_Color blanc = {255, 255, 255, 255};

    // Titre
    SDL_Surface* titreSurface = TTF_RenderText_Solid(font_title, "Menu Principal", 14, blanc);
    SDL_Texture* titreTex = SDL_CreateTextureFromSurface(renderer, titreSurface);
    SDL_DestroySurface(titreSurface);
    SDL_FRect titreRect = {50.0f, 30.0f, 400.0f, 50.0f};
    SDL_RenderTexture(renderer, titreTex, nullptr, &titreRect);
    SDL_DestroyTexture(titreTex);

    // Options de menu
    const vector<string> options = {
        "1. Afficher pokemons et attributs",
        "2. Récupérer les points de vie des pokemons",
        "3. Changer l'ordre des pokemons dans l'equipe",
        "4. Afficher les statistiques du joueur",
        "5. Affronter un Leader de gymnase",
        "6. Affronter un maitre de ligue",
        "Echap pour quitter le jeu"
    };

    float y = 120.0f;
    for (const auto& texte : options) 
    {
        SDL_Surface* optSurf = TTF_RenderText_Solid(font, texte.c_str(), texte.size(), blanc);
        SDL_Texture* optTex = SDL_CreateTextureFromSurface(renderer, optSurf);
        SDL_DestroySurface(optSurf);

        SDL_FRect optRect = {50.0f, y, texte.size()*20, 40.0f};
        SDL_RenderTexture(renderer, optTex, nullptr, &optRect);
        SDL_DestroyTexture(optTex);

        y += 60.0f;
    }

    SDL_RenderPresent(renderer);

}

int main(int argc, char* argv[])
{

    // Création de la fenêtre
    SDL_Window* window = SDL_CreateWindow("Menu Pokemon", 1600, 1200, SDL_WINDOW_BORDERLESS);

    // Création du renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    // Chargement de l’image
    SDL_Surface* surface = IMG_Load("image_depart.png");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    //Afficher écran de démarrage
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_DestroyTexture(texture);
    SDL_RenderPresent(renderer);
    SDL_Delay(4000);

    //chargement des polices
    TTF_Init();
   
    TTF_Font* font_title = TTF_OpenFont("Pokemon Solid.ttf", 35);
    TTF_Font* font = TTF_OpenFont("Pokemon Solid.ttf", 24); 

    // Défini les options à afficher et les dictionnaires pour pokedex, joueur, leader, maitre
    string filename = "csv/pokemon.csv";

    vector<vector<string>> donnees = lire_fichier(filename, ',');
    map<string, pokemon> pokedex;
    for(const auto& ligne : donnees)
    {
        pokemon p = pokemon(ligne[0], ligne[1], ligne[2], stoi(ligne[3]), ligne[4], stoi(ligne[5]));
        pokedex.insert({ligne[0], p}); //pokedex.at("nom_pokemon") pour trouver le pokemon qu'on cherche
    }
    
    cout << "pokedex initialise " << endl;
    //intialisation du dictionnaire pour les types fait en static dans la classe type
    map<string, Leader> leaders;
    map<string, Maitre> maitres;
    map<string, Joueur> joueurs;
    filename = "csv/joueur.csv";
    donnees = lire_fichier(filename, ',');
    for(const auto& ligne : donnees)
    {
        //création du tableau compo avec les données lues : 
        vector<pokemon> compo;
        vector<string> nom_pokemon_compo = split(ligne[1], ';');
        for(string p_nom : nom_pokemon_compo)
        {
            if(p_nom != "")
            {
                try
                {
                    compo.push_back(pokedex.at(p_nom));
                }
                catch(const exception& e)
                {
                    cout << p_nom << endl;
                    cerr << e.what() << '\n';
                }
            }
            else
            {
                compo.push_back(pokemon());
            }
        }
        joueurs.insert({ligne[0], Joueur(ligne[0], compo)});
    }

    cout << "joueurs initialises" << endl;
    filename = "csv/leaders.csv";
    donnees = lire_fichier(filename, ',');
    for(const auto& ligne : donnees)
    {
        if (ligne.size() < 3) {
            cerr << "Erreur : ligne mal formée dans leaders.csv" << endl;
            continue;
        }
        //création du tableau compo avec les données lues : 
        vector<pokemon> compo;
        vector<string> nom_pokemon_compo = split(ligne[2], ';');
        for(string p_nom : nom_pokemon_compo)
        {
            if(p_nom != "" || p_nom != "\"")
            {
                try
                {
                    compo.push_back(pokedex.at(p_nom));
                }
                catch(const exception& e)
                {
                    cout << p_nom << endl;
                    cerr << e.what() << '\n';
                }
            }
            else if (p_nom == "")
            {
                compo.push_back(pokemon());
            }
        }
        leaders.insert({ligne[0], Leader(ligne[0],ligne[1], compo)});
    }

    cout << "Leaders initialises" << endl;

    filename = "csv/maitres.csv";

    donnees = lire_fichier(filename, ',');
    for(const auto& ligne : donnees)
    {
        //création du tableau compo avec les données lues : 
        vector<pokemon> compo;
        vector<string> nom_pokemon_compo = split(ligne[1], ';');
        for(string p_nom : nom_pokemon_compo)
        {
            if(p_nom != "" || p_nom != "\"")
            {
                try
                {
                    compo.push_back(pokedex.at(p_nom));
                }
                catch(const exception& e)
                {
                    cout << p_nom << endl;
                    cerr << e.what() << '\n';
                }
            }
            else if (p_nom == "")
            {
                compo.push_back(pokemon());
            }
        }
        maitres.insert({ligne[0], Maitre(ligne[0], compo)});
    }

    
    bool running = true;
    //boucle de jeu
    while(running)
    {
        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
            renderAccueil(renderer, font_title, font);                
            // Attendre que l'utilisateur appuie sur une touche (pour choisir son option) ou ferme la fenêtre
            SDL_Event event;
            bool jeu = true;
            while(jeu)
            {
                while (SDL_PollEvent(&event)) 
                {
                    if(event.type == SDL_EVENT_KEY_DOWN)
                    {
                        switch (event.key.key)
                        {
                        case SDLK_1:
                        {
                            float scrollOffset = 0.0f;
                            renderCase1(renderer, font, font_title, pokedex, scrollOffset);
                            SDL_Event event;
                            bool case1 = true;
                            while(case1)
                            {
                                while (SDL_PollEvent(&event))
                                {
                                    if (event.type == SDL_EVENT_QUIT) {
                                        running = false;
                                        case1 = false;
                                    }
                                    if (event.type == SDL_EVENT_KEY_DOWN) 
                                    {
                                        if(event.key.key == SDLK_ESCAPE)
                                        {
                                            case1 = false;
                                            renderAccueil(renderer, font_title, font);
                                        }
                                        
                                        if (event.key.key == SDLK_DOWN) 
                                        {
                                            scrollOffset += 20;
                                            renderCase1(renderer, font, font_title, pokedex, scrollOffset);
                                        }
                                        if (event.key.key == SDLK_UP) 
                                        {
                                            scrollOffset -= 20;
                                            renderCase1(renderer, font, font_title, pokedex, scrollOffset);
                                        }
                                        
                                    }
                                    if (event.type == SDL_EVENT_MOUSE_WHEEL) 
                                    {
                                        scrollOffset -= event.wheel.y * 20;
                                        renderCase1(renderer, font, font_title, pokedex, scrollOffset);
                                    }
                                }
                                SDL_Delay(20);
                            }
                            break;
                        }
                        case SDLK_2:
                        {
                            Joueur joueur = joueurs.at("Sacha");
                            vector<pokemon>& compo = joueur.getCompo();
                            for(pokemon& poke : compo)
                            {
                                poke.resetPv();
                            }
                            joueurs.erase(joueur.getName());
                            joueurs.insert({joueur.getName(), joueur});
                            renderCase2(renderer, font, font_title, joueur);
                            SDL_Event event;
                            bool case2 = true;
                            while(case2)
                            {
                                while (SDL_PollEvent(&event))
                                {
                                    if (event.type == SDL_EVENT_QUIT) {
                                        running = false;
                                        case2 = false;
                                    }
                                    if (event.type == SDL_EVENT_KEY_DOWN) 
                                    {
                                        if(event.key.key == SDLK_ESCAPE)
                                        {
                                            case2 = false;
                                            renderAccueil(renderer, font_title, font);
                                        }
                                    }
                                }
                                SDL_Delay(20);
                            }
                            break;
                        }
                        case SDLK_3:
                        {
                            Joueur joueur = joueurs.at("Sacha");
                            Joueur n_joueur = renderCase3(renderer, font_title, font, joueur);
                            SDL_Event event;
                            joueurs.erase(joueur.getName());
                            joueurs.insert({n_joueur.getName(), n_joueur});
                            bool case3 = true;
                            while(case3)
                            {
                                if(n_joueur.getCompo() == joueur.getCompo())
                                {
                                    case3 = false;
                                    renderAccueil(renderer, font_title, font);
                                }
                                else
                                {
                                    joueur = joueurs.at("Sacha");
                                    n_joueur = renderCase3(renderer, font_title, font, joueur);
                                    joueurs.erase(joueur.getName());
                                    joueurs.insert({n_joueur.getName(), n_joueur});
                                }
                            }
                            break;
                        }
                        case SDLK_4:
                        {
                            Joueur joueur = joueurs.at("Sacha");
                            renderCase4(renderer, font_title, font, joueur);
                            SDL_Event event;
                            bool case3 = true;
                            while(case3)
                            {
                                while (SDL_PollEvent(&event))
                                {
                                    if (event.type == SDL_EVENT_QUIT) {
                                        running = false;
                                        case3 = false;
                                    }
                                    if (event.type == SDL_EVENT_KEY_DOWN) 
                                    {
                                        if(event.key.key == SDLK_ESCAPE)
                                        {
                                            case3 = false;
                                            renderAccueil(renderer, font_title, font);
                                        }
                                    }
                                }
                                SDL_Delay(20);
                            }
                            break;
                        }
                        case SDLK_5:
                        {
                            Joueur joueur = joueurs.at("Sacha");
                            Leader leader = renderCase5(renderer, font_title, font, leaders);

                            
                            bool tour_joueur = true;
                            int i = 0;
                            int j = 0;
                            bool fin = false;
                            
                            pokemon poke_joueur = joueur.getCompo()[i];

                            while(poke_joueur.getPv_actuel() == 0 && !fin)
                            {
                                poke_joueur = joueur.getCompo()[i];
                                i++;
                                if(i >= joueur.getCompo().size()) fin = true;
                            }
                            if(i!=0) i--;

                            if(leader.getName() == "vide") fin = true;
                            if(!fin)
                            {
                                //vérification que le joueur a toujours des pokemons pour jouer
                                pokemon poke_leader = leader.getCompo()[j];
                                poke_joueur = joueur.getCompo()[i];
                                while(!fin)
                                {
                                    poke_joueur = joueur.getCompo()[i];
                                    poke_leader = leader.getCompo()[j];
                                    if(tour_joueur)
                                    {
                                        renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur);
                                        string res = joueur.attaque(leader, i, j);
                                        poke_leader = leader.getCompo()[j];
                                        if(res != "")
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur, res);
                                        }
                                        renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur, res);
                                        if(poke_leader.getPv_actuel() <= 0) 
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur);
                                            j++;
                                            if(j >= leader.getCompo().size()) fin = true;  
                                        } 
                                        tour_joueur = false;
                                    }
                                    else 
                                    {
                                        renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur);
                                        string res = leader.attaque(joueur, j, i);
                                        poke_joueur = joueur.getCompo()[i];
                                        if(res != "")
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur, res);
                                        }
                                        //reutilisation de res ici pour que le texte reste dans la boite, sinon on a l'impression que le pokémon attaque dex fois
                                        renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur, res);
                                        if(poke_joueur.getPv_actuel() <= 0) 
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_leader, tour_joueur);
                                            i++;
                                            if(i >= joueur.getCompo().size()) fin = true;
                                        }
                                        tour_joueur = true;
                                    }
                                }
                                bool victoire = true;
                                for(pokemon poke : leader.getCompo())
                                {
                                    if(poke.getPv_actuel() != 0) victoire = false;
                                }
                                if(victoire)
                                {
                                    joueur.upGains();
                                    joueur.setBadges_liste(leader.getBadge());
                                }
                                else joueur.upDefaites();
                                renderFight_endScreen(renderer, victoire);
                                SDL_Event event;
                                bool rester = true;
                                while(rester)
                                {
                                    while (SDL_PollEvent(&event))
                                    {
                                        if (event.type == SDL_EVENT_QUIT) {rester = false;}
                                        if (event.type == SDL_EVENT_KEY_DOWN) 
                                        {
                                            if(event.key.key == SDLK_ESCAPE)
                                            {
                                                rester = false;
                                            }
                                        }
                                    }
                                    SDL_Delay(20);
                                }
                                joueurs.erase(joueur.getName());
                                joueurs.insert({joueur.getName(), joueur});
                            }
                            renderAccueil(renderer, font_title, font);
                            break;
                        }
                        case SDLK_6:
                        {
                            Joueur joueur = joueurs.at("Sacha");
                            Maitre maitre = renderCase6(renderer, font_title, font, maitres);

                            
                            bool tour_joueur = true;
                            int i = 0;
                            int j = 0;
                            bool fin = false;
                            //vérification que le joueur a toujours des pokemons pour jouer
                            pokemon poke_joueur = joueur.getCompo()[i];
                            while(poke_joueur.getPv_actuel() == 0 && !fin)
                            {
                                poke_joueur = joueur.getCompo()[i];
                                i++;
                                if(i >= joueur.getCompo().size()) fin = true;
                            }
                            if(i!=0) i--;
                            if(maitre.getName() == "vide") fin = true;

                            if(!fin)
                            {
                                pokemon poke_maitre = maitre.getCompo()[j];
                                while(!fin)
                                {
                                    poke_joueur = joueur.getCompo()[i];
                                    poke_maitre = maitre.getCompo()[j];
                                    if(tour_joueur)
                                    {
                                        renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur);
                                        string res = joueur.attaque(maitre, i, j);
                                        poke_maitre = maitre.getCompo()[j];
                                        if(res != "")
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur, res);
                                        }
                                        //reutilisation de res ici pour que le texte reste dans la boite, sinon on a l'impression que le pokémon attaque dex fois
                                        renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur, res);
                                        if(poke_maitre.getPv_actuel() <= 0) 
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur);
                                            j++;
                                            if(j >= maitre.getCompo().size())
                                            {
                                                fin = true;
                                            }  
                                        }
                                        tour_joueur = false;
                                    }
                                    else 
                                    {
                                        renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur);
                                        string res = maitre.attaque(joueur, j, i);
                                        poke_joueur = joueur.getCompo()[i];
                                        if(res != "")
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur, res);
                                        }
                                        renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur);
                                        if(poke_joueur.getPv_actuel() <= 0) 
                                        {
                                            renderFight_screen(renderer, poke_joueur, poke_maitre, tour_joueur);
                                            i++;
                                            if(i >= joueur.getCompo().size())
                                            {
                                                fin = true;
                                            }
                                        }
                                        tour_joueur = true;
                                    }
                                }
                                bool victoire = true;
                                for(pokemon poke : maitre.getCompo())
                                {
                                    if(poke.getPv_actuel() != 0) victoire = false;
                                }
                                if(victoire)
                                {
                                    joueur.upGains();
                                }
                                else joueur.upDefaites();
                                renderFight_endScreen(renderer, victoire);
                                SDL_Event event;
                                bool rester = true;
                                while(rester)
                                {
                                    while (SDL_PollEvent(&event))
                                    {
                                        if (event.type == SDL_EVENT_QUIT) {rester = false;}
                                        if (event.type == SDL_EVENT_KEY_DOWN) 
                                        {
                                            if(event.key.key == SDLK_ESCAPE)
                                            {
                                                rester = false;
                                            }
                                        }
                                    }
                                    SDL_Delay(20);
                                }
                                joueurs.erase(joueur.getName());
                                joueurs.insert({joueur.getName(), joueur});
                            }
                            renderAccueil(renderer, font_title, font);
                            break;
                        }
                        case SDLK_ESCAPE:
                        {
                            running = false;
                            jeu = false;
                            break;
                        }
                        }
                    }
                    SDL_Delay(20);
                    // Nettoyage
                }
            }
        }
        SDL_Delay(15);
    }    
    TTF_CloseFont(font);
    TTF_CloseFont(font_title);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    
    // Initialiser SDL_ttf pour le texte

    return 0;
}
