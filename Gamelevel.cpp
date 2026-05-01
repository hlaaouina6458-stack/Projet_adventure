//  GameLevel.cpp  –  Moteur d'un niveau (boucle de jeu)
#include "GameLevel.h"
#include "Constants.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>

using namespace GameConstants;

// ── Constructeur ─────────────────────────────────────────────
// Lève InvalidLevelException si le niveau est hors plage
GameLevel::GameLevel(int lvl,
    sf::Texture playerTex[4],
    sf::Texture bgTex[4],
    sf::Font& ravie,
    sf::Font& verdana,
    sf::Texture& diplomaTex,
    std::vector<LevelInfo>& levels)
    : m_level(lvl)
    , m_state(LevelState::PLAYING)
    , m_playerTex(*reinterpret_cast<sf::Texture(*)[4]>(playerTex))
    , m_bgTex(*reinterpret_cast<sf::Texture(*)[4]>(bgTex))
    , m_diplomaTex(diplomaTex)
    , m_ravie(ravie), m_verdana(verdana)
    , m_levels(levels)
    , m_hud(ravie, verdana)
    , m_wantsBack(false), m_wantsNext(false)
{
    // Validation du niveau (exception personnalisée, cours)
    if (lvl < 0 || lvl >= NUM_LEVELS)
        throw GameExceptions::InvalidLevelException(lvl);

    // Fond défilant
    m_bgA.setTexture(m_bgTex[lvl]);
    m_bgB.setTexture(m_bgTex[lvl]);
    m_bgA.setScale(800.f / m_bgTex[lvl].getSize().x, 600.f / m_bgTex[lvl].getSize().y);
    m_bgB.setScale(800.f / m_bgTex[lvl].getSize().x, 600.f / m_bgTex[lvl].getSize().y);

    // Joueur polymorphe
    m_player = std::make_unique<Player>(m_playerTex[lvl]);

    // Confetti niveau 4
    if (lvl == 3) {
        for (int c = 0;c < 90;c++)
            m_confetti.push_back({
                (float)(std::rand() % 800),
                (float)(std::rand() % 600) - 300.f,
                (float)(std::rand() % 150 + 60),
                (float)(std::rand() % 360),
                ((float)(std::rand() % 200) - 100.f),
                (float)(std::rand() % 5),
                (float)(std::rand() % 8 + 6),
                (float)(std::rand() % 10 + 8)
                });
    }

    resetLevel();
}

void GameLevel::resetLevel() {
    m_player->reset();
    m_player->setTexture(m_playerTex[m_level]);
    m_obstacles.clear();
    m_particles.clear();

    m_timeLeft = TOTAL_TIMES[m_level];
    m_lives = 3;
    m_score = 0;
    m_spawnTimer = 0.f;
    m_betweenTimer = 0.f;
    m_btnCool = 0.f;
    m_dashOffset = 0.f;
    m_obsZigzagTimer = 0.f;
    m_lvl4LastRole = -1;
    m_lvl4Cooldown = 0.f;
    m_bgScrollX = 0.f;
    m_invincible = false;
    m_invTimer = 0.f;
    m_certVisible = false;
    m_certCollected = false;
    m_certGlow = 0.f;
    m_certX = (400.f - PLAYER_W / 2.f) + PLAYER_W + 30.f;
    m_certY = GROUND_Y - CERT_H - 2.f;
    m_showWarning = (m_level > 0);
    m_warningTimer = WARNING_DURATION;
    m_state = LevelState::PLAYING;
    m_wantsBack = m_wantsNext = false;
}

void GameLevel::resetPlayerAndResume() {
    m_player->reset();
    m_obstacles.clear();
    m_player->setInvincible(true, INVINCIBILITY_TIME);
    m_state = LevelState::PLAYING;
}

