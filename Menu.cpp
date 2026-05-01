//  Menu.cpp  –  Implémentation des écrans (héritage de Screen)
#include "Menu.h"
#include "HUD.h"
#include <cmath>
#include <algorithm>

//   LoadingScreen                                           

LoadingScreen::LoadingScreen(sf::Texture& bgTex, sf::Font& font)
    : m_font(font)
    , m_loading(0.f)
    , m_timer(0.f)
    , m_waitAtEnd(0.f)
    , m_done(false)
{
    m_bg.setTexture(bgTex);
    m_bg.setScale(800.f / bgTex.getSize().x, 600.f / bgTex.getSize().y);
    m_percentText.setFont(font);
    m_percentText.setString("0%");
    m_percentText.setCharacterSize(16);
    m_percentText.setFillColor(sf::Color::Black);
}

void LoadingScreen::update(float dt) {
    m_timer += dt;
    if (m_timer > 2.0f) {
        if (m_loading < 90.f)       m_loading += 20.f * dt;
        else { m_waitAtEnd += dt;   if (m_waitAtEnd > 0.2f) m_loading += 18.f * dt; }
        if (m_loading > 100.f)      m_loading = 100.f;

        std::string s = std::to_string((int)m_loading) + "%";
        m_percentText.setString(s);

        if (m_loading >= 100.f) m_done = true;
    }
}

void LoadingScreen::draw(sf::RenderWindow& window) const {
    window.draw(m_bg);
    float bL = 320.f, bH = 26.f, rad = 13.f, bX = 400.f - bL / 2.f, bY = 540.f;
    drawRoundedBar(window, { bX,bY }, bL, bH, rad, sf::Color(20, 20, 20, 200));
    float prog = (bL / 100.f) * m_loading;
    if (prog >= rad * 2)
        drawGradientRoundedBar(window, { bX,bY }, prog, bH, rad, m_loading);
    sf::Text pt = m_percentText;
    sf::FloatRect tb = pt.getLocalBounds();
    pt.setOrigin(tb.width / 2.f, tb.height / 2.f);
    pt.setPosition(bX + bL / 2.f, bY + bH / 2.f);
    window.draw(pt);
}

//  MainMenu                                                
MainMenu::MainMenu(sf::Texture& menuTex,
    sf::Font& ravie, sf::Font& verdana, sf::Font& agency)
    : m_ravie(ravie), m_verdana(verdana), m_agency(agency)
    , m_zoom(1.0f), m_zoomIn(true), m_drift(0.f)
    , m_textIndex(0), m_charIndex(0), m_typeTimer(0.f)
    , m_pauseTimer(0.f), m_pausing(false)
    , m_jouerY(520.f), m_jouerBob(0.f), m_mouseOverJouer(false)
    , m_menuOpen(false), m_selected(0), m_showAbout(false)
    , m_wantsPlay(false), m_wantsQuit(false)
{
    m_bg.setTexture(menuTex);
    m_bg.setOrigin(menuTex.getSize().x / 2.f, menuTex.getSize().y / 2.f);
    m_bg.setPosition(400.f, 300.f);

    m_texts = {
        "Bienvenue dans The Adventure of Survival !\nChaque choix compte. Evite les obstacles et sauve ta vie,\ncollecte ton diplome et avance dans le niveau suivant.",
        "Primaire, College, Lycee, Universite...\nQuatre etapes, quatre defis differents.\nSauras-tu aller jusqu'au bout du parcours ?"
    };
    m_items = { "A propos","Jouer","Quitter" };
}

