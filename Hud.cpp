//  HUD.cpp  –  Affichage tête haute
#include "HUD.h"
#include "Menu.h"
#include "Constants.h"
#include <sstream>
#include <cmath>
#include <algorithm>

using namespace GameConstants;

// ── Fonctions utilitaires (partagées) ────────────────────────
static sf::Uint8 lerpColor(int a, int b, float t) {
    return (sf::Uint8)std::max(0, std::min(255, (int)(a + (b - a) * t)));
}

void drawRoundedBar(sf::RenderWindow& window, sf::Vector2f pos,
    float length, float height, float radius, sf::Color color) {
    sf::RectangleShape rect(sf::Vector2f(length - 2 * radius, height));
    rect.setFillColor(color);
    rect.setPosition(pos.x + radius, pos.y);
    window.draw(rect);
    sf::CircleShape left(radius), right(radius);
    left.setFillColor(color);
    left.setPosition(pos.x, pos.y);
    window.draw(left);
    right.setFillColor(color);
    right.setPosition(pos.x + length - radius * 2, pos.y);
    window.draw(right);
}

void drawGradientRoundedBar(sf::RenderWindow& window, sf::Vector2f pos,
    float width, float height, float radius, float progress) {
    float ratio = progress / 100.f;
    sf::Color start(255, 255, 120), middle(255, 170, 0), end(120, 70, 0), current;
    if (ratio < 0.5f) {
        float t = ratio * 2.f;
        current = { lerpColor(start.r,middle.r,t),
                   lerpColor(start.g,middle.g,t),
                   lerpColor(start.b,middle.b,t) };
    }
    else {
        float t = (ratio - 0.5f) * 2.f;
        current = { lerpColor(middle.r,end.r,t),
                   lerpColor(middle.g,end.g,t),
                   lerpColor(middle.b,end.b,t) };
    }
    sf::VertexArray bar(sf::Quads, 4);
    bar[0].position = { pos.x + radius,      pos.y };
    bar[1].position = { pos.x + width - radius, pos.y };
    bar[2].position = { pos.x + width - radius, pos.y + height };
    bar[3].position = { pos.x + radius,      pos.y + height };
    bar[0].color = start; bar[1].color = current;
    bar[2].color = current; bar[3].color = start;
    window.draw(bar);
    sf::CircleShape l(radius), r(radius);
    l.setPosition(pos.x, pos.y);                l.setFillColor(start);   window.draw(l);
    r.setPosition(pos.x + width - 2 * radius, pos.y); r.setFillColor(current); window.draw(r);
}

// ── Constructeur ──────────────────────────────────────────────
HUD::HUD(sf::Font& ravie, sf::Font& verdana)
    : m_ravie(ravie), m_verdana(verdana) {
}

