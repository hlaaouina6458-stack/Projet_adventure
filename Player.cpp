//  Player.cpp  –  Implémentation du joueur
#include "Player.h"
#include <algorithm>
#include <cmath>

using namespace GameConstants;
//constructeur avec liste d'initialisation
Player::Player(sf::Texture& tex)
    : m_tex(&tex)   // liste d'initialisation
    , m_x(0.f), m_y(0.f)
    , m_vx(0.f), m_vy(0.f)
    , m_onGround(true)
    , m_dir(1)
    , m_walkTimer(0.f), m_bobOffset(0.f)
    , m_crouching(false)
    , m_invincible(false), m_invTimer(0.f)
{
    m_sprite.setTexture(*m_tex, true);
    reset();   // remet le joueur à sa position de départ
}

void Player::reset() {
    m_x = 400.f - PLAYER_W / 2.f;
    m_y = GROUND_Y - PLAYER_H;
    m_vx = 0.f;
    m_vy = 0.f;
    m_onGround = true;
    m_dir = 1;
    m_walkTimer = 0.f;
    m_bobOffset = 0.f;
    m_crouching = false;
    m_invincible = false;
    m_invTimer = 0.f;
}

void Player::setTexture(sf::Texture& tex) {
    m_tex = &tex;
    m_sprite.setTexture(*m_tex, true);
}

void Player::setInvincible(bool v, float duration) {
    m_invincible = v;
    m_invTimer = v ? duration : 0.f;
}

void Player::tickInvincibility(float dt) {
    if (m_invincible) {
        m_invTimer -= dt;
        if (m_invTimer <= 0.f) m_invincible = false;
    }
}

sf::FloatRect Player::getBounds() const {
    float h = m_crouching ? PLAYER_H * 0.5f : PLAYER_H;
    return { m_x, m_y, PLAYER_W, h };
}

void Player::update(float dt) {
    bool ml = sf::Keyboard::isKeyPressed(sf::Keyboard::Left)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::A);
    bool mr = sf::Keyboard::isKeyPressed(sf::Keyboard::Right)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::D);
    bool jmp = sf::Keyboard::isKeyPressed(sf::Keyboard::Up)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::W)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    bool down = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);

    m_crouching = (down && m_onGround);

    if (ml) { m_vx = -MOVE_SPEED; m_dir = -1; }
    else if (mr) { m_vx = MOVE_SPEED; m_dir = 1; }
    else { m_vx *= 0.75f; }

    if (jmp && m_onGround) { m_vy = JUMP_FORCE; m_onGround = false; }

    m_vy += GRAVITY * dt;
    m_x += m_vx * dt;
    m_y += m_vy * dt;

    // Sol
    if (m_y >= GROUND_Y - PLAYER_H) {
        m_y = GROUND_Y - PLAYER_H;
        m_vy = 0.f;
        m_onGround = true;
    }

    // Bords horizontaux
    m_x = std::max(0.f, std::min(800.f - PLAYER_W, m_x));

    // Animation de marche 
    if (m_onGround && std::abs(m_vx) > 10.f) {
        m_walkTimer += dt * 8.f;
        m_bobOffset = std::sin(m_walkTimer) * 4.f;
    }
    else {
        m_bobOffset = 0.f;
    }
}

void Player::draw(sf::RenderWindow& window) const {
    float sx = PLAYER_W / (float)m_tex->getSize().x;
    float sy = PLAYER_H / (float)m_tex->getSize().y;
    float scaleY = m_crouching ? sy * 0.5f : sy;

    m_sprite.setTexture(*m_tex, true);
    m_sprite.setOrigin((float)m_tex->getSize().x / 2.f,
        (float)m_tex->getSize().y / 2.f);
    m_sprite.setScale((float)m_dir * sx, scaleY);
    m_sprite.setPosition(m_x + PLAYER_W / 2.f,
        m_y + PLAYER_H / 2.f + m_bobOffset);
    window.draw(m_sprite);
}