//  Obstacle.cpp  –  Implémentation de la hiérarchie d'obstacles
//  Héritage + polymorphisme (méthodes virtuelles override)
#include "Obstacle.h"
#include <algorithm>
#include <cmath>


//   Obstacle  (classe de base)                              


Obstacle::Obstacle(float x, float y, float w, float h,
    float vx, float vy, float rotSpeed,
    sf::Color color, const std::string& label,
    const std::string& emoji, int shapeType, int obstacleRole)
    : m_x(x), m_y(y), m_w(w), m_h(h)
    , m_vx(vx), m_vy(vy)
    , m_rot(0.f), m_rotSpeed(rotSpeed)
    , m_color(color)
    , m_label(label), m_emoji(emoji)
    , m_shapeType(shapeType)
    , m_obstacleRole(obstacleRole)
    , m_active(true)
{
}

sf::FloatRect Obstacle::getBounds() const {
    return { m_x, m_y, m_w, m_h };
}

// Surcharge de operator== : détection de collision AABB
bool Obstacle::operator==(const sf::FloatRect& playerBox) const {
    return getBounds().intersects(playerBox);
}

void Obstacle::update(float dt, float zigzagTimer, float zigzagAmt) {
    m_y += m_vy * dt;
    m_x += m_vx * dt + std::sin(zigzagTimer * 3.f + m_x * 0.01f) * zigzagAmt;
    m_rot += m_rotSpeed * dt * 60.f;

    // Rebond sur les bords latéraux
    if (m_x < 0.f) { m_x = 0.f;           m_vx = std::abs(m_vx); }
    if (m_x + m_w > 800.f) { m_x = 800.f - m_w;   m_vx = -std::abs(m_vx); }

    // Désactivation si hors écran
    if (m_y > 660.f || m_x < -90.f || m_x > 880.f)
        m_active = false;
}

// ── Helpers de dessin partagés ────────────────────────────────
static void drawLabelBelow(sf::RenderWindow& window, sf::Font& font,
    const std::string& label, float cx, float oy, float oh) {
    sf::Text lbl;
    lbl.setFont(font);
    lbl.setString(label);
    lbl.setCharacterSize(9);
    lbl.setFillColor(sf::Color::White);
    lbl.setStyle(sf::Text::Bold);
    sf::FloatRect lb = lbl.getLocalBounds();
    lbl.setOrigin(lb.width / 2.f, 0.f);
    lbl.setPosition(cx, oy + oh + 2.f);
    window.draw(lbl);
}

static void drawEmojiOrLabel(sf::RenderWindow& window, sf::Font& font,
    const std::string& emoji, const std::string& label,
    float cx, float cy) {
    sf::Text sym;
    sym.setFont(font);
    sym.setString(emoji.empty() ? label : emoji);
    sym.setCharacterSize(11);
    sym.setFillColor(sf::Color::White);
    sym.setStyle(sf::Text::Bold);
    sf::FloatRect sb = sym.getLocalBounds();
    sym.setOrigin(sb.width / 2.f, sb.height / 2.f + 2.f);
    sym.setPosition(cx, cy - 3.f);
    window.draw(sym);
}


//  PrimaireObstacle  –  rectangle simple                  
void PrimaireObstacle::draw(sf::RenderWindow& window, sf::Font& font) const {
    sf::RectangleShape rect(sf::Vector2f(m_w, m_h));
    rect.setOrigin(m_w / 2.f, m_h / 2.f);
    rect.setPosition(m_x + m_w / 2.f, m_y + m_h / 2.f);
    rect.setFillColor(m_color);
    rect.setRotation(m_rot);
    window.draw(rect);

    sf::Text lbl;
    lbl.setFont(font);
    lbl.setString(m_label);
    lbl.setCharacterSize(10);
    lbl.setFillColor(sf::Color::White);
    lbl.setStyle(sf::Text::Bold);
    sf::FloatRect lb = lbl.getLocalBounds();
    lbl.setOrigin(lb.width / 2.f, lb.height / 2.f);
    lbl.setPosition(m_x + m_w / 2.f, m_y + m_h / 2.f);
    window.draw(lbl);
}

