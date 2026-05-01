#pragma once
//  HUD.h  –  Affichage tête haute (vie, temps, score)
//  "Contrôler le mécanisme de jeu"
//  Encapsulation, classe avec attributs privés

#include <SFML/Graphics.hpp>
#include "Constants.h"

// Fonctions utilitaires de dessin (réutilisées dans plusieurs écrans)
void drawRoundedBar(sf::RenderWindow& window, sf::Vector2f position,
    float length, float height, float radius, sf::Color color);

void drawGradientRoundedBar(sf::RenderWindow& window, sf::Vector2f pos,
    float width, float height, float radius, float progress);

class HUD {
public:
    HUD(sf::Font& ravie, sf::Font& verdana);

    // Affiche le HUD complet pendant la partie
    void draw(sf::RenderWindow& window,
        int  level,
        int  lives,
        int  score,
        float timeLeft,
        int  lvl4LastRole) const;

    // Affiche le panneau "Vie perdue"
    void drawBetweenLives(sf::RenderWindow& window, int level,
        float betweenTimer) const;

    // Affiche le panneau "Game Over"
    void drawGameOver(sf::RenderWindow& window, int level, int score,
        bool& restartClicked, float& btnCool) const;

    // Affiche le panneau "Victoire"
    void drawWin(sf::RenderWindow& window, int level, int score,
        bool& nextClicked, float& btnCool,
        const std::vector<struct Confetto>& confetti,
        const sf::Texture& diplomaTex) const;

    // Affiche le message d'avertissement en début de niveau
    void drawWarning(sf::RenderWindow& window, int level,
        float alpha) const;

    // Affiche le message "Va chercher ton certificat"
    void drawCertMessage(sf::RenderWindow& window, int level,
        float certGlow) const;

private:
    sf::Font& m_ravie;
    sf::Font& m_verdana;
};