// ── Mise à jour ───────────────────────────────────────────────
void GameLevel::update(float dt) {
    if (m_btnCool > 0.f) m_btnCool -= dt;

    // Fond défilant
    m_bgScrollX -= BG_SPEEDS[m_level] * dt;
    if (m_bgScrollX <= -800.f) m_bgScrollX = 0.f;
    m_bgA.setPosition(m_bgScrollX, 0.f);
    m_bgB.setPosition(m_bgScrollX + 800.f, 0.f);

    m_dashOffset -= BG_SPEEDS[m_level] * dt;
    if (m_dashOffset <= -60.f) m_dashOffset = 0.f;

    // Avertissement
    if (m_showWarning) { m_warningTimer -= dt; if (m_warningTimer <= 0.f) m_showWarning = false; }

    m_obsZigzagTimer += dt;
    if (m_lvl4Cooldown > 0.f) m_lvl4Cooldown -= dt;

    // ── État PLAYING ──────────────────────────────────────────
    if (m_state == LevelState::PLAYING) {
        m_timeLeft -= dt;
        if (m_timeLeft <= 0.f) {
            m_timeLeft = 0.f;
            m_certVisible = true;
            m_certX = m_player->getX() + PLAYER_W + 30.f;
            if (m_certX + CERT_W > 790.f) m_certX = 790.f - CERT_W;
            m_certY = GROUND_Y - CERT_H - 2.f;
            m_state = LevelState::COLLECT_CERT;
        }

        m_player->tickInvincibility(dt);
        m_player->update(dt);

        // Spawn
        m_spawnTimer += dt;
        float tt = TOTAL_TIMES[m_level];
        float dynInterval = SPAWN_TABLES[m_level][0];
        if (m_timeLeft < tt * 0.6f) dynInterval = SPAWN_TABLES[m_level][1];
        if (m_timeLeft < tt * 0.4f) dynInterval = SPAWN_TABLES[m_level][2];
        if (m_timeLeft < tt * 0.25f)dynInterval = SPAWN_TABLES[m_level][3];
        if (m_timeLeft < tt * 0.1f) dynInterval = SPAWN_TABLES[m_level][4];
        trySpawn(dynInterval);

        // Mise à jour obstacles
        for (auto& obs : m_obstacles) {
            if (!obs->isActive()) continue;
            obs->update(dt, m_obsZigzagTimer, ZIGZAG_AMTS[m_level]);
        }

        // Collision
        if (!m_player->isInvincible()) {
            auto result = m_collision.check(*m_player, m_obstacles, m_level);
            if (result.hit) {
                m_particles.emit(m_player->getX() + PLAYER_W / 2.f,
                    m_player->getY() + PLAYER_H / 2.f,
                    result.hitColor);
                m_lives--;
                m_score = std::max(0, m_score - SCORE_ON_HIT[m_level]);
                m_player->setInvincible(true, INVINCIBILITY_TIME);
                if (m_lives <= 0) {
                    m_state = LevelState::GAME_OVER;
                }
                else {
                    m_state = LevelState::BETWEEN_LIVES;
                    m_betweenTimer = BETWEEN_PAUSE;
                }
            }
        }

        // Obstacles hors écran → bonus score
        for (auto& obs : m_obstacles) {
            if (!obs->isActive()) continue;
            if (obs->getY() > 660.f || obs->getX() < -90.f || obs->getX() > 880.f) {
                obs->setActive(false);
                m_score += SCORE_ON_MISS[m_level];
            }
        }

        // Nettoyage
        m_obstacles.erase(
            std::remove_if(m_obstacles.begin(), m_obstacles.end(),
                [](const std::unique_ptr<Obstacle>& o) { return !o->isActive(); }),
            m_obstacles.end()
        );
    }

    // ── État BETWEEN_LIVES ────────────────────────────────────
    else if (m_state == LevelState::BETWEEN_LIVES) {
        m_betweenTimer -= dt;
        if (m_betweenTimer <= 0.f) resetPlayerAndResume();
    }

    // ── État COLLECT_CERT ─────────────────────────────────────
    else if (m_state == LevelState::COLLECT_CERT) {
        m_player->update(dt);
        m_certGlow += dt * 3.f;

        if (m_collision.checkCert(*m_player, m_certX, m_certY, CERT_W, CERT_H)) {
            m_certCollected = true;
            m_particles.emit(m_certX + CERT_W / 2.f, m_certY + CERT_H / 2.f,
                CERT_BAND_COLORS[m_level], 32);
            // Déverrouillage du niveau suivant
            if (m_level + 1 < (int)m_levels.size())
                m_levels[m_level + 1].locked = false;
            m_state = LevelState::WIN;
        }
    }

    // ── Confetti (WIN niveau 4) ───────────────────────────────
    if (m_state == LevelState::WIN && m_level == 3) {
        for (auto& cf : m_confetti) {
            cf.y += cf.speed * dt;
            cf.rot += cf.rotSpeed * dt;
            if (cf.y > 620.f) { cf.y = -20.f; cf.x = (float)(std::rand() % 800); }
        }
    }

    m_particles.update(dt);
}

// ── Dessin du fond ────────────────────────────────────────────
void GameLevel::drawBackground() const {
    // appelé depuis draw()
}

// ── Spawn ─────────────────────────────────────────────────────
void GameLevel::trySpawn(float dynInterval) {
    if (m_spawnTimer < dynInterval) return;
    m_spawnTimer = 0.f;
    if (m_level == 3) {
        if (m_lvl4Cooldown > 0.f) return;
        auto obs = ObstacleFactory::spawn(m_level, m_lvl4LastRole, GROUND_Y);
        if (obs) { m_obstacles.push_back(std::move(obs)); m_lvl4Cooldown = LVL4_SPAWN_COOLDOWN; }
    }
    else {
        auto obs = ObstacleFactory::spawn(m_level, m_lvl4LastRole, GROUND_Y);
        if (obs) m_obstacles.push_back(std::move(obs));
    }
}

// ── Dessin du certificat ──────────────────────────────────────
void GameLevel::drawCert() const { /* dessiné inline dans draw() */ }