//  CollegeObstacle  –  cercle + rectangle + texte         
void CollegeObstacle::draw(sf::RenderWindow& window, sf::Font& font) const {
    float cx = m_x + m_w / 2.f;
    float cy = m_y + m_h / 2.f;

    sf::RectangleShape rect(sf::Vector2f(m_w, m_h));
    rect.setOrigin(m_w / 2.f, m_h / 2.f);
    rect.setPosition(cx, cy);
    rect.setFillColor(m_color);
    rect.setRotation(m_rot);
    window.draw(rect);

    float circleR = std::min(m_w, m_h) * 0.4f;
    sf::Color darker(
        (sf::Uint8)std::max(0, (int)m_color.r - 50),
        (sf::Uint8)std::max(0, (int)m_color.g - 50),
        (sf::Uint8)std::max(0, (int)m_color.b - 50), 200);
    sf::CircleShape circle(circleR);
    circle.setOrigin(circleR, circleR);
    circle.setPosition(cx, cy);
    circle.setFillColor(darker);
    circle.setOutlineColor(sf::Color(255, 255, 255, 80));
    circle.setOutlineThickness(1.5f);
    window.draw(circle);

    drawEmojiOrLabel(window, font, m_emoji, m_label, cx, cy);
    drawLabelBelow(window, font, m_label, cx, m_y, m_h);
}

//  LyceeObstacle  –  identique College (réutilisation)    
void LyceeObstacle::draw(sf::RenderWindow& window, sf::Font& font) const {
    // Réutilise exactement le rendu College
    CollegeObstacle tmp(m_x, m_y, m_w, m_h, m_vx, m_vy, m_rotSpeed,
        m_color, m_label, m_emoji, m_shapeType, m_obstacleRole);
    tmp.draw(window, font);
}


//   UniObstacle  –  formes géométriques + flèches          
UniObstacle::UniObstacle(float x, float y, float w, float h,
    float vx, float vy, float rotSpeed,
    sf::Color color, const std::string& label,
    const std::string& emoji, int shapeType, int obstacleRole)
    : Obstacle(x, y, w, h, vx, vy, rotSpeed, color, label, emoji, shapeType, obstacleRole)
{
}

void UniObstacle::update(float dt, float zigzagTimer, float /*zigzagAmt*/) {
    m_y += m_vy * dt;

    if (m_obstacleRole == 1) {
        // Obstacle aérien : léger zigzag
        m_x += m_vx * dt + std::sin(zigzagTimer * 2.f + m_x * 0.01f) * 0.8f;
    }
    else {
        // Obstacle au sol : mouvement horizontal + rebond
        m_x += m_vx * dt;
        if (m_x < 0.f) { m_x = 0.f;         m_vx = std::abs(m_vx); }
        if (m_x + m_w > 800.f) { m_x = 800.f - m_w; m_vx = -std::abs(m_vx); }
    }
    m_rot += m_rotSpeed * dt * 60.f;

    if (m_y > 660.f || m_x < -90.f || m_x > 880.f)
        m_active = false;
}

