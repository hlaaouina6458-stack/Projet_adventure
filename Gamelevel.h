#pragma once
//  GameLevel.h  –  Moteur d'un niveau en cours de jeu
//  "Gérer les variables du jeu", "Contrôler le mécanisme de jeu",
//  "Déplacer joueur/obstacles"
//   Encapsulation, constructeur/destructeur, héritage (LevelState enum class)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>

#include "Player.h"
#include "Obstacle.h"
#include "ObstacleFactory.h"
#include "CollisionManager.h"
#include "ParticleSystem.h"
#include "HUD.h"
#include "Menu.h"      // Confetto
#include "Constants.h"
#include "GameException.h"

// ── État d'un niveau en cours ─────────────────────────────────
enum class LevelState {
    PLAYING,
    BETWEEN_LIVES,
    GAME_OVER,
    COLLECT_CERT,
    WIN
};


//   Gestion complète d'un niveau                            
class GameLevel {
public:
    // Lève InvalidLevelException si lvl est hors [0,3]
    GameLevel(int lvl,
        sf::Texture playerTex[4],
        sf::Texture bgTex[4],
        sf::Font& ravie,
        sf::Font& verdana,
        sf::Texture& diplomaTex,
        std::vector<LevelInfo>& levels);

    ~GameLevel() = default;

    // Interdit la copie (ressources non-copiables)
    GameLevel(const GameLevel&) = delete;
    GameLevel& operator=(const GameLevel&) = delete;

    // ── Boucle principale ─────────────────────────────────────
    void update(float dt);
    void draw(sf::RenderWindow& window);

    // ── Requêtes d'état ───────────────────────────────────────
    LevelState getState()      const { return m_state; }
    bool       wantsBack()     const { return m_wantsBack; }
    bool       wantsNextLevel()const { return m_wantsNext; }
    int        getCurrentLevel()const { return m_level; }
    void       resetFlags() { m_wantsBack = m_wantsNext = false; }

    // ── Gestion des entrées clavier ───────────────────────────
    void handleKey(sf::Keyboard::Key key);
    void handleMouseClick(sf::RenderWindow& window);

private:
    // ── Réinitialisation interne ──────────────────────────────
    void resetLevel();
    void resetPlayerAndResume();

    // ── Spawn d'obstacles ─────────────────────────────────────
    void trySpawn(float dynInterval);

    // ── Dessin du certificat ──────────────────────────────────
    void drawCert() const;

    // ── Dessin du fond défilant ───────────────────────────────
    void drawBackground() const;

    // ── Données du niveau ─────────────────────────────────────
    int           m_level;
    LevelState    m_state;

    // Joueur
    std::unique_ptr<Player> m_player;

    // Obstacles (collection de pointeurs polymorphes)
    std::vector<std::unique_ptr<Obstacle>> m_obstacles;

    // Systèmes annexes
    CollisionManager m_collision;
    ParticleSystem   m_particles;
    HUD              m_hud;

    // Fond défilant
    sf::Sprite  m_bgA, m_bgB;
    float       m_bgScrollX;

    // Textures (non-propriétaires, références)
    sf::Texture(&m_playerTex)[4];
    sf::Texture(&m_bgTex)[4];
    sf::Texture& m_diplomaTex;

    // Polices
    sf::Font& m_ravie;
    sf::Font& m_verdana;

    // Niveaux (pour déverrouillage)
    std::vector<LevelInfo>& m_levels;

    // Variables de jeu
    float m_timeLeft;
    int   m_lives;
    int   m_score;
    float m_spawnTimer;
    float m_betweenTimer;
    float m_btnCool;
    float m_dashOffset;
    float m_obsZigzagTimer;
    int   m_lvl4LastRole;
    float m_lvl4Cooldown;

    // Invincibilité
    bool  m_invincible;
    float m_invTimer;

    // Certificat
    bool  m_certVisible;
    bool  m_certCollected;
    float m_certX, m_certY;
    float m_certGlow;

    // Avertissement début de niveau
    bool  m_showWarning;
    float m_warningTimer;

    // Confetti (niveau 4)
    std::vector<Confetto> m_confetti;

    // Flags de sortie
    bool m_wantsBack;
    bool m_wantsNext;
};