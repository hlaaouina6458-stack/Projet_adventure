//  ObstacleFactory.cpp  –  Fabrique d'obstacles polymorphes
#include "ObstacleFactory.h"
#include <cstdlib>
#include <cmath>
#include "Constants.h"

using namespace GameConstants;
using namespace ObstacleData;

// ── Spawn générique niveau 1-3 ────────────────────────────────
std::unique_ptr<Obstacle> ObstacleFactory::spawnPrimaire(const OType& t) {
    float x = (float)(std::rand() % (int)(800 - 60)) + 10.f;
    float y = -t.h - 10.f;
    float vy = t.speed + (float)(std::rand() % 80);
    float vx = ((float)(std::rand() % 100) / 100.f - 0.5f) * 100.f;
    float rs = ((float)(std::rand() % 200) / 100.f - 1.f) * 3.5f;
    return std::make_unique<PrimaireObstacle>(x, y, t.w, t.h, vx, vy, rs,
        t.color, t.label, t.emoji,
        t.shapeType, 0);
}

std::unique_ptr<Obstacle> ObstacleFactory::spawnCollege(const OType& t) {
    float x, y, vx, vy;
    float rs = ((float)(std::rand() % 200) / 100.f - 1.f) * 2.5f;
    if (t.moveType == 0) {
        x = (float)(std::rand() % (int)(800 - 60)) + 10.f;
        y = -t.h - 10.f;
        vy = t.speed + (float)(std::rand() % 80);
        vx = ((float)(std::rand() % 100) / 100.f - 0.5f) * 100.f;
    }
    else {
        bool fromLeft = (std::rand() % 2 == 0);
        x = fromLeft ? -t.w - 10.f : 810.f;
        y = (float)(std::rand() % (int)(GROUND_Y - 100.f)) + 50.f;
        vx = fromLeft ? t.speed : -t.speed;
        vy = ((float)(std::rand() % 100) / 100.f - 0.2f) * 80.f;
    }
    return std::make_unique<CollegeObstacle>(x, y, t.w, t.h, vx, vy, rs,
        t.color, t.label, t.emoji,
        t.shapeType, 0);
}

std::unique_ptr<Obstacle> ObstacleFactory::spawnLycee(const OType& t) {
    float x, y, vx, vy;
    float rs = ((float)(std::rand() % 200) / 100.f - 1.f) * 3.5f;
    if (t.moveType == 0) {
        x = (float)(std::rand() % (int)(800 - 60)) + 10.f;
        y = -t.h - 180.f - (float)(std::rand() % 120);
        vy = t.speed + (float)(std::rand() % 80);
        vx = ((float)(std::rand() % 100) / 100.f - 0.5f) * 100.f;
    }
    else {
        bool fromLeft = (std::rand() % 2 == 0);
        x = fromLeft ? -t.w - 200.f : 1000.f;
        y = (float)(std::rand() % (int)(GROUND_Y * 0.35f)) + 100.f;
        vx = fromLeft ? t.speed : -t.speed;
        vy = 0.f;
    }
    return std::make_unique<LyceeObstacle>(x, y, t.w, t.h, vx, vy, rs,
        t.color, t.label, t.emoji,
        t.shapeType, 0);
}

std::unique_ptr<Obstacle> ObstacleFactory::spawnUni(const OType& t, int role) {
    float x, y, vx, vy;
    float rs = ((float)(std::rand() % 200) / 100.f - 1.f) * 4.5f;
    if (role == 0) {
        // Au sol : arrive par le côté
        bool fromLeft = (std::rand() % 2 == 0);
        x = fromLeft ? -t.w - 10.f : 810.f;
        y = GROUND_Y - t.h;
        vx = fromLeft ? t.speed * 0.75f : -t.speed * 0.75f;
        vy = 0.f;
    }
    else {
        // Aérien : tombe du haut
        x = (float)(std::rand() % (int)(800 - (int)t.w - 20)) + 10.f;
        y = -t.h - 10.f;
        vy = t.speed * 0.72f;
        vx = ((float)(std::rand() % 100) / 100.f - 0.5f) * 35.f;
    }
    return std::make_unique<UniObstacle>(x, y, t.w, t.h, vx, vy, rs,
        t.color, t.label, t.emoji,
        t.shapeType, role);
}

// ── Point d'entrée principal ──────────────────────────────────
std::unique_ptr<Obstacle> ObstacleFactory::spawn(int level, int& lastRole,
    float /*groundY*/) {
    const auto& types = *ALL_TYPES[level];

    if (level == 3) {
        // Alternance obligatoire sol/aérien
        int role = (lastRole == -1) ? (std::rand() % 2) : (1 - lastRole);
        lastRole = role;

        // Filtre les types selon le rôle
        std::vector<int> candidates;
        for (int i = 0; i < (int)types.size(); ++i)
            if (types[i].moveType == role)
                candidates.push_back(i);
        if (candidates.empty()) return nullptr;

        int idx = candidates[std::rand() % (int)candidates.size()];
        return spawnUni(types[idx], role);
    }

    int idx = std::rand() % (int)types.size();
    if (level == 0) return spawnPrimaire(types[idx]);
    if (level == 1) return spawnCollege(types[idx]);
    return spawnLycee(types[idx]);
}