// ── HUD principal ─────────────────────────────────────────────
void HUD::draw(sf::RenderWindow& window, int level, int lives, int score,
    float timeLeft, int lvl4LastRole) const {
    // Barre de temps
    float bw = 200.f, bh = 26.f, bx = 300.f, by = 10.f, r = bh / 2.f;
    sf::RectangleShape bg(sf::Vector2f(bw - 2 * r, bh));
    bg.setPosition(bx + r, by); bg.setFillColor(sf::Color(0, 0, 0, 150)); window.draw(bg);
    sf::CircleShape cl2(r), cr2(r);
    cl2.setPosition(bx, by); cl2.setFillColor(sf::Color(0, 0, 0, 150)); window.draw(cl2);
    cr2.setPosition(bx + bw - 2 * r, by); cr2.setFillColor(sf::Color(0, 0, 0, 150)); window.draw(cr2);

    float total = TOTAL_TIMES[level];
    float ratio = timeLeft / total;
    sf::Uint8 red = (sf::Uint8)(255 * (1.f - ratio));
    sf::Uint8 green = (sf::Uint8)(255 * ratio);
    sf::Color bc(red, green, 50);
    float fw = bw * ratio;
    if (fw > r * 2) {
        sf::RectangleShape fill(sf::Vector2f(fw - 2 * r, bh));
        fill.setPosition(bx + r, by); fill.setFillColor(bc); window.draw(fill);
        sf::CircleShape fl(r), fr(r);
        fl.setPosition(bx, by); fl.setFillColor(bc); window.draw(fl);
        fr.setPosition(bx + fw - 2 * r, by); fr.setFillColor(bc); window.draw(fr);
    }
    std::ostringstream ss; ss << (int)timeLeft << "s";
    sf::Text tt; tt.setFont(m_ravie); tt.setString(ss.str()); tt.setCharacterSize(14);
    tt.setFillColor(sf::Color::White); tt.setStyle(sf::Text::Bold);
    sf::FloatRect tb2 = tt.getLocalBounds(); tt.setOrigin(tb2.width / 2.f, tb2.height / 2.f);
    tt.setPosition(bx + bw / 2.f, by + bh / 2.f - 2.f); window.draw(tt);

    // Cœurs / vies
    const sf::Color& lc = LIFE_COLORS[level];
    for (int i = 0; i < 3; ++i) {
        sf::Color hc = (i < lives) ? lc : sf::Color(80, 80, 80, 120);
        sf::CircleShape hL(10.f), hR(10.f);
        hL.setFillColor(hc); hL.setPosition(12.f + i * 36.f, 10.f); window.draw(hL);
        hR.setFillColor(hc); hR.setPosition(22.f + i * 36.f, 10.f); window.draw(hR);
        sf::ConvexShape hB; hB.setPointCount(3);
        hB.setPoint(0, { 0,0 }); hB.setPoint(1, { 20,0 }); hB.setPoint(2, { 10,14 });
        hB.setFillColor(hc); hB.setPosition(12.f + i * 36.f, 18.f); window.draw(hB);
    }

    // Score
    std::ostringstream ss2; ss2 << "Score: " << score;
    sf::Text sc; sc.setFont(m_verdana); sc.setString(ss2.str()); sc.setCharacterSize(16);
    sc.setFillColor(sf::Color(255, 215, 0)); sc.setStyle(sf::Text::Bold);
    sf::FloatRect stb = sc.getLocalBounds(); sc.setOrigin(stb.width, 0.f);
    sc.setPosition(790.f, 10.f); window.draw(sc);

    // Nom du niveau
    sf::RectangleShape lb(sf::Vector2f(240.f, 22.f));
    lb.setPosition(10.f, 50.f); lb.setFillColor(sf::Color(0, 0, 0, 140)); window.draw(lb);
    sf::Text lvlt; lvlt.setFont(m_verdana); lvlt.setString(LVL_NAMES[level]);
    lvlt.setCharacterSize(12); lvlt.setFillColor(LVL_COLORS[level]);
    lvlt.setPosition(14.f, 53.f); window.draw(lvlt);

    // Indice niveau 4
    if (level == 3) {
        std::string hint = (lvl4LastRole == 1) ? "Prochain : SAUTER !"
            : (lvl4LastRole == 0) ? "Prochain : SE BAISSER !"
            : "Pret...";
        sf::Color hintCol = (lvl4LastRole == 1) ? sf::Color(100, 220, 100)
            : (lvl4LastRole == 0) ? sf::Color(220, 100, 100)
            : sf::Color(200, 200, 200);
        sf::RectangleShape hb(sf::Vector2f(200.f, 22.f));
        hb.setPosition(10.f, 76.f); hb.setFillColor(sf::Color(0, 0, 0, 130)); window.draw(hb);
        sf::Text ht; ht.setFont(m_verdana); ht.setString(hint); ht.setCharacterSize(12);
        ht.setFillColor(hintCol); ht.setStyle(sf::Text::Bold); ht.setPosition(14.f, 79.f);
        window.draw(ht);
    }

    // Contrôles
    sf::Text ctrl; ctrl.setFont(m_verdana);
    ctrl.setString("Fleches/WASD : bouger | ESPACE/Haut : sauter | BAS : se baisser | ESC : retour");
    ctrl.setCharacterSize(10); ctrl.setFillColor(sf::Color(200, 200, 200, 140));
    ctrl.setPosition(10.f, 578.f); window.draw(ctrl);
}

// ── Vie perdue ────────────────────────────────────────────────
void HUD::drawBetweenLives(sf::RenderWindow& window, int level,
    float betweenTimer) const {
    sf::Color bc = LIFE_COLORS[level];
    sf::RectangleShape od(sf::Vector2f(800, 600));
    od.setFillColor(sf::Color(0, 0, 0, 140)); window.draw(od);
    sf::RectangleShape panel(sf::Vector2f(420.f, 120.f));
    panel.setPosition(190.f, 235.f); panel.setFillColor(sf::Color(15, 15, 35, 230));
    panel.setOutlineColor(bc); panel.setOutlineThickness(2.f); window.draw(panel);
    sf::Text msg; msg.setFont(m_verdana); msg.setString(BETWEEN_MSGS[level]);
    msg.setCharacterSize(14); msg.setFillColor(sf::Color(255, 220, 200));
    sf::FloatRect mb = msg.getLocalBounds(); msg.setOrigin(mb.width / 2.f, 0.f);
    msg.setPosition(400.f, 248.f); window.draw(msg);
    std::ostringstream ss; ss << (int)(betweenTimer + 1);
    sf::Text cd; cd.setFont(m_ravie); cd.setString(ss.str()); cd.setCharacterSize(34);
    cd.setFillColor(bc);
    sf::FloatRect cb = cd.getLocalBounds(); cd.setOrigin(cb.width / 2.f, 0.f);
    cd.setPosition(400.f, 300.f); window.draw(cd);
}

