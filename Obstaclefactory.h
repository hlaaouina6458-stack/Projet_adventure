#pragma once
//  ObstacleFactory.h  –  Fabrique d'obstacles (Factory pattern)
//  Template (générique), héritage, polymorphisme
//  Namespace


#include <memory>
#include <vector>
#include <cstdlib>
#include "Obstacle.h"
#include "Constants.h"

namespace ObstacleData {

    // ── Définitions des types par niveau ──────────────────────
    // Niveau 1 - Primaire
    const std::vector<OType> LVL1_TYPES = {
        {"LIVRE","",sf::Color(231,76,60), 170.f,44.f,44.f,0,0},
        {"CRAYON", "",sf::Color(142,68,173),200.f,44.f,44.f,0,0},
        {"REGLE","",sf::Color(41,128,185),175.f,44.f,44.f,0,0},
        {"SAC",  "",sf::Color(230,126,34),250.f,44.f,44.f,0,0},
    };
    // Niveau 2 - Collège
    const std::vector<OType> LVL2_TYPES = {
        {"MAUVAIS AMI",  "AMI?",sf::Color(180,60,60),   90.f,54.f,54.f,0,0},
        {"INSTA",        "INST",sf::Color(193,53,132),  100.f,50.f,50.f,0,0},
        {"TIKTOK",       "TIK", sf::Color(0,0,0),       110.f,50.f,50.f,0,0},
        {"CIGARETTE",    "CIG", sf::Color(120,120,120),  95.f,46.f,46.f,0,0},
        {"JEU EXCESSIF", "JEU", sf::Color(60,60,180),    85.f,54.f,54.f,0,0},
        {"DROG", "DROG",sf::Color(150,30,30),   100.f,58.f,58.f,0,0},
    };
    // Niveau 3 - Lycée
    const std::vector<OType> LVL3_TYPES = {
        {"ECHEC BAC",  "BAC",sf::Color(200,50,50),  170.f,50.f,50.f,0,0},
        {"DEPRESSION", "DEP",sf::Color(60,60,120),  200.f,54.f,54.f,1,0},
        {"ALCOOL",     "ALC",sf::Color(80,180,80),  210.f,50.f,50.f,0,0},
        {"VIOLENCE",   "VIO",sf::Color(180,30,30),  200.f,56.f,56.f,0,0},
        {"ISOLEMENT",  "ISO",sf::Color(0,0,0),      180.f,50.f,50.f,0,0},
        {"ANGOISSE",   "ANG",sf::Color(160,160,40), 190.f,48.f,48.f,0,0},
    };
    // Niveau 4 - Université
    const std::vector<OType> LVL4_TYPES = {
        {"ENDETTEMENT","DET",sf::Color(255,140,0), 150.f,62.f,62.f,0,0},
        {"CHOMAGE",    "CHO",sf::Color(255,140,0), 240.f,52.f,58.f,0,0},
        {"PRESSION",   "PRS",sf::Color(128,0,128), 180.f,56.f,56.f,0,1},
        {"STRESS MAX", "MAX",sf::Color(255,0,0),   200.f,50.f,62.f,0,2},
        {"ABANDON UNI","ABN",sf::Color(255,140,0), 200.f,54.f,54.f,0,0},
        {"DIPLOME NUL","DIP",sf::Color(0,0,255),   230.f,50.f,58.f,0,1},
        {"BURNOUT",    "BRN",sf::Color(255,0,0),   150.f,60.f,60.f,1,1},
        
    };

    // Pointeurs constants vers chaque table
    const std::vector<OType>* const ALL_TYPES[4] = {
        &LVL1_TYPES, &LVL2_TYPES, &LVL3_TYPES, &LVL4_TYPES
    };

} 

// ── Fabrique : crée un obstacle polymorphe selon le niveau ────
class ObstacleFactory {
public:
    
    static std::unique_ptr<Obstacle> spawn(int level, int& lastRole,
        float groundY);

private:
    // Helpers internes
    static std::unique_ptr<Obstacle> spawnPrimaire(const OType& t);
    static std::unique_ptr<Obstacle> spawnCollege(const OType& t);
    static std::unique_ptr<Obstacle> spawnLycee(const OType& t);
    static std::unique_ptr<Obstacle> spawnUni(const OType& t, int role);
};