#pragma once
//  Player.h  –  Joueur : état, physique, dessin
//  "Gérer les variables du jeu" & "Déplacer le joueur"
//  Concept du cours : Encapsulation, constructeur/destructeur

#include <SFML/Graphics.hpp>
#include "Constants.h"

class Player {
public:
    // ── Constructeur / Destructeur ────────────────────────────
    explicit Player(sf::Texture& tex);
    ~Player() = default;

    // Empêche la copie accidentelle
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    // ── Réinitialisation ──────────────────────────────────────
    void reset();

    // ── Mise à jour physique (chaque frame) ──────────────────
    void update(float dt);

    // ── Dessin ────────────────────────────────────────────────
    void draw(sf::RenderWindow& window) const;

    // ── Changement de texture (entre niveaux) ─────────────────
    void setTexture(sf::Texture& tex);

    // ── Accesseurs (encapsulation) ────────────────────────────
    float  getX()          const { return m_x; }
    float  getY()          const { return m_y; }
    bool   isCrouching()   const { return m_crouching; }
    bool   isInvincible()  const { return m_invincible; }
    float  getInvTimer()   const { return m_invTimer; }

    void   setInvincible(bool v, float duration = 2.0f);
    void   tickInvincibility(float dt);

    // Boîte englobante (pour détection de collision)
    sf::FloatRect getBounds() const;

private:
    sf::Texture* m_tex;
    mutable sf::Sprite    m_sprite;

    float  m_x, m_y;
    float  m_vx, m_vy;
    bool   m_onGround;
    int    m_dir;          
    float  m_walkTimer;
    float  m_bobOffset;
    bool   m_crouching;

    bool   m_invincible;
    float  m_invTimer;
};