#pragma once
//  ResourceManager.h  –  Chargement & cache des ressources
//  Répond au point 3 : "Initialiser le jeu, charger les images"
//  Concept du cours : Encapsulation, classe template (générique)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <memory>
#include "GameException.h"

// ── Suppression du fond blanc d'une image ────────────────────
void removeWhiteBackground(sf::Image& img, sf::Uint8 threshold = 180);

// ── Chargement sécurisé de textures ──────────────────────────
// Lève ResourceLoadException si le fichier est introuvable
// et qu'aucune couleur de repli n'est fournie.

class ResourceManager {
public:
    ResourceManager() = default;
    // Empêche la copie (encapsulation stricte de la musique SFML)
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // ── Textures ──────────────────────────────────────────────
    // Charge une texture sprite (supprime le fond blanc).
    // En cas d'échec, utilise la couleur de repli.
    sf::Texture loadSpriteTex(const std::string& file,
        sf::Color fallback = sf::Color::Cyan);

    // Charge une texture de fond (répétable).
    sf::Texture loadBgTex(const std::string& file,
        sf::Color fallback = sf::Color(40, 80, 120));

    // ── Police de caractères ──────────────────────────────────
    void loadFont(sf::Font& font, const std::string& file);

    // ── Musique ───────────────────────────────────────────────
    bool openMusic(sf::Music& music, const std::string& file);
};