void MainMenu::update(float dt) {
    // Zoom fond animé
    if (m_zoomIn) m_zoom += 0.015f * dt; else m_zoom -= 0.05f * dt;
    if (m_zoom > 1.0f) m_zoomIn = false;
    if (m_zoom < 1.0f) m_zoomIn = true;
    m_drift += 1.f * dt;

    sf::Texture* t = const_cast<sf::Texture*>(m_bg.getTexture());
    float texW = t ? (float)t->getSize().x : 800.f;
    float texH = t ? (float)t->getSize().y : 600.f;
    m_bg.setScale((800.f / texW) * m_zoom, (600.f / texH) * m_zoom);
    m_bg.setPosition(400.f + std::sin(m_drift) * 10.f, 300.f);

    // Bob du bouton Jouer
    m_jouerBob += dt * 3.f;
    m_jouerY = 520.f + std::sin(m_jouerBob) * 8.f;

    // Texte animé
    if (m_pausing) {
        m_pauseTimer += dt;
        if (m_pauseTimer >= 1.5f) {
            m_pausing = false; m_pauseTimer = 0.f;
            m_textIndex = (m_textIndex + 1) % (int)m_texts.size();
            m_displayed = ""; m_charIndex = 0; m_typeTimer = 0.f;
        }
    }
    else {
        const std::string& full = m_texts[m_textIndex];
        m_typeTimer += dt;
        if (m_charIndex < full.size() && m_typeTimer >= 0.03f) {
            m_displayed += full[m_charIndex++]; m_typeTimer = 0.f;
        }
        else if (m_charIndex >= full.size()) {
            m_pausing = true; m_pauseTimer = 0.f;
        }
    }
}

void MainMenu::handleMouseClick(int mx, int my) {
    if (mx >= 600 && mx <= 780 && my >= 480 && my <= 570) m_wantsPlay = true;
    if (m_menuOpen) {
        for (int i = 0; i < (int)m_items.size(); ++i) {
            if (mx >= 40 && mx <= 240 && my >= (80 + i * 40) && my <= (80 + i * 40 + 36)) {
                m_selected = i;
                if (m_items[i] == "Quitter")  m_wantsQuit = true;
                else if (m_items[i] == "A propos") m_showAbout = !m_showAbout;
                else if (m_items[i] == "Jouer")    m_wantsPlay = true;
            }
        }
    }
}

void MainMenu::handleKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Enter) m_menuOpen = !m_menuOpen;
    if (key == sf::Keyboard::Space) { m_wantsPlay = true; return; }
    if (m_menuOpen) {
        if (key == sf::Keyboard::Down) m_selected = (m_selected + 1) % (int)m_items.size();
        if (key == sf::Keyboard::Up)   m_selected = (m_selected - 1 + (int)m_items.size()) % (int)m_items.size();
        if (key == sf::Keyboard::Return) {
            if (m_items[m_selected] == "Quitter")  m_wantsQuit = true;
            else if (m_items[m_selected] == "A propos") m_showAbout = !m_showAbout;
            else if (m_items[m_selected] == "Jouer")    m_wantsPlay = true;
        }
        if (key == sf::Keyboard::Escape) m_showAbout = false;
    }
}

