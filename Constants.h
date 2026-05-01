#pragma once
//  Constants.h  –  Toutes les constantes du jeu
//  "Contrôler les constantes : hauteur, largeur, etc."

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

namespace GameConstants {

    // ── Fenêtre ──────────────────────────────────────────────
    constexpr unsigned int WINDOW_W = 800;
    constexpr unsigned int WINDOW_H = 600;
    constexpr unsigned int FPS_LIMIT = 60;

    // ── Joueur ───────────────────────────────────────────────
    constexpr float PLAYER_W = 196.f;
    constexpr float PLAYER_H = 225.f;
    constexpr float GROUND_Y = 650.f - 105.f;   
    constexpr float GRAVITY = 950.f;
    constexpr float JUMP_FORCE = -520.f;
    constexpr float MOVE_SPEED = 270.f;

    // ── Certificat ───────────────────────────────────────────
    constexpr float CERT_W = 54.f;
    constexpr float CERT_H = 68.f;

    // ── Avertissement ────────────────────────────────────────
    constexpr float WARNING_DURATION = 3.5f;

    // ── Niveaux ──────────────────────────────────────────────
    constexpr int   NUM_LEVELS = 4;
    constexpr float INVINCIBILITY_TIME = 2.0f;
    constexpr float BETWEEN_PAUSE = 2.0f;
    constexpr float LVL4_SPAWN_COOLDOWN = 1.5f;

    // ── Défilement du fond ───────────────────────────────────
    constexpr float BG_SPEEDS[NUM_LEVELS] = { 130.f, 160.f, 190.f, 220.f };

    // ── Durée de chaque niveau (secondes) ────────────────────
    constexpr float TOTAL_TIMES[NUM_LEVELS] = { 30.f, 35.f, 40.f, 50.f };

    // ── Score : malus/bonus ───────────────────────────────────
    constexpr int SCORE_ON_HIT[NUM_LEVELS] = { 5, 8, 10, 12 };
    constexpr int SCORE_ON_MISS[NUM_LEVELS] = { 2, 3,  4,  5 };

    // ── Intervalles de spawn (5 phases par niveau) ───────────
    constexpr float SPAWN_TABLES[NUM_LEVELS][5] = {
        {1.4f, 1.1f, 0.9f, 0.7f, 0.5f},
        {3.0f, 2.5f, 2.0f, 1.6f, 1.2f},
        {1.1f, 0.8f, 0.6f, 0.4f, 0.7f},
        {3.2f, 2.8f, 2.4f, 2.0f, 1.6f}
    };

    // ── Amplitude zigzag par niveau ───────────────────────────
    constexpr float ZIGZAG_AMTS[NUM_LEVELS] = { 0.f, 0.2f, 0.8f, 0.f };

    // ── Textes HUD ────────────────────────────────────────────
    const std::string LVL_NAMES[NUM_LEVELS] = {
        "NIVEAU 1 - PRIMAIRE",
        "NIVEAU 2 - COLLEGE",
        "NIVEAU 3 - LYCEE",
        "NIVEAU 4 - UNIVERSITE"
    };

    const std::string CERT_LABELS[NUM_LEVELS] = { "CERTIF","BREVET","BAC","LICENCE" };
    const std::string CERT_MESSAGES[NUM_LEVELS] = {
        "Va chercher ton Certificat du Cycle Primaire !",
        "Va chercher ton Brevet - tu l'as merite !",
        "Va chercher ton BAC - le lycee est termine !",
        "Va chercher ta Licence - fin du parcours !"
    };
    const std::string WARN_TITLES[NUM_LEVELS] = {
        "", "ATTENTION ! Niveau College",
        "ATTENTION ! Niveau Lycee", "ATTENTION ! Niveau Universite"
    };
    const std::string WARN_SUBS[NUM_LEVELS] = {
        "",
        "Evite les mauvaises influences : reseaux sociaux, mauvais amis...",
        "Le bac approche ! Evite echecs, angoisse, mauvaises frequentations !",
        "La vie pro commence ! Evite burnout, dettes, plagiat !"
    };
    const std::string GO_TITLES[NUM_LEVELS] = { "ECHEC !","REDOUBLEMENT !","ECHEC AU BAC !","ECHEC UNIVERSITAIRE !" };
    const std::string GO_SUBS[NUM_LEVELS] = { "Tu as perdu toutes tes vies !","Les mauvaises influences t'ont eu...","Le lycee a eu raison de toi !","L'universite t'a depasse !" };
    const std::string GO_SUBS2[NUM_LEVELS] = { "Recommence et fais mieux !","Reste concentre sur tes etudes !","Travaille plus et reviens !","Persevere, tu peux le faire !" };
    const std::string WIN_TITLES[NUM_LEVELS] = { "CERTIFICAT OBTENU !","BREVET OBTENU !","BAC OBTENU !","LICENCE OBTENUE !" };
    const std::string WIN_SUB1[NUM_LEVELS] = {
        "Tu as obtenu le Certificat du Cycle Primaire !",
        "Bravo ! Tu as resiste aux mauvaises influences !",
        "Felicitations ! Tu as decroches ton BAC !",
        "BRAVO ! Tu as termine tout le parcours scolaire !"
    };
    const std::string WIN_SUB2[NUM_LEVELS] = {
        "Continue comme ca !","Tu as obtenu le Brevet des Colleges !",
        "Le lycee est termine avec succes !","Tu as obtenu ta Licence universitaire !"
    };
    const std::string WIN_SUB3[NUM_LEVELS] = {
        "Le niveau 2 (College) est debloque !","Le niveau 3 (Lycee) est debloque !",
        "Le niveau 4 (Universite) est debloque !","Felicitations, tu as tout termine !"
    };
    const std::string BETWEEN_MSGS[NUM_LEVELS] = {
        "Vie perdue ! Reprendre dans...",
        "Une mauvaise influence t'a touche !\nFais attention, reprends dans...",
        "Un obstacle du lycee t'a rattrape !\nConcentre-toi, reprends dans...",
        "La pression universitaire t'a eu !\nTiens bon, reprends dans..."
    };

    // ── Couleurs par niveau ───────────────────────────────────
    const sf::Color LIFE_COLORS[NUM_LEVELS] = {
        sf::Color(220,50,50), sf::Color(255,140,0),
        sf::Color(220,80,80), sf::Color(180,60,200)
    };
    const sf::Color LVL_COLORS[NUM_LEVELS] = {
        sf::Color(255,215,0), sf::Color(255,160,0),
        sf::Color(220,100,100), sf::Color(200,100,220)
    };
    const sf::Color CERT_BAND_COLORS[NUM_LEVELS] = {
        sf::Color(255,200,0), sf::Color(255,140,0),
        sf::Color(220,80,80), sf::Color(180,60,200)
    };

} // namespace GameConstants