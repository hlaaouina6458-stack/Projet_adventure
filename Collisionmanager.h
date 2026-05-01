#pragma once
//  CollisionManager.h  –  Gestion des chocs joueur/obstacles
//  "Décrire le choc du joueur avec les obstacles"
//  Surcharge d'opérateurs, encapsulation

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Obstacle.h"
#include "Player.h"

// Résultat d'un test de collision
struct CollisionResult {
    bool      hit;         // collision détectée ?
    sf::Color hitColor;    // couleur de l'obstacle touché
    int       hitIndex;    // index dans le vecteur (-1 si aucun)
};

class CollisionManager {
public:
    CollisionManager() = default;

    // Teste le joueur contre tous les obstacles actifs.
    // Désactive l'obstacle touché et retourne le résultat.
    CollisionResult check(
        Player& player,
        std::vector<std::unique_ptr<Obstacle>>& obstacles,
        int level);

    // Teste si le joueur touche le certificat
    bool checkCert(const Player& player,
        float certX, float certY,
        float certW, float certH) const;

private:
    // Boîte AABB réduite pour la hitbox du joueur
    sf::FloatRect playerHitbox(const Player& player) const;
};