void MainMenu::draw(sf::RenderWindow& window) const {
    window.draw(m_bg);
    sf::RectangleShape dark(sf::Vector2f(800, 600));
    dark.setFillColor(sf::Color(0, 0, 0, 100)); window.draw(dark);

    sf::RectangleShape box(sf::Vector2f(700, 140));
    box.setPosition(10, 420); box.setFillColor(sf::Color(0, 0, 0, 160)); window.draw(box);
    sf::Text st; st.setFont(const_cast<sf::Font&>(m_agency));
    st.setCharacterSize(24); st.setFillColor(sf::Color(220, 220, 220));
    st.setString(m_displayed); st.setPosition(60, 440); window.draw(st);

    for (int i = 0;i < 3;i++) {
        sf::RectangleShape l(sf::Vector2f(30, 4)); l.setPosition(20, 20 + i * 10);
        l.setFillColor(sf::Color::White); window.draw(l);
    }

    if (m_menuOpen) {
        for (int i = 0;i < (int)m_items.size();i++) {
            sf::Text t; t.setFont(const_cast<sf::Font&>(m_ravie));
            t.setString(m_items[i]); t.setCharacterSize(20);
            t.setPosition(40, 80 + i * 40);
            t.setFillColor(i == m_selected ? sf::Color::Yellow : sf::Color::White);
            window.draw(t);
        }
    }

    sf::Text glow; glow.setFont(const_cast<sf::Font&>(m_ravie));
    glow.setString("JOUER"); glow.setCharacterSize(29);
    glow.setFillColor(sf::Color(255, 255, 120, m_mouseOverJouer ? 200 : 100));
    glow.setPosition(612.f, m_jouerY + 2.f); window.draw(glow);
    sf::Text jt; jt.setFont(const_cast<sf::Font&>(m_ravie));
    jt.setString("JOUER"); jt.setCharacterSize(28);
    jt.setFillColor(m_mouseOverJouer ? sf::Color::Yellow : sf::Color(255, 255, 120));
    jt.setPosition(610.f, m_jouerY); window.draw(jt);
    sf::Text ht; ht.setFont(const_cast<sf::Font&>(m_ravie));
    ht.setString("Clique ici ou ESPACE"); ht.setCharacterSize(10);
    ht.setFillColor(sf::Color(200, 200, 200, 150)); ht.setPosition(610, 565); window.draw(ht);

    if (m_showAbout) {
        sf::RectangleShape ab(sf::Vector2f(760, 560)); ab.setPosition(20, 20);
        ab.setFillColor(sf::Color(20, 20, 40, 220));
        ab.setOutlineColor(sf::Color(255, 255, 120)); ab.setOutlineThickness(3); window.draw(ab);
        sf::Text sub; sub.setFont(const_cast<sf::Font&>(m_verdana));
        sub.setString("\"The Adventure of Survival\""); sub.setCharacterSize(20);
        sub.setFillColor(sf::Color(255, 170, 0)); sub.setPosition(50, 80); window.draw(sub);
        sf::RectangleShape dl(sf::Vector2f(680, 3)); dl.setPosition(50, 110);
        dl.setFillColor(sf::Color(255, 170, 0)); window.draw(dl);

        std::vector<std::pair<std::string, sf::Color>> alines = {
             {" Gameplay :",sf::Color(255,255,120)},{"Le joueur doit avancer seul a travers plusieurs niveaux",sf::Color(220,220,220)},
             {"en evitant des obstacles et en atteignant des objectifs",sf::Color(200,200,200)},{"qui changent selon chaque etape.",sf::Color(200,200,200)},
             {"",sf::Color::Transparent},{" Progression :",sf::Color(255,255,120)},
             {"Chaque niveau represente une etape du parcours scolaire",sf::Color(220,220,220)},
             {"(primaire, college, lycee, universite), avec une difficulte",sf::Color(200,200,200)},
             {"qui augmente progressivement.",sf::Color(200,200,200)},{"",sf::Color::Transparent},
             {"Defi :",sf::Color(255,255,120)},{"Le joueur doit faire preuve de reflexion, de rapidite",sf::Color(220,220,220)},
             {"et de strategie pour surmonter les obstacles et progresser.",sf::Color(200,200,200)},{"",sf::Color::Transparent},
             {"Objectif final :",sf::Color(255,255,120)},{"Terminer le parcours scolaire avec succes en atteignant",sf::Color(220,220,220)},
             {"tous les objectifs jusqu'a la fin du jeu.",sf::Color(200,200,200)},{"",sf::Color::Transparent},
             {"Developpeur : [Hajar & Malak]",sf::Color(255,100,100)},{"",sf::Color::Transparent},{"Bonne chance !",sf::Color(255,255,120)}
        };

        float yo = 135;
        for (const auto& ld : alines) {
            if (ld.second != sf::Color::Transparent) {
                sf::Text tl; tl.setFont(const_cast<sf::Font&>(m_verdana));
                tl.setString(ld.first); tl.setCharacterSize(16);
                tl.setFillColor(ld.second); tl.setPosition(55, yo); window.draw(tl); yo += 24;
            }
            else yo += 10;
        }
    }
}


//   LevelSelectScreen                                       
LevelSelectScreen::LevelSelectScreen(sf::Texture& menuTex,
    sf::Texture cardTex[4],
    sf::Font& ravie, sf::Font& verdana,
    std::vector<LevelInfo>& levels)
    : m_cardTex(*reinterpret_cast<sf::Texture(*)[4]>(cardTex))
    , m_ravie(ravie), m_verdana(verdana)
    , m_levels(levels)
    , m_selected(0)
    , m_zoom(1.0f), m_zoomIn(true), m_drift(0.f)
    , m_cardW(340.f), m_cardH(170.f), m_cardGap(20.f)
    , m_wantsBack(false), m_wantsStart(false)
{
    m_bg.setTexture(menuTex);
    m_bg.setOrigin(menuTex.getSize().x / 2.f, menuTex.getSize().y / 2.f);
    m_bg.setPosition(400.f, 300.f);
    m_gridX = (800.f - (m_cardW * 2 + m_cardGap)) / 2.f;
    m_gridY = 130.f;
}

