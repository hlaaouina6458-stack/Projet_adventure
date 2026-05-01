//  CollisionManager.cpp  –  Détection de chocs 
//  Utilise operator== surchargé de Obstacle
#include "CollisionManager.h"
#include "Constants.h"
#include <algorithm>

using namespace GameConstants;

// Hitbox réduite du joueur (marges de 8/10 px)
sf::FloatRect CollisionManager::playerHitbox(const Player& player) const {
    float h = player.isCrouching() ? PLAYER_H * 0.5f : PLAYER_H;
    return { player.getX() + 10.f,
             player.getY() + 8.f,
             PLAYER_W - 20.f,
             h - 16.f };
}

CollisionResult CollisionManager::check(
    Player& player,
    std::vector<std::unique_ptr<Obstacle>>& obstacles,
    int /*level*/)
{
    CollisionResult result{ false, sf::Color::White, -1 };

    if (player.isInvincible()) return result;

    sf::FloatRect box = playerHitbox(player);

    for (int i = 0; i < (int)obstacles.size(); ++i) {
        auto& obs = obstacles[i];
        if (!obs->isActive()) continue;

        // Utilise l'opérateur surchargé (cours : surcharge d'opérateurs)
        if (*obs == box) {
            result.hit = true;
            result.hitColor = obs->getColor();
            result.hitIndex = i;
            obs->setActive(false);
            break;
        }
    }
    return result;
}

bool CollisionManager::checkCert(const Player& player,
    float cx, float cy,
    float cw, float ch) const {
    sf::FloatRect playerBox = playerHitbox(player);
    sf::FloatRect certBox = { cx, cy, cw, ch };
    return playerBox.intersects(certBox);
}