// ── Dessin principal ──────────────────────────────────────────
void GameLevel::draw(sf::RenderWindow& window) {
    // Fond
    window.draw(m_bgA);
    window.draw(m_bgB);

    // Obstacles (polymorphisme : appel virtuel)
    for (const auto& obs : m_obstacles) {
        if (obs->isActive())
            obs->draw(window, m_verdana);
    }

    // Particules
    m_particles.draw(window);

    // Certificat
    if (m_certVisible && !m_certCollected) {
        sf::Color bc = CERT_BAND_COLORS[m_level];
        float gp = std::abs(std::sin(m_certGlow)) * 60.f;
        sf::CircleShape halo(CERT_W * 0.8f); halo.setOrigin(CERT_W * 0.8f, CERT_W * 0.8f);
        halo.setPosition(m_certX + CERT_W / 2.f, m_certY + CERT_H / 2.f);
        halo.setFillColor(sf::Color(bc.r, bc.g, bc.b, (sf::Uint8)(40 + gp)));
        window.draw(halo);
        sf::RectangleShape body(sf::Vector2f(CERT_W, CERT_H));
        body.setPosition(m_certX, m_certY);
        body.setFillColor(sf::Color(255, 245, 200)); body.setOutlineColor(bc);
        body.setOutlineThickness(2.f); window.draw(body);
        sf::RectangleShape tb(sf::Vector2f(CERT_W, 10.f));
        tb.setPosition(m_certX, m_certY); tb.setFillColor(bc); window.draw(tb);
        sf::RectangleShape bb(sf::Vector2f(CERT_W, 10.f));
        bb.setPosition(m_certX, m_certY + CERT_H - 10.f); bb.setFillColor(bc); window.draw(bb);
        for (int li = 0;li < 4;li++) {
            sf::RectangleShape l(sf::Vector2f(CERT_W - 16.f, 3.f));
            l.setPosition(m_certX + 8.f, m_certY + 18.f + li * 9.f);
            l.setFillColor(sf::Color(bc.r / 2, bc.g / 2, bc.b / 2, 180)); window.draw(l);
        }
        sf::CircleShape star(10.f, 5); star.setOrigin(10.f, 10.f);
        star.setPosition(m_certX + CERT_W / 2.f, m_certY + CERT_H - 26.f);
        star.setFillColor(bc); star.setOutlineColor(sf::Color(bc.r / 2, bc.g / 2, bc.b / 2));
        star.setOutlineThickness(1.5f); star.setRotation(270.f); window.draw(star);
        sf::Text cl; cl.setFont(m_verdana); cl.setString(CERT_LABELS[m_level]);
        cl.setCharacterSize(9); cl.setFillColor(sf::Color(80, 60, 10)); cl.setStyle(sf::Text::Bold);
        sf::FloatRect clb = cl.getLocalBounds(); cl.setOrigin(clb.width / 2.f, 0.f);
        cl.setPosition(m_certX + CERT_W / 2.f, m_certY + 12.f); window.draw(cl);
        sf::Uint8 aa = (sf::Uint8)(180 + std::sin(m_certGlow * 2.f) * 75.f);
        sf::ConvexShape arrow; arrow.setPointCount(3);
        arrow.setPoint(0, { 0.f,14.f }); arrow.setPoint(1, { 14.f,14.f }); arrow.setPoint(2, { 7.f,0.f });
        arrow.setFillColor(sf::Color(bc.r, bc.g, bc.b, aa));
        arrow.setPosition(m_certX + CERT_W / 2.f - 7.f, m_certY - 22.f); window.draw(arrow);
    }

    // Message "Va chercher ton certificat"
    if (m_state == LevelState::COLLECT_CERT && !m_certCollected)
        m_hud.drawCertMessage(window, m_level, m_certGlow);

    // Joueur (clignotement si invincible)
    bool blink = m_player->isInvincible() && ((int)(m_player->getInvTimer() * 8) % 2 == 0);
    if (!blink && m_state != LevelState::GAME_OVER)
        m_player->draw(window);

    // HUD
    m_hud.draw(window, m_level, m_lives, m_score, m_timeLeft, m_lvl4LastRole);

    // Avertissement
    if (m_showWarning && m_level > 0) {
        float alpha = std::min(1.f, m_warningTimer / 0.5f);
        m_hud.drawWarning(window, m_level, alpha);
    }

    // Overlays d'état
    if (m_state == LevelState::BETWEEN_LIVES)
        m_hud.drawBetweenLives(window, m_level, m_betweenTimer);

    if (m_state == LevelState::GAME_OVER) {
        bool restart = false;
        m_hud.drawGameOver(window, m_level, m_score, restart, m_btnCool);
        if (restart) resetLevel();
    }

    if (m_state == LevelState::WIN) {
        bool next = false;
        m_hud.drawWin(window, m_level, m_score, next, m_btnCool,
            m_confetti, m_diplomaTex);
        if (next) m_wantsNext = true;
    }
}

void GameLevel::handleKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Escape) m_wantsBack = true;
}

void GameLevel::handleMouseClick(sf::RenderWindow& /*window*/) {
    // Délégué aux panneaux HUD via draw() (boutons détectés dans drawGameOver/drawWin)
}