void UniObstacle::draw(sf::RenderWindow& window, sf::Font& font) const {
    float cx = m_x + m_w / 2.f;
    float cy = m_y + m_h / 2.f;
    float r = std::min(m_w, m_h) / 2.f;

    sf::Color darker(
        (sf::Uint8)std::max(0, (int)m_color.r - 60),
        (sf::Uint8)std::max(0, (int)m_color.g - 60),
        (sf::Uint8)std::max(0, (int)m_color.b - 60), 220);
    sf::Color lighter(
        (sf::Uint8)std::min(255, (int)m_color.r + 60),
        (sf::Uint8)std::min(255, (int)m_color.g + 60),
        (sf::Uint8)std::min(255, (int)m_color.b + 60), 200);

    if (m_shapeType == 0) {
        // Triangle
        sf::ConvexShape tri;
        tri.setPointCount(3);
        tri.setPoint(0, { 0.f, -r });
        tri.setPoint(1, { r * 0.866f,  r * 0.5f });
        tri.setPoint(2, { -r * 0.866f,  r * 0.5f });
        tri.setPosition(cx, cy);
        tri.setFillColor(m_color);
        tri.setOutlineColor(sf::Color(255, 255, 255, 100));
        tri.setOutlineThickness(2.f);
        tri.setRotation(m_rot);
        window.draw(tri);
        float lr = r * 0.45f;
        sf::ConvexShape loz; loz.setPointCount(4);
        loz.setPoint(0, { 0.f,-lr }); loz.setPoint(1, { lr,0.f });
        loz.setPoint(2, { 0.f,lr });  loz.setPoint(3, { -lr,0.f });
        loz.setPosition(cx, cy); loz.setFillColor(darker); loz.setRotation(m_rot + 45.f);
        window.draw(loz);
    }
    else if (m_shapeType == 1) {
        // Losange
        sf::ConvexShape loz; loz.setPointCount(4);
        loz.setPoint(0, { 0.f,-r }); loz.setPoint(1, { r * 0.7f,0.f });
        loz.setPoint(2, { 0.f,r });  loz.setPoint(3, { -r * 0.7f,0.f });
        loz.setPosition(cx, cy); loz.setFillColor(m_color);
        loz.setOutlineColor(sf::Color(255, 255, 255, 100));
        loz.setOutlineThickness(2.f); loz.setRotation(m_rot);
        window.draw(loz);
        float cr2 = r * 0.42f;
        sf::CircleShape circ(cr2); circ.setOrigin(cr2, cr2);
        circ.setPosition(cx, cy); circ.setFillColor(lighter);
        window.draw(circ);
    }
    else {
        // Hexagone
        sf::ConvexShape hex; hex.setPointCount(6);
        for (int i = 0; i < 6; ++i) {
            float angle = (float)i * 60.f * 3.14159f / 180.f;
            hex.setPoint(i, { r * std::cos(angle), r * std::sin(angle) });
        }
        hex.setPosition(cx, cy); hex.setFillColor(m_color);
        hex.setOutlineColor(sf::Color(255, 255, 255, 100));
        hex.setOutlineThickness(2.f); hex.setRotation(m_rot);
        window.draw(hex);
        float rw = r * 0.55f, rh = r * 0.35f;
        sf::RectangleShape inner(sf::Vector2f(rw, rh));
        inner.setOrigin(rw / 2.f, rh / 2.f); inner.setPosition(cx, cy);
        inner.setFillColor(darker); inner.setRotation(m_rot + 30.f);
        window.draw(inner);
    }

    // Symbole emoji
    sf::Text sym; sym.setFont(font);
    sym.setString(m_emoji.empty() ? m_label : m_emoji);
    sym.setCharacterSize(10); sym.setFillColor(sf::Color::White);
    sym.setStyle(sf::Text::Bold);
    sf::FloatRect sb = sym.getLocalBounds();
    sym.setOrigin(sb.width / 2.f, sb.height / 2.f + 2.f);
    sym.setPosition(cx, cy - 3.f); window.draw(sym);

    // Label en dessous
    sf::Text lbl; lbl.setFont(font); lbl.setString(m_label);
    lbl.setCharacterSize(9); lbl.setFillColor(sf::Color(255, 220, 180));
    lbl.setStyle(sf::Text::Bold);
    sf::FloatRect lb = lbl.getLocalBounds();
    lbl.setOrigin(lb.width / 2.f, 0.f);
    lbl.setPosition(cx, m_y + m_h + 2.f); window.draw(lbl);

    // Flèche directionnelle
    float arrX = cx;
    if (m_obstacleRole == 0) {
        // Au sol flèche vers le haut (indique "SAUTER")
        sf::ConvexShape arr; arr.setPointCount(3);
        arr.setPoint(0, { -10.f, 8.f }); arr.setPoint(1, { 10.f, 8.f }); arr.setPoint(2, { 0.f,-8.f });
        arr.setPosition(arrX, m_y - 18.f);
        arr.setFillColor(sf::Color(80, 255, 80, 200));
        window.draw(arr);
    }
    else {
        // Aérien flèche vers le bas (indique "SE BAISSER")
        sf::ConvexShape arr; arr.setPointCount(3);
        arr.setPoint(0, { -10.f,-8.f }); arr.setPoint(1, { 10.f,-8.f }); arr.setPoint(2, { 0.f,8.f });
        arr.setPosition(arrX, m_y + m_h + 18.f);
        arr.setFillColor(sf::Color(255, 80, 80, 200));
        window.draw(arr);
    }
}