void LevelSelectScreen::update(float dt) {
    if (m_zoomIn) m_zoom += 0.015f * dt; else m_zoom -= 0.05f * dt;
    if (m_zoom > 1.0f) m_zoomIn = false;
    if (m_zoom < 1.0f) m_zoomIn = true;
    m_drift += 1.f * dt;

    sf::Texture* t = const_cast<sf::Texture*>(m_bg.getTexture());
    float texW = t ? (float)t->getSize().x : 800.f, texH = t ? (float)t->getSize().y : 600.f;
    m_bg.setScale((800.f / texW) * m_zoom, (600.f / texH) * m_zoom);
    m_bg.setPosition(400.f + std::sin(m_drift) * 10.f, 300.f);
}

void LevelSelectScreen::handleMouseClick(int mx, int my) {
    for (int i = 0;i < 4;i++) {
        int col = i % 2, row = i / 2;
        float cx = m_gridX + col * (m_cardW + m_cardGap), cy = m_gridY + row * (m_cardH + m_cardGap);
        if (mx >= cx && mx <= cx + m_cardW && my >= cy && my <= cy + m_cardH) {
            if (m_selected == i && !m_levels[i].locked) m_wantsStart = true;
            else m_selected = i;
        }
    }
}

void LevelSelectScreen::handleKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Escape) { m_wantsBack = true; return; }
    if (key == sf::Keyboard::Right && m_selected % 2 == 0) m_selected++;
    if (key == sf::Keyboard::Left && m_selected % 2 == 1) m_selected--;
    if (key == sf::Keyboard::Down && m_selected < 2)    m_selected += 2;
    if (key == sf::Keyboard::Up && m_selected >= 2)    m_selected -= 2;
    if (key == sf::Keyboard::Return && !m_levels[m_selected].locked) m_wantsStart = true;
}

void LevelSelectScreen::drawLevelCard(sf::RenderWindow& window, int i) const {
    int col = i % 2, row = i / 2;
    float cx = m_gridX + col * (m_cardW + m_cardGap), cy = m_gridY + row * (m_cardH + m_cardGap);
    bool sel = (i == m_selected), locked = m_levels[i].locked;

    sf::Sprite cardSprite(m_cardTex[i]);
    cardSprite.setScale(m_cardW / (float)m_cardTex[i].getSize().x,
        m_cardH / (float)m_cardTex[i].getSize().y);
    cardSprite.setPosition(cx, cy);
    cardSprite.setColor(locked ? sf::Color(255, 255, 255, 60) : sf::Color::White);
    window.draw(cardSprite);

    sf::Color overlayCol = locked ? sf::Color(0, 0, 0, 160) : (sel ? sf::Color(0, 0, 0, 80) : sf::Color(0, 0, 0, 120));
    sf::RectangleShape overlay(sf::Vector2f(m_cardW, m_cardH));
    overlay.setPosition(cx, cy); overlay.setFillColor(overlayCol); window.draw(overlay);

    if (sel && !locked) {
        sf::RectangleShape border(sf::Vector2f(m_cardW, m_cardH));
        border.setPosition(cx, cy); border.setFillColor(sf::Color::Transparent);
        border.setOutlineThickness(3.f); border.setOutlineColor(sf::Color(255, 220, 50, 220));
        window.draw(border);
    }

    if (locked) {
        sf::Text lt; lt.setFont(const_cast<sf::Font&>(m_verdana));
        lt.setString("[VERROUILLE]"); lt.setCharacterSize(14);
        lt.setFillColor(sf::Color(150, 150, 150));
        lt.setPosition(cx + m_cardW / 2.f - 55.f, cy + m_cardH / 2.f - 10.f); window.draw(lt);
        sf::Text ltt; ltt.setFont(const_cast<sf::Font&>(m_verdana));
        ltt.setString(m_levels[i].title); ltt.setCharacterSize(18);
        ltt.setFillColor(sf::Color(100, 100, 100));
        ltt.setPosition(cx + 16.f, cy + 16.f); window.draw(ltt);
        return;
    }

    sf::Text titleText; titleText.setFont(const_cast<sf::Font&>(m_verdana));
    titleText.setString(m_levels[i].title); titleText.setCharacterSize(20);
    titleText.setStyle(sf::Text::Bold);
    titleText.setFillColor(sel ? sf::Color(255, 220, 50) : sf::Color(255, 255, 200));
    titleText.setPosition(cx + 16.f, cy + 16.f); window.draw(titleText);

    sf::RectangleShape sep(sf::Vector2f(m_cardW - 32.f, 1.f));
    sep.setPosition(cx + 16.f, cy + 46.f); sep.setFillColor(sf::Color(255, 220, 50, sel ? 180 : 60));
    window.draw(sep);

    sf::Text descText; descText.setFont(const_cast<sf::Font&>(m_verdana));
    descText.setString(m_levels[i].desc); descText.setCharacterSize(13);
    descText.setFillColor(sf::Color::White);
    descText.setPosition(cx + 16.f, cy + 58.f); window.draw(descText);

    sf::Color dc = m_levels[i].diffColor;
    sf::RectangleShape badge(sf::Vector2f(100.f, 30.f));
    badge.setPosition(cx + 16.f, cy + m_cardH - 40.f);
    badge.setFillColor(sf::Color(dc.r, dc.g, dc.b, 60));
    badge.setOutlineThickness(1.f); badge.setOutlineColor(sf::Color(dc.r, dc.g, dc.b, 180));
    window.draw(badge);

    sf::Text diffText; diffText.setFont(const_cast<sf::Font&>(m_verdana));
    diffText.setString(m_levels[i].difficulty); diffText.setCharacterSize(18);
    diffText.setFillColor(dc); diffText.setPosition(cx + 24.f, cy + m_cardH - 36.f);
    window.draw(diffText);
}