// ── Game Over ─────────────────────────────────────────────────
void HUD::drawGameOver(sf::RenderWindow& window, int level, int score,
    bool& restartClicked, float& btnCool) const {
    sf::Color oc = CERT_BAND_COLORS[level];
    sf::RectangleShape od(sf::Vector2f(800, 600));
    od.setFillColor(sf::Color(0, 0, 0, 200)); window.draw(od);
    sf::RectangleShape panel(sf::Vector2f(440.f, 280.f));
    panel.setPosition(180.f, 155.f); panel.setFillColor(sf::Color(20, 10, 10, 240));
    panel.setOutlineColor(oc); panel.setOutlineThickness(2.5f); window.draw(panel);

    sf::Text title; title.setFont(m_ravie); title.setString(GO_TITLES[level]);
    title.setCharacterSize(28); title.setFillColor(oc);
    sf::FloatRect tb = title.getLocalBounds(); title.setOrigin(tb.width / 2.f, 0.f);
    title.setPosition(400.f, 172.f); window.draw(title);

    sf::Text sub; sub.setFont(m_verdana); sub.setString(GO_SUBS[level]);
    sub.setCharacterSize(14); sub.setFillColor(sf::Color(220, 180, 180));
    sf::FloatRect sb = sub.getLocalBounds(); sub.setOrigin(sb.width / 2.f, 0.f);
    sub.setPosition(400.f, 222.f); window.draw(sub);

    sf::Text s2; s2.setFont(m_verdana); s2.setString(GO_SUBS2[level]);
    s2.setCharacterSize(13); s2.setFillColor(sf::Color(200, 200, 220));
    sf::FloatRect s2b = s2.getLocalBounds(); s2.setOrigin(s2b.width / 2.f, 0.f);
    s2.setPosition(400.f, 246.f); window.draw(s2);

    std::ostringstream ss; ss << "Score final : " << score;
    sf::Text sc; sc.setFont(m_verdana); sc.setString(ss.str()); sc.setCharacterSize(14);
    sc.setFillColor(sf::Color(255, 215, 0));
    sf::FloatRect scb = sc.getLocalBounds(); sc.setOrigin(scb.width / 2.f, 0.f);
    sc.setPosition(400.f, 268.f); window.draw(sc);

    sf::Vector2i mp = sf::Mouse::getPosition(window);
    bool hov = mp.x >= 255 && mp.x <= 545 && mp.y >= 308 && mp.y <= 352;
    sf::RectangleShape btn(sf::Vector2f(290.f, 44.f)); btn.setPosition(255.f, 308.f);
    btn.setFillColor(hov ? oc : sf::Color(oc.r / 2, oc.g / 2, oc.b / 2));
    btn.setOutlineColor(sf::Color(255, 120, 120)); btn.setOutlineThickness(1.5f);
    window.draw(btn);
    sf::Text bt; bt.setFont(m_ravie); bt.setString("Recommencer"); bt.setCharacterSize(18);
    bt.setFillColor(sf::Color::White);
    sf::FloatRect btb = bt.getLocalBounds(); bt.setOrigin(btb.width / 2.f, btb.height / 2.f);
    bt.setPosition(400.f, 327.f); window.draw(bt);

    if (hov && sf::Mouse::isButtonPressed(sf::Mouse::Left) && btnCool <= 0.f) {
        restartClicked = true; btnCool = 0.5f;
    }
}

