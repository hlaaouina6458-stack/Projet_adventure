//  ResourceManager.cpp
#include "ResourceManager.h"
#include <SFML/Graphics.hpp>

// ── Supprime le fond blanc d'une image ───────────────────────
void removeWhiteBackground(sf::Image& img, sf::Uint8 threshold) {
    sf::Vector2u size = img.getSize();
    for (unsigned y = 0; y < size.y; ++y)
        for (unsigned x = 0; x < size.x; ++x) {
            sf::Color c = img.getPixel(x, y);
            if (c.r > threshold && c.g > threshold && c.b > threshold)
                img.setPixel(x, y, sf::Color::Transparent);
            else if (c.r > 200 && c.g > 190 && c.b > 180 && c.a > 200) {
                int avg = (c.r + c.g + c.b) / 3;
                int alphaDiff = std::max(0, avg - 150);
                sf::Uint8 alpha = (sf::Uint8)std::max(0, std::min(255, 255 - alphaDiff * 2));
                if (alpha < c.a)
                    img.setPixel(x, y, sf::Color(c.r, c.g, c.b, alpha));
            }
        }
}

// ── Charge une texture sprite ─────────────────────────────────
sf::Texture ResourceManager::loadSpriteTex(const std::string& file,
    sf::Color fallback) {
    sf::Texture tex;
    sf::Image   img;
    if (img.loadFromFile(file)) {
        removeWhiteBackground(img);
        tex.loadFromImage(img);
    }
    else {
        // Repli silencieux : couleur de fallback
        sf::Image fb;
        fb.create(60, 85, fallback);
        tex.loadFromImage(fb);
    }
    return tex;
}

// ── Charge une texture de fond ────────────────────────────────
sf::Texture ResourceManager::loadBgTex(const std::string& file,
    sf::Color fallback) {
    sf::Texture tex;
    if (!tex.loadFromFile(file)) {
        sf::Image img;
        img.create(800, 600, fallback);
        tex.loadFromImage(img);
    }
    tex.setRepeated(true);
    return tex;
}

// ── Charge une police ─────────────────────────────────────────
// Lève ResourceLoadException si introuvable
void ResourceManager::loadFont(sf::Font& font, const std::string& file) {
    if (!font.loadFromFile(file))
        throw GameExceptions::ResourceLoadException(file);
}

// ── Ouvre un fichier audio ────────────────────────────────────
bool ResourceManager::openMusic(sf::Music& music, const std::string& file) {
    return music.openFromFile(file);
}