void LevelSelectScreen::draw(sf::RenderWindow& window) const {
    window.draw(m_bg);
    sf::RectangleShape dark(sf::Vector2f(800, 600));
    dark.setFillColor(sf::Color(0, 0, 0, 120)); window.draw(dark);

    sf::Text tm; tm.setFont(const_cast<sf::Font&>(m_ravie));
    tm.setString("-- CHOISISSEZ VOTRE NIVEAU --"); tm.setCharacterSize(26);
    tm.setFillColor(sf::Color(255, 220, 50));
    sf::FloatRect tb = tm.getLocalBounds(); tm.setOrigin(tb.width / 2.f, 0.f);
    tm.setPosition(400.f, 30.f); window.draw(tm);

    sf::Text tsub; tsub.setFont(const_cast<sf::Font&>(m_verdana));
    tsub.setString("Votre parcours scolaire vous attend. Choisissez avec soin.");
    tsub.setCharacterSize(14); tsub.setFillColor(sf::Color(160, 170, 190));
    sf::FloatRect sb = tsub.getLocalBounds(); tsub.setOrigin(sb.width / 2.f, 0.f);
    tsub.setPosition(400.f, 75.f); window.draw(tsub);

    sf::RectangleShape tl(sf::Vector2f(500.f, 1.f)); tl.setPosition(150.f, 110.f);
    tl.setFillColor(sf::Color(255, 220, 50, 100)); window.draw(tl);

    for (int i = 0;i < 4;i++) drawLevelCard(window, i);

    sf::Text hint; hint.setFont(const_cast<sf::Font&>(m_verdana));
    hint.setString("ENTREE pour lancer | ESC pour revenir"); hint.setCharacterSize(13);
    hint.setFillColor(sf::Color(120, 130, 150));
    sf::FloatRect hb = hint.getLocalBounds(); hint.setOrigin(hb.width / 2.f, 0.f);
    hint.setPosition(400.f, 560.f); window.draw(hint);

    bool can = !m_levels[m_selected].locked;
    sf::RectangleShape lb(sf::Vector2f(160.f, 38.f)); lb.setPosition(620.f, 548.f);
    lb.setFillColor(can ? sf::Color(255, 200, 30, 220) : sf::Color(60, 60, 60, 200));
    lb.setOutlineThickness(1.5f);
    lb.setOutlineColor(can ? sf::Color(255, 230, 100) : sf::Color(80, 80, 80));
    window.draw(lb);
    sf::Text lt; lt.setFont(const_cast<sf::Font&>(m_ravie));
    lt.setString(can ? "LANCER !" : "VERROUILLE"); lt.setCharacterSize(16);
    lt.setFillColor(can ? sf::Color(30, 20, 0) : sf::Color(100, 100, 100));
    lt.setPosition(630.f, 555.f); window.draw(lt);
}