// ── Victoire ──────────────────────────────────────────────────
void HUD::drawWin(sf::RenderWindow& window, int level, int score,
    bool& nextClicked, float& btnCool,
    const std::vector<Confetto>& confetti,
    const sf::Texture& diplomaTex) const {
    sf::Color oc = CERT_BAND_COLORS[level];
    bool isLast = (level == 3);

    if (isLast) {
        // Écran spécial niveau 4
        sf::Sprite diplomaSprite(diplomaTex);
        diplomaSprite.setScale(800.f / diplomaTex.getSize().x,
            600.f / diplomaTex.getSize().y);
        diplomaSprite.setColor(sf::Color(255, 255, 255, 210));
        window.draw(diplomaSprite);

        sf::Color confColors[5] = {
            sf::Color(255,215,0),sf::Color(255,80,80),
            sf::Color(80,200,255),sf::Color(200,80,255),sf::Color(80,255,150)
        };
        for (const auto& cf : confetti) {
            sf::RectangleShape piece(sf::Vector2f(cf.w, cf.h));
            piece.setOrigin(cf.w / 2.f, cf.h / 2.f);
            piece.setPosition(cf.x, cf.y);
            piece.setFillColor(confColors[(int)cf.colorIdx % 5]);
            piece.setRotation(cf.rot);
            window.draw(piece);
        }

        sf::RectangleShape panel(sf::Vector2f(540.f, 320.f));
        panel.setPosition(130.f, 130.f); panel.setFillColor(sf::Color(5, 5, 25, 215));
        panel.setOutlineColor(sf::Color(255, 215, 0)); panel.setOutlineThickness(3.f);
        window.draw(panel);

        auto drawCenter = [&](sf::Font& f, const std::string& s, int sz,
            sf::Color col, float y) {
                sf::Text t; t.setFont(f); t.setString(s); t.setCharacterSize(sz);
                t.setFillColor(col);
                sf::FloatRect tb2 = t.getLocalBounds(); t.setOrigin(tb2.width / 2.f, 0.f);
                t.setPosition(400.f, y); window.draw(t);
            };

        drawCenter(m_ravie, "FELICITATIONS !", 30, sf::Color(255, 215, 0), 145.f);
        sf::RectangleShape sep2(sf::Vector2f(480.f, 2.f));
        sep2.setPosition(160.f, 190.f); sep2.setFillColor(sf::Color(255, 215, 0, 160));
        window.draw(sep2);
        drawCenter(m_verdana, "Tu as termine tout le parcours scolaire !", 17, sf::Color(180, 50, 50), 202.f);
        drawCenter(m_verdana, "Rien n'est difficile quand on fait l'effort.", 16, sf::Color::White, 228.f);
        drawCenter(m_verdana, "Tu l'as prouve aujourd'hui :", 16, sf::Color::White, 252.f);
        drawCenter(m_verdana, "la perseverance mene toujours au succes !", 16, sf::Color::White, 274.f);
        drawCenter(m_verdana, "Crois en toi, car tu es capable de grandes choses !", 15, sf::Color::White, 298.f);

        std::ostringstream ss; ss << "Score final : " << score;
        drawCenter(m_verdana, ss.str(), 14, sf::Color(255, 215, 0), 322.f);

        sf::Vector2i mp = sf::Mouse::getPosition(window);
        bool hov = mp.x >= 255 && mp.x <= 545 && mp.y >= 368 && mp.y <= 412;
        sf::RectangleShape btn(sf::Vector2f(290.f, 44.f)); btn.setPosition(255.f, 368.f);
        btn.setFillColor(hov ? oc : sf::Color(oc.r / 2, oc.g / 2, oc.b / 2));
        btn.setOutlineColor(oc); btn.setOutlineThickness(1.5f); window.draw(btn);
        sf::Text bt; bt.setFont(m_ravie); bt.setString("Menu Principal"); bt.setCharacterSize(18);
        bt.setFillColor(sf::Color(20, 10, 0));
        sf::FloatRect btb = bt.getLocalBounds(); bt.setOrigin(btb.width / 2.f, btb.height / 2.f);
        bt.setPosition(400.f, 387.f); window.draw(bt);
        if (hov && sf::Mouse::isButtonPressed(sf::Mouse::Left) && btnCool <= 0.f) {
            nextClicked = true; btnCool = 0.5f;
        }
    }
    else {
        // Victoire normale
        sf::RectangleShape od(sf::Vector2f(800, 600));
        od.setFillColor(sf::Color(0, 0, 0, 180)); window.draw(od);
        sf::RectangleShape panel(sf::Vector2f(440.f, 290.f));
        panel.setPosition(180.f, 145.f); panel.setFillColor(sf::Color(10, 20, 40, 240));
        panel.setOutlineColor(oc); panel.setOutlineThickness(2.5f); window.draw(panel);

        sf::Text title; title.setFont(m_ravie); title.setString(WIN_TITLES[level]);
        title.setCharacterSize(26); title.setFillColor(oc);
        sf::FloatRect tb = title.getLocalBounds(); title.setOrigin(tb.width / 2.f, 0.f);
        title.setPosition(400.f, 158.f); window.draw(title);
        sf::RectangleShape sep(sf::Vector2f(360.f, 1.f));
        sep.setPosition(220.f, 200.f); sep.setFillColor(sf::Color(oc.r, oc.g, oc.b, 80));
        window.draw(sep);

        auto drawLine = [&](const std::string& s, int sz, sf::Color col, float y) {
            sf::Text t; t.setFont(m_verdana); t.setString(s); t.setCharacterSize(sz);
            t.setFillColor(col);
            sf::FloatRect tb2 = t.getLocalBounds(); t.setOrigin(tb2.width / 2.f, 0.f);
            t.setPosition(400.f, y); window.draw(t);
            };
        drawLine(WIN_SUB1[level], 14, sf::Color(200, 230, 200), 210.f);
        drawLine(WIN_SUB2[level], 14, sf::Color(255, 200, 150), 232.f);
        std::ostringstream ss; ss << "Score final : " << score;
        drawLine(ss.str(), 14, sf::Color(255, 215, 0), 256.f);
        drawLine(WIN_SUB3[level], 13, sf::Color(150, 200, 255), 278.f);

        sf::Vector2i mp = sf::Mouse::getPosition(window);
        bool hov = mp.x >= 255 && mp.x <= 545 && mp.y >= 308 && mp.y <= 352;
        sf::RectangleShape btn(sf::Vector2f(290.f, 44.f)); btn.setPosition(255.f, 308.f);
        btn.setFillColor(hov ? oc : sf::Color(oc.r / 2, oc.g / 2, oc.b / 2));
        btn.setOutlineColor(oc); btn.setOutlineThickness(1.5f); window.draw(btn);
        sf::Text bt; bt.setFont(m_ravie); bt.setString("Niveau Suivant !"); bt.setCharacterSize(18);
        bt.setFillColor(sf::Color(20, 10, 0));
        sf::FloatRect btb = bt.getLocalBounds(); bt.setOrigin(btb.width / 2.f, btb.height / 2.f);
        bt.setPosition(400.f, 327.f); window.draw(bt);
        if (hov && sf::Mouse::isButtonPressed(sf::Mouse::Left) && btnCool <= 0.f) {
            nextClicked = true; btnCool = 0.5f;
        }
    }
}

