#pragma once
//  ParticleSystem.h  –  Système de particules
//   Encapsulation, struct + classe

#include <SFML/Graphics.hpp>
#include <vector>

struct Particle {
    float     x, y;
    float     vx, vy;
    float     radius;
    float     life;   
    sf::Color color;
};

class ParticleSystem {
public:
    ParticleSystem() = default;

    // Ajoute des particules à la position (px,py) avec la couleur col
    void emit(float px, float py, sf::Color col, int count = 14);

    // Met à jour toutes les particules (gravité + durée de vie)
    void update(float dt);

    // Dessine toutes les particules actives
    void draw(sf::RenderWindow& window) const;

    // Vide le système
    void clear();

private:
    std::vector<Particle> m_particles;
};