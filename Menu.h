#pragma once
//  Menu.h  –  Menu principal et sélection de niveaux
//  "Définir le menu principal qui s'affiche au lancement"
//  Encapsulation, constructeur, héritage

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>

// ── Informations sur un niveau (affiché sur les cartes) ──────
struct LevelInfo {
    std::string title;
    std::string desc;
    std::string difficulty;
    sf::Color   diffColor;
    bool        locked;
};

// ── Données confetti (aussi utilisées dans HUD::drawWin) ─────
struct Confetto {
    float x, y, speed, rot, rotSpeed, colorIdx, w, h;
};


//  Classe de base : écran générique                        
//  Concept du cours : classe abstraite + héritage          

class Screen {
public:
    virtual ~Screen() = default;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;
};


//  Écran de chargement                                    
class LoadingScreen : public Screen {
public:
    LoadingScreen(sf::Texture& bgTex, sf::Font& font);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;

    bool isDone() const { return m_done; }

private:
    sf::Sprite  m_bg;
    sf::Font& m_font;
    float       m_loading;
    float       m_timer;
    float       m_waitAtEnd;
    bool        m_done;
    sf::Text    m_percentText;
};


//  Menu principal                                          

class MainMenu : public Screen {
public:
    MainMenu(sf::Texture& menuTex,
        sf::Font& ravie, sf::Font& verdana, sf::Font& agency);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;

    // Événements
    void handleMouseClick(int mx, int my);
    void handleKey(sf::Keyboard::Key key);

    bool wantsPlay()  const { return m_wantsPlay; }
    bool wantsQuit()  const { return m_wantsQuit; }
    void resetFlags() { m_wantsPlay = m_wantsQuit = false; }

private:
    sf::Sprite  m_bg;
    sf::Font& m_ravie;
    sf::Font& m_verdana;
    sf::Font& m_agency;

    // Zoom animé du fond
    float m_zoom;
    bool  m_zoomIn;
    float m_drift;

    // Texte défilant
    std::vector<std::string> m_texts;
    int    m_textIndex;
    std::string m_displayed;
    size_t m_charIndex;
    float  m_typeTimer;
    float  m_pauseTimer;
    bool   m_pausing;

    // Bouton Jouer
    float m_jouerY;
    float m_jouerBob;
    bool  m_mouseOverJouer;

    // Menu ouvert (touche ENTRÉE)
    bool  m_menuOpen;
    int   m_selected;
    std::vector<std::string> m_items;
    bool  m_showAbout;

    bool  m_wantsPlay;
    bool  m_wantsQuit;
};


//   Sélection de niveau                                     
class LevelSelectScreen : public Screen {
public:
    LevelSelectScreen(sf::Texture& menuTex,
        sf::Texture cardTex[4],
        sf::Font& ravie, sf::Font& verdana,
        std::vector<LevelInfo>& levels);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;

    void handleMouseClick(int mx, int my);
    void handleKey(sf::Keyboard::Key key);

    bool wantsBack()  const { return m_wantsBack; }
    bool wantsStart() const { return m_wantsStart; }
    int  getSelected() const { return m_selected; }
    void resetFlags() { m_wantsBack = m_wantsStart = false; }

private:
    void drawLevelCard(sf::RenderWindow& window, int i) const;

    sf::Sprite  m_bg;
    sf::Texture(&m_cardTex)[4];
    sf::Font& m_ravie;
    sf::Font& m_verdana;
    std::vector<LevelInfo>& m_levels;

    int   m_selected;
    float m_zoom;
    bool  m_zoomIn;
    float m_drift;

    float m_cardW, m_cardH, m_cardGap;
    float m_gridX, m_gridY;

    bool  m_wantsBack;
    bool  m_wantsStart;
};