void HUD::drawWarning(sf::RenderWindow& window, int level, float alpha) const {
    if (level == 0) return;
    sf::Uint8 a = (sf::Uint8)(220 * alpha);
    sf::Color wc = CERT_BAND_COLORS[level];
    sf::RectangleShape wb(sf::Vector2f(600.f, 80.f)); wb.setPosition(100.f, 220.f);
    wb.setFillColor(sf::Color(30, 0, 0, a)); wb.setOutlineColor(sf::Color(wc.r, wc.g, wc.b, a));
    wb.setOutlineThickness(2.f); window.draw(wb);
    sf::Text wt; wt.setFont(m_ravie); wt.setString(WARN_TITLES[level]);
    wt.setCharacterSize(20); wt.setFillColor(sf::Color(wc.r, wc.g, wc.b, a));
    sf::FloatRect wtb = wt.getLocalBounds(); wt.setOrigin(wtb.width / 2.f, 0.f);
    wt.setPosition(400.f, 230.f); window.draw(wt);
    sf::Text ws; ws.setFont(m_verdana); ws.setString(WARN_SUBS[level]);
    ws.setCharacterSize(13); ws.setFillColor(sf::Color(255, 200, 200, a));
    sf::FloatRect wsb = ws.getLocalBounds(); ws.setOrigin(wsb.width / 2.f, 0.f);
    ws.setPosition(400.f, 262.f); window.draw(ws);
}

void HUD::drawCertMessage(sf::RenderWindow& window, int level, float certGlow) const {
    sf::Uint8 pulse = (sf::Uint8)(200 + std::sin(certGlow * 2.f) * 55.f);
    sf::Color mc = CERT_BAND_COLORS[level];
    sf::RectangleShape mb(sf::Vector2f(480.f, 34.f)); mb.setPosition(160.f, 78.f);
    mb.setFillColor(sf::Color(0, 0, 0, 170));
    mb.setOutlineColor(sf::Color(mc.r, mc.g, mc.b, 200)); mb.setOutlineThickness(1.5f);
    window.draw(mb);
    sf::Text gm; gm.setFont(m_verdana); gm.setString(CERT_MESSAGES[level]);
    gm.setCharacterSize(13); gm.setFillColor(sf::Color(mc.r, mc.g, mc.b, pulse));
    gm.setStyle(sf::Text::Bold);
    sf::FloatRect gmb = gm.getLocalBounds(); gm.setOrigin(gmb.width / 2.f, gmb.height / 2.f);
    gm.setPosition(400.f, 92.f); window.draw(gm);
}