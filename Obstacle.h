#pragma once
//  Obstacle.h  –  Hiérarchie d'obstacles (héritage + polymorphisme)
//  Héritage  (Obstacle ← PrimaireObstacle, CollegeObstacle, LyceeObstacle, UniObstacle)
//  Polymorphisme (méthodes virtuelles draw/update)
//  Encapsulation (attributs privés/protégés)
//  Surcharge d'opérateurs (operator== pour collision)

#include <SFML/Graphics.hpp>
#include <string>
#include "Constants.h"

// ── Structure de données d'un type d'obstacle ────────────────
struct OType {
    std::string label;
    std::string emoji;
    sf::Color   color;
    float       speed;
    float       w, h;
    int         moveType;   // 0=vertical, 1=horizontal, 2=mixte
    int         shapeType;  // 0=triangle, 1=losange, 2=hexagone
};


//   Classe de base abstraite                               

class Obstacle {
public:
    // ── Constructeur ──────────────────────────────────────────
    Obstacle(float x, float y, float w, float h,
        float vx, float vy, float rotSpeed,
        sf::Color color, const std::string& label,
        const std::string& emoji, int shapeType, int obstacleRole);

    virtual ~Obstacle() = default;

    // polymorphisme 
    // ── Interface polymorphe (méthodes virtuelles pures) ──────
    // Dessine l'obstacle dans la fenêtre
    virtual void draw(sf::RenderWindow& window, sf::Font& font) const = 0;

    // Met à jour position / rotation (dt = delta-temps)
    virtual void update(float dt, float zigzagTimer, float zigzagAmt);

    // ── Détection de collision ────────────────────────────────
    // Surcharge de l'opérateur == : renvoie true si collision
    // avec la boîte englobante du joueur.
    bool operator==(const sf::FloatRect& playerBox) const;

    // ── Accesseurs (encapsulation) ────────────────────────────
    bool   isActive()  const { return m_active; }
    void   setActive(bool v) { m_active = v; }
    float  getX()      const { return m_x; }
    float  getY()      const { return m_y; }
    float  getW()      const { return m_w; }
    float  getH()      const { return m_h; }
    sf::Color getColor() const { return m_color; }
    int    getRole()   const { return m_obstacleRole; }
    float  getVX()     const { return m_vx; }
    float  getVY()     const { return m_vy; }
    void   setVX(float v) { m_vx = v; }
    void   setVY(float v) { m_vy = v; }

    // Boîte englobante pour collision
    sf::FloatRect getBounds() const;

protected:
    float       m_x, m_y;
    float       m_w, m_h;
    float       m_vx, m_vy;
    float       m_rot, m_rotSpeed;
    sf::Color   m_color;
    std::string m_label;
    std::string m_emoji;
    int         m_shapeType;
    int         m_obstacleRole; // 0=au sol, 1=aérien (niveau 4)
    bool        m_active;
};


//  Niveau 1 – Primaire  (rectangle simple)                 

class PrimaireObstacle : public Obstacle {
public:
    using Obstacle::Obstacle;
    void draw(sf::RenderWindow& window, sf::Font& font) const override;
};

//   Niveau 2 – Collège  (cercle + rectangle + texte)        
class CollegeObstacle : public Obstacle {
public:
    using Obstacle::Obstacle;
    void draw(sf::RenderWindow& window, sf::Font& font) const override;
};


//  Niveau 3 – Lycée  (identique Collège + comportement)   

class LyceeObstacle : public Obstacle {
public:
    using Obstacle::Obstacle;
    void draw(sf::RenderWindow& window, sf::Font& font) const override;
};


//   Niveau 4 – Université  (formes géométriques + flèches) 

class UniObstacle : public Obstacle {
public:
    UniObstacle(float x, float y, float w, float h,
        float vx, float vy, float rotSpeed,
        sf::Color color, const std::string& label,
        const std::string& emoji, int shapeType, int obstacleRole);

    void draw(sf::RenderWindow& window, sf::Font& font) const override;

    // Comportement spécifique : rebond sur les bords
    void update(float dt, float zigzagTimer, float zigzagAmt) override;
};