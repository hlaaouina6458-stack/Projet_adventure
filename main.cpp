#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <iostream>

#include "Constants.h"
#include "GameException.h"
#include "ResourceManager.h"
#include "Menu.h"
#include "GameLevel.h"

using namespace GameConstants;

enum class AppState { LOADING, MENU, LEVEL_SELECT, GAME };

int main() {
    std::srand((unsigned)std::time(nullptr));

    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H),
        "The Adventure of Survival");
    window.setFramerateLimit(FPS_LIMIT);

    ResourceManager res;

    sf::Font ravieFont, verdanaFont, agencyFont;
    try {
        res.loadFont(ravieFont, "RAVIE.ttf");
        res.loadFont(verdanaFont, "verdana.ttf");
        res.loadFont(agencyFont, "AGENCYB.TTF");
    }
    catch (const GameExceptions::ResourceLoadException& e) {
        std::cerr << "[ERREUR Police] " << e.what() << "\n";
    }

    sf::Texture loadingBgTex = res.loadBgTex("123456789.jpeg", sf::Color(10, 10, 20));
    sf::Texture menuTex = res.loadBgTex("image2.png", sf::Color(20, 30, 60));

    sf::Texture cardImgTex[4];
    cardImgTex[0] = res.loadBgTex("bg1.png", sf::Color(40, 80, 40));
    cardImgTex[1] = res.loadBgTex("bg2.png", sf::Color(20, 40, 80));
    cardImgTex[2] = res.loadBgTex("bg33.png", sf::Color(60, 20, 40));
    cardImgTex[3] = res.loadBgTex("bg4.png", sf::Color(30, 10, 50));

    sf::Texture bgTex[4];
    bgTex[0] = res.loadBgTex("bg1.png", sf::Color(40, 80, 120));
    bgTex[1] = res.loadBgTex("bg2.png", sf::Color(20, 20, 50));
    bgTex[2] = res.loadBgTex("bg33.png", sf::Color(30, 10, 40));
    bgTex[3] = res.loadBgTex("bg4.png", sf::Color(10, 5, 20));

    sf::Texture playerTex[4];
    playerTex[0] = res.loadSpriteTex("player.png", sf::Color::Cyan);
    playerTex[1] = res.loadSpriteTex("p2.png", sf::Color(220, 60, 200));
    playerTex[2] = res.loadSpriteTex("p3.png", sf::Color(220, 80, 80));
    playerTex[3] = res.loadSpriteTex("ChatGPT Image 23 avr. 2026, 12_01_22.png", sf::Color(180, 60, 200));

    sf::Texture diplomaTex = res.loadBgTex("finalimage.png", sf::Color(20, 10, 40));

    sf::Music music;
    if (res.openMusic(music, "music.ogg")) {
        music.setLoop(true);
        music.play();
    }

    std::vector<LevelInfo> levels = {
        {"Niveau 1 - Primaire",
         "Decouvre les bases du monde.\nObstacles simples, rythme lent.\nParfait pour commencer.",
         "Facile",    sf::Color(255,200,50), false},
        {"Niveau 2 - College",
         "Les defis se multiplient.\nNouvelles zones a explorer.\nFais attention aux pieges !",
         "Moyen",     sf::Color(255,140,0),  true},
        {"Niveau 3 - Lycee",
         "Le parcours devient serieux.\nReflexion et rapidite requises.\nChaque erreur compte.",
         "Difficile", sf::Color(220,80,80),  true},
        {"Niveau 4 - Universite",
         "Le niveau ultime t'attend.\nStrategies avancees seulement.\nSauras-tu finir ?",
         "Expert",    sf::Color(180,60,200), true},
    };

    AppState appState = AppState::LOADING;

    auto loading = std::make_unique<LoadingScreen>(loadingBgTex, ravieFont);
    auto menu = std::make_unique<MainMenu>(menuTex, ravieFont, verdanaFont, agencyFont);
    auto levelSel = std::make_unique<LevelSelectScreen>(menuTex, cardImgTex,
        ravieFont, verdanaFont, levels);
    std::unique_ptr<GameLevel> gameLevel;

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (appState == AppState::MENU) {
                if (event.type == sf::Event::MouseButtonPressed
                    && event.mouseButton.button == sf::Mouse::Left)
                    menu->handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                if (event.type == sf::Event::KeyPressed)
                    menu->handleKey(event.key.code);
            }
            else if (appState == AppState::LEVEL_SELECT) {
                if (event.type == sf::Event::MouseButtonPressed
                    && event.mouseButton.button == sf::Mouse::Left)
                    levelSel->handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                if (event.type == sf::Event::KeyPressed)
                    levelSel->handleKey(event.key.code);
            }
            else if (appState == AppState::GAME && gameLevel) {
                if (event.type == sf::Event::KeyPressed)
                    gameLevel->handleKey(event.key.code);
                if (event.type == sf::Event::MouseButtonPressed)
                    gameLevel->handleMouseClick(window);
            }
        }

        if (appState == AppState::LOADING) {
            loading->update(dt);
            if (loading->isDone()) appState = AppState::MENU;
        }
        else if (appState == AppState::MENU) {
            menu->update(dt);
            if (menu->wantsQuit()) { window.close(); continue; }
            if (menu->wantsPlay()) {
                menu->resetFlags();
                appState = AppState::LEVEL_SELECT;
            }
        }
        else if (appState == AppState::LEVEL_SELECT) {
            levelSel->update(dt);
            if (levelSel->wantsBack()) {
                levelSel->resetFlags();
                appState = AppState::MENU;
            }
            if (levelSel->wantsStart()) {
                int lvl = levelSel->getSelected();
                levelSel->resetFlags();
                try {
                    gameLevel = std::make_unique<GameLevel>(
                        lvl, playerTex, bgTex,
                        ravieFont, verdanaFont, diplomaTex, levels);
                    appState = AppState::GAME;
                }
                catch (const GameExceptions::InvalidLevelException& e) {
                    std::cerr << "[ERREUR] " << e.what() << "\n";
                }
                catch (const GameExceptions::GameException& e) {
                    std::cerr << "[ERREUR Jeu] " << e.what() << "\n";
                }
            }
        }
        else if (appState == AppState::GAME && gameLevel) {
            gameLevel->update(dt);
            if (gameLevel->wantsBack()) {
                gameLevel.reset();
                appState = AppState::LEVEL_SELECT;
            }
            if (gameLevel->wantsNextLevel()) {
                gameLevel.reset();
                appState = AppState::LEVEL_SELECT;
            }
        }

        window.clear();

        if (appState == AppState::LOADING)      loading->draw(window);
        else if (appState == AppState::MENU)          menu->draw(window);
        else if (appState == AppState::LEVEL_SELECT)  levelSel->draw(window);
        else if (appState == AppState::GAME && gameLevel) gameLevel->draw(window);

        window.display();
    }

    return 0;
}