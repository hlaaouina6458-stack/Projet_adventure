//  ParticleSystem.cpp
#include "ParticleSystem.h"
#include <cstdlib>
#include <algorithm>

void ParticleSystem::emit(float px, float py, sf::Color col, int count) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        p.x = px;
        p.y = py;
        p.vx = ((float)(std::rand() % 200) / 100.f - 1.f) * 190.f;
        p.vy = ((float)(std::rand() % 200) / 100.f - 1.f) * 190.f - 70.f;
        p.radius = (float)(std::rand() % 8) + 3.f;
        p.color = col;
        p.life = 1.f;
        m_particles.push_back(p);
    }
}

void ParticleSystem::update(float dt) {
    for (auto& p : m_particles) {
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        p.vy += 420.f * dt;  
        p.life -= 1.6f * dt;
    }
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
            [](const Particle& p) { return p.life <= 0.f; }),
        m_particles.end()
    );
}

void ParticleSystem::draw(sf::RenderWindow& window) const {
    for (const auto& p : m_particles) {
        float r = p.radius * p.life;
        sf::CircleShape cs(r);
        cs.setOrigin(r, r);
        cs.setPosition(p.x, p.y);
        sf::Color col = p.color;
        col.a = (sf::Uint8)(255 * p.life);
        cs.setFillColor(col);
        window.draw(cs);
    }
}

void ParticleSystem::clear() {
    m_particles.clear();
}