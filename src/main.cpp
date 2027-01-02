#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <set>
#include <utility>
#include <vector>

using namespace geode::prelude;

// ============================================================
// THEMES
// ============================================================

struct Theme {
    char const* name;
    ccColor3B line, light, body, back, bg;
};

static Theme const THEMES[43] = {
    {"Amethyst", {215,180,255}, {255,255,255}, {75,45,105}, {85,60,115}, {35,22,48}},
    {"Cosmic", {143,168,255}, {255,233,255}, {20,16,58}, {59,42,122}, {5,3,26}},
    {"Lava", {255,106,0}, {255,224,102}, {42,10,5}, {107,26,8}, {28,5,2}},
    {"Ice", {200,244,255}, {255,255,255}, {63,127,192}, {90,154,208}, {29,63,110}},
    {"Jungle", {95,208,74}, {216,255,106}, {31,61,24}, {46,90,40}, {12,32,16}},
    {"Temple", {224,184,96}, {255,240,176}, {107,74,34}, {122,90,48}, {42,28,10}},
    {"Circuit", {0,224,138}, {176,255,216}, {6,42,34}, {13,74,58}, {2,21,18}},
    {"Castle", {192,198,208}, {255,211,106}, {74,79,92}, {88,94,112}, {32,36,46}},
    {"Candy", {255,122,192}, {184,255,240}, {208,80,143}, {185,104,156}, {106,42,88}},
    {"Ocean", {63,208,255}, {192,255,240}, {10,58,106}, {18,89,138}, {4,32,60}},
    {"Industrial", {255,196,0}, {255,255,255}, {58,58,58}, {85,85,85}, {30,30,30}},
    {"Sakura", {255,176,208}, {255,255,255}, {106,48,80}, {138,74,106}, {46,20,36}},
    {"Desert", {240,200,120}, {255,244,204}, {168,116,58}, {184,138,80}, {90,58,24}},
    {"Toxic", {170,255,0}, {240,255,144}, {36,56,0}, {58,90,8}, {16,26,0}},
    {"Steampunk", {201,138,75}, {255,224,160}, {61,38,20}, {92,60,32}, {28,16,8}},
    {"Void", {106,76,255}, {224,216,255}, {5,2,12}, {28,16,56}, {0,0,0}},
    {"Neon", {0,255,255}, {255,0,204}, {10,10,32}, {32,48,106}, {4,4,26}},
    {"Snow", {255,255,255}, {191,232,255}, {143,180,216}, {122,160,200}, {58,90,128}},
    {"Blood", {255,32,56}, {255,154,154}, {58,0,8}, {96,10,24}, {22,0,4}},
    {"Forest", {143,224,112}, {255,240,154}, {58,40,20}, {28,74,36}, {10,36,18}},
    {"Gothic", {184,168,200}, {255,64,112}, {22,18,30}, {48,40,64}, {10,8,16}},
    {"Matrix", {0,255,65}, {176,255,176}, {0,24,0}, {0,64,16}, {0,8,0}},
    {"Sunset", {255,208,96}, {255,240,192}, {176,64,90}, {138,58,112}, {58,24,72}},
    {"Crypt", {154,176,154}, {208,255,128}, {42,50,44}, {56,68,58}, {16,22,15}},
    {"Clouds", {255,255,255}, {255,246,192}, {156,200,240}, {192,224,255}, {90,144,208}},
    {"Honey", {255,194,26}, {255,243,160}, {168,100,0}, {184,122,16}, {74,42,0}},
    {"Retro", {255,79,216}, {255,230,0}, {42,16,96}, {64,32,138}, {18,8,48}},
    {"Marble", {244,244,244}, {212,175,55}, {184,188,196}, {138,142,152}, {58,60,68}},
    {"Thunder", {255,240,0}, {255,255,255}, {26,32,56}, {48,58,96}, {10,14,28}},
    {"Royal", {255,215,0}, {255,255,255}, {58,10,90}, {88,32,122}, {26,4,48}},
    {"Cyberpunk", {255,0,170}, {0,255,255}, {28,8,56}, {48,16,96}, {8,4,24}},
    {"Autumn", {255,140,40}, {255,220,120}, {96,40,8}, {128,64,16}, {42,20,6}},
    {"Emerald", {40,255,140}, {180,255,220}, {8,64,40}, {16,96,60}, {4,28,18}},
    {"Obsidian", {220,220,220}, {255,255,255}, {18,18,22}, {40,40,48}, {6,6,10}},
    {"Coral", {255,120,110}, {255,220,210}, {120,40,40}, {150,60,56}, {50,18,18}},
    {"Mint", {120,255,200}, {240,255,250}, {30,90,70}, {50,130,100}, {12,40,30}},
    {"Magma", {255,80,40}, {255,200,120}, {48,12,8}, {90,24,12}, {20,6,4}},
    {"Cobalt", {80,160,255}, {220,240,255}, {12,32,88}, {24,56,128}, {4,12,40}},
    {"Midnight", {140,140,255}, {255,255,255}, {8,8,40}, {20,20,80}, {2,2,14}},
    {"Frost", {200,240,255}, {255,255,255}, {60,100,140}, {90,140,180}, {20,50,80}},
    {"Beach", {255,245,200}, {255,255,255}, {235,195,120}, {190,145,85}, {65,175,200}},
    {"Tidal Wave", {215,250,255}, {70,220,255}, {8,24,72}, {3,8,32}, {14,52,140}},
    {"SLAUGHTERHOUSE", {255,18,28}, {255,92,72}, {26,2,5}, {72,4,10}, {8,0,2}}
};

// ============================================================
// CONSTANTS AND HELPERS
// ============================================================

static constexpr int SQUARE = 211;
static constexpr int DECO_LAYER = 999;

static constexpr int LINE = 900;
static constexpr int LIGHT = 901;
static constexpr int BODY = 902;
static constexpr int FAR_CH = 903;
static constexpr int BG_CH = 904;

using Cell = std::pair<int, int>;

static Cell cellOf(CCPoint p) {
    return {
        (int)std::lround((p.x - 15.f) / 30.f),
        (int)std::lround((p.y - 15.f) / 30.f)
    };
}

static unsigned hashCell(int x, int y) {
    unsigned h =
        (unsigned)x * 73856093u ^
        (unsigned)y * 19349663u;

    return h ^ (h >> 13);
}

static ccColor3B hsv(float h, float s, float v) {
    auto f = [&](float n) {
        float k = std::fmod(n + h / 60.f, 6.f);
        return (int)(
            255.f *
            (v - v * s * std::max(
                0.f,
                std::min({k, 4.f - k, 1.f})
            ))
        );
    };

    return ccc3(f(5), f(3), f(1));
}

// ============================================================
// CLASSIC SETS
// ============================================================

struct Set {
    int face;
    int top;
    int hang;
};

static constexpr Set SETS[43] = {
    {8,0,179}, {9,0,123}, {10,0,179}, {11,0,123},
    {12,0,179}, {13,0,123}, {14,0,179}, {15,0,123},
    {16,0,179}, {17,0,123}, {18,0,179}, {19,0,123},
    {20,0,179}, {21,0,123}, {22,0,179}, {23,0,123},
    {24,0,179}, {25,0,123}, {26,0,179}, {27,0,123},
    {28,0,179}, {29,0,123}, {30,0,179}, {31,0,123},
    {32,0,179}, {33,0,123}, {34,0,179}, {35,0,123},
    {36,0,179}, {37,0,123}, {38,0,179}, {39,0,123},
    {40,0,179}, {41,0,123}, {42,0,179}, {43,0,123},
    {44,0,179}, {45,0,123}, {46,0,179}, {47,0,123},
    {48,0,179}, {49,0,123}, {50,0,179}
};

// ============================================================
// EDITOR UI MOD
// ============================================================

class $modify(DecoUI, EditorUI) {
    struct Fields {
        int style = 0;
        bool bg = true;
        bool custom = false;
        bool smartGlow = false;

        int hue = 200;
        int sat = 80;
        int val = 90;

        CCNode* panel = nullptr;
        CCNode* art = nullptr;
        CCNode* drawing = nullptr;
        CCLabelBMFont* label = nullptr;
    };

    // --------------------------------------------------------
    // INITIALIZATION
    // --------------------------------------------------------

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto win = CCDirector::get()->getWinSize();

        float cx = win.width / 2.f;
        float cy = win.height / 2.f;

        auto button = [&](
            CCMenu* menu,
            char const* text,
            CCPoint at,
            float scale,
            SEL_MenuHandler fn
        ) {
            auto spr = ButtonSprite::create(text);
            if (!spr)
                return;

            spr->setScale(scale);

            auto btn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                fn
            );

            if (!btn)
                return;

            btn->setPosition(at);
            menu->addChild(btn);
        };

        auto open = CCMenu::create();
        open->setPosition({0, 0});

        auto box = CCScale9Sprite::create("GJ_button_01.png");

        if (box) {
            box->setContentSize({40, 40});

            auto boxText = CCLabelBMFont::create(
                "deco",
                "bigFont.fnt"
            );

            if (boxText) {
                boxText->setScale(.38f);
                boxText->setPosition({20, 21});
                box->addChild(boxText);
            }

            auto boxBtn = CCMenuItemSpriteExtra::create(
                box,
                this,
                menu_selector(DecoUI::onToggle)
            );

            if (boxBtn) {
                boxBtn->setPosition({95, cy - 10});
                open->addChild(boxBtn);
            }
        }

        this->addChild(open, 100);

        auto panel = CCNode::create();

        auto back = CCLayerColor::create(
            ccc4(20, 14, 40, 235),
            320,
            245
        );

        back->setPosition({cx - 160, cy - 140});
        panel->addChild(back);

        auto art = CCNode::create();
        art->setPosition({cx - 45, cy + 20});
        panel->addChild(art, 1);

        auto label = CCLabelBMFont::create(
            "",
            "bigFont.fnt"
        );

        label->setScale(.4f);
        label->setPosition({cx, cy + 88});
        panel->addChild(label, 2);

        auto menu = CCMenu::create();
        menu->setPosition({cx, cy});

        button(menu, "<", {-135, 20}, .7f,
            menu_selector(DecoUI::onPrev));

        button(menu, ">", {135, 20}, .7f,
            menu_selector(DecoUI::onNext));

        button(menu, "+5", {-95, -45}, .55f,
            menu_selector(DecoUI::onNext5));

        button(menu, "+10", {-30, -45}, .55f,
            menu_selector(DecoUI::onNext10));

        button(menu, "Random", {75, -45}, .55f,
            menu_selector(DecoUI::onRandom));

        button(menu, "Deco", {-95, -82}, .7f,
            menu_selector(DecoUI::onApply));

        button(menu, "Clear", {0, -82}, .7f,
            menu_selector(DecoUI::onClear));

        button(menu, "X", {125, -82}, .7f,
            menu_selector(DecoUI::onToggle));

        button(menu, "Smart Glow", {0, -116}, .55f,
            menu_selector(DecoUI::onGlowToggle));

        panel->addChild(menu, 3);
        panel->setVisible(false);

        this->addChild(panel, 200);

        m_fields->panel = panel;
        m_fields->art = art;
        m_fields->label = label;

        shift(0);
        syncLayerVisibility();

        return true;
    }

    // --------------------------------------------------------
    // UI
    // --------------------------------------------------------

    void onToggle(CCObject*) {
        if (!m_fields->panel)
            return;

        m_fields->panel->setVisible(
            !m_fields->panel->isVisible()
        );
    }

    void onGlowToggle(CCObject*) {
        m_fields->smartGlow = !m_fields->smartGlow;
        preview();

        FLAlertLayer::create(
            "Smart Glow",
            m_fields->smartGlow
                ? "Smart Glow enabled for the next decoration pass."
                : "Smart Glow disabled.",
            "OK"
        )->show();
    }

    int themeIndex() {
        return m_fields->style / 6;
    }

    ccColor3B tint(ccColor3B c) {
        int kind =
            themeIndex() == 41
                ? 0
                : m_fields->style % 6;

        if (kind == 4) {
            return ccc3(
                c.r / 2,
                c.g / 2,
                c.b * 3 / 4
            );
        }

        if (kind == 5) {
            return ccc3(
                255 - c.r,
                255 - c.g,
                255 - c.b
            );
        }

        return c;
    }

    // --------------------------------------------------------
    // PREVIEW
    // --------------------------------------------------------

    void preview() {
        if (!m_fields->art)
            return;

        m_fields->art->removeAllChildren();

        int s = themeIndex();

        auto bg = tint(THEMES[s].bg);

        auto back = CCLayerColor::create(
            ccc4(bg.r, bg.g, bg.b, 255),
            150,
            90
        );

        back->setPosition({-30, -38});
        m_fields->art->addChild(back);

        m_fields->drawing = m_fields->art;

        for (int x = 0; x < 3; x++) {
            CCPoint p = {
                x * 30.f + 15.f,
                0.f
            };

            if (m_fields->smartGlow) {
                smartGlow(
                    p,
                    true,
                    true,
                    x == 0,
                    x == 2,
                    hashCell(x + 2, 3)
                );
            }

            put(
                p,
                30,
                30,
                BODY,
                ZLayer::T1,
                1
            );

            if (s != 41)
                depth(p, true, x == 2);

            drawStyle(
                s,
                p,
                hashCell(x + 2, 3),
                true,
                true,
                x == 0,
                x == 2
            );
        }

        m_fields->drawing = nullptr;
    }

    // --------------------------------------------------------
    // STYLE NAVIGATION
    // --------------------------------------------------------

    void shift(int d) {
        static char const* KINDS[6] = {
            "Objects",
            "Modern",
            "Detailed",
            "Glow",
            "Dusk",
            "Invert"
        };

        int st = (
            m_fields->style + d % 258 + 258
        ) % 258;

        m_fields->style = st;

        auto text = fmt::format(
            "{}/258 {} {}",
            st + 1,
            THEMES[themeIndex()].name,
            KINDS[st % 6]
        );

        if (m_fields->label)
            m_fields->label->setString(text.c_str());

        preview();
    }

    void onPrev(CCObject*) {
        shift(-1);
    }

    void onNext(CCObject*) {
        shift(1);
    }

    void onNext5(CCObject*) {
        shift(5);
    }

    void onNext10(CCObject*) {
        shift(10);
    }

    void onRandom(CCObject*) {
        shift(1 + std::rand() % 257);
    }

    // --------------------------------------------------------
    // COLOR CHANNELS
    // --------------------------------------------------------

    void setChannel(int id, ccColor3B color) {
        if (!m_editorLayer ||
            !m_editorLayer->m_levelSettings ||
            !m_editorLayer->m_levelSettings->m_effectManager)
            return;

        auto action =
            m_editorLayer->m_levelSettings
                ->m_effectManager
                ->getColorAction(id);

        if (!action)
            return;

        action->m_color = tint(color);
        action->m_fromColor = tint(color);
    }

    // --------------------------------------------------------
    // CLEAR GENERATED DECOR
    // --------------------------------------------------------

    void onClear(CCObject*) {
        if (!m_editorLayer)
            return;

        this->deselectAll();

        std::vector<GameObject*> old;

        for (auto o : CCArrayExt<GameObject*>(
            m_editorLayer->m_objects
        )) {
            if (o && o->m_editorLayer == DECO_LAYER)
                old.push_back(o);
        }

        for (auto o : old)
            m_editorLayer->removeObject(o, true);
    }

    // --------------------------------------------------------
    // CREATE DECORATION
    // --------------------------------------------------------

    void put(
        CCPoint c,
        float w,
        float h,
        int ch,
        ZLayer z,
        int order,
        float rot = 0.f
    ) {
        if (m_fields->drawing) {
            auto const& t = THEMES[themeIndex()];

            ccColor3B col = tint(
                ch == LINE ? t.line :
                ch == LIGHT ? t.light :
                ch == BODY ? t.body :
                ch == FAR_CH ? t.back :
                t.bg
            );

            auto rect = CCLayerColor::create(
                ccc4(col.r, col.g, col.b, 255),
                w,
                h
            );

            if (!rect)
                return;

            rect->ignoreAnchorPointForPosition(false);
            rect->setAnchorPoint({.5f, .5f});
            rect->setPosition(c);
            rect->setRotation(rot);

            m_fields->drawing->addChild(rect, order);
            return;
        }

        if (!m_editorLayer)
            return;

        auto obj = m_editorLayer->createObject(
            SQUARE,
            c,
            true
        );

        if (!obj)
            return;

        obj->updateCustomScaleX(w / 30.f);
        obj->updateCustomScaleY(h / 30.f);

        obj->setRotation(rot);
        obj->m_isNoTouch = true;
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = z;
        obj->m_zOrder = order;

        if (obj->m_baseColor)
            obj->m_baseColor->m_colorID = ch;

        if (obj->m_detailColor)
            obj->m_detailColor->m_colorID = ch;
    }

    // --------------------------------------------------------
    // SPIKE ART
    // --------------------------------------------------------

    template <class Fn>
    static void spikeArt(int theme, Fn R) {
        auto D = [&](float x, float y, float size, int ch) {
            R(x, y, size, size, ch, 45.f);
        };

        auto line = [&](float x, float y, float w, float h,
                        int ch, float r = 0.f) {
            R(x, y, w, h, ch, r);
        };

        {
            auto R = line;

            switch (theme) {
                case 0:
                    D(0,-7,6,LIGHT); D(-5,-10,3,LINE);
                    D(5,-10,3,LINE);
                    break;

                case 1:
                    D(0,-6,7,LINE);
                    R(0,-6,15,1,LIGHT,-25);
                    D(0,4,2,LIGHT);
                    break;

                case 2:
                    R(-2,-9,1.5f,9,LINE,30);
                    R(1,-3,1.5f,9,LIGHT,-30);
                    R(-1,3,1.5f,7,LINE,30);
                    break;

                case 3:
                    for (int i = 0; i < 3; i++)
                        R(0,-6,1.2f,11,LIGHT,i*60);
                    break;

                case 4:
                    R(0,-4,1.5f,18,LINE);
                    R(-3,-6,7,1.5f,LINE,35);
                    R(3,-2,6,1.5f,LINE,-35);
                    break;

                case 5:
                    R(0,-10,16,2,LINE);
                    R(0,-6,11,2,LINE);
                    R(0,-2,7,2,LINE);
                    D(0,4,3,LIGHT);
                    break;

                case 6:
                    R(0,-6,1.2f,14,LINE);
                    R(-3,-9,6,1.2f,LINE);
                    D(-6,-9,3,LIGHT);
                    D(0,2,3,LIGHT);
                    break;

                case 7:
                    R(0,-10,18,1,LINE);
                    R(0,-4,11,1,LINE);
                    R(-3,-7,1,6,LINE);
                    R(3,-12,1,4,LINE);
                    R(0,-1,1,6,LINE);
                    break;

                case 8:
                    R(0,-10,17,2.5f,LIGHT);
                    R(0,-4,11,2.5f,LINE);
                    R(0,2,6,2.5f,LIGHT);
                    break;

                case 9:
                    for (int x : {-6,0,6})
                        R(x,-9,7,1.5f,LINE,x==0?-20:20);
                    D(0,-1,3,LIGHT);
                    break;

                case 10:
                    for (int x : {-6,0,6})
                        R(x,-10,2.5f,8,LINE,35);
                    D(0,0,4,LIGHT);
                    break;

                case 11:
                    for (int i = 0; i < 5; i++)
                        D(
                            4*std::cos(i*1.2566f),
                            -6+4*std::sin(i*1.2566f),
                            3,
                            LINE
                        );
                    D(0,-6,2.5f,LIGHT);
                    break;

                case 12:
                    D(0,-7,6,LIGHT);
                    for (int i = 0; i < 4; i++)
                        R(0,-7,1,13,LINE,i*45+22);
                    break;

                case 13:
                    D(-4,-9,5,LINE);
                    D(3,-6,3.5f,LIGHT);
                    D(0,2,2.5f,LINE);
                    break;

                case 14:
                    D(0,-7,8,LINE);
                    R(0,-7,12,2,LINE);
                    R(0,-7,2,12,LINE);
                    D(0,-7,3.5f,BODY);
                    break;

                case 15:
                    D(0,-6,9,LINE);
                    D(0,-6,6,BODY);
                    D(0,-6,2.5f,LIGHT);
                    break;

                case 16:
                    R(-3,-6,1.5f,14,LINE,-22);
                    R(3,-6,1.5f,14,LIGHT,22);
                    break;

                case 17:
                    R(0,6,6,2,LIGHT);
                    D(0,8,5,LIGHT);
                    D(-4,-9,2.5f,LINE);
                    D(4,-6,2,LINE);
                    break;

                case 18:
                    R(-3,-6,1.5f,13,LINE,25);
                    R(2,-6,1.5f,13,LINE,25);
                    D(0,5,3,LIGHT);
                    break;

                case 19:
                    R(0,-8,2,11,LINE);
                    R(-3,-5,7,1.5f,LINE,40);
                    R(3,-9,7,1.5f,LINE,-40);
                    break;

                case 20:
                    R(0,-4,1.5f,17,LINE);
                    R(0,-4,9,1.5f,LINE);
                    D(0,5,3,LIGHT);
                    break;

                case 21:
                    for (int y = -11; y <= 1; y += 4)
                        R((y%8)?2:-2,y,1.5f,2.5f,LIGHT);
                    R(5,-10,1.5f,3,LINE);
                    R(-6,-10,1.5f,3,LINE);
                    break;

                case 22:
                    R(0,-11,20,3,LIGHT);
                    R(0,-6,13,2,LINE);
                    R(0,-2,9,1,LINE);
                    break;

                case 23:
                    R(0,-5,2.5f,14,LINE);
                    R(0,-2,9,2.5f,LINE);
                    break;

                case 24:
                    D(-4,-9,6,LIGHT);
                    D(4,-9,6,LIGHT);
                    D(0,-6,8,LIGHT);
                    break;

                case 25:
                    for (int i = 0; i < 3; i++)
                        R(0,-7,8,4.6f,LINE,i*60);
                    D(0,-7,3,BODY);
                    break;

                case 26:
                    for (int x : {-4,4})
                        R(x,-10,4,4,LIGHT);
                    R(0,-6,4,4,LINE);
                    R(0,2,4,4,LIGHT);
                    break;

                case 27:
                    R(-2,-5,.8f,18,LINE,30);
                    R(3,-8,.8f,11,LINE,-40);
                    R(0,-12,18,2,LIGHT);
                    break;

                case 28:
                    R(2,0,2.5f,9,LINE,35);
                    R(0,-4,8,2,LINE,10);
                    R(-2,-9,2.5f,9,LIGHT,35);
                    break;

                case 29:
                    R(0,-10,13,3,LINE);
                    for (int x : {-5,0,5})
                        R(x,-6,2.5f,6,LINE);
                    D(0,0,3,LIGHT);
                    break;

                case 30:
                    R(0,-6,1,17,LIGHT);
                    R(0,-10,17,1,LINE);
                    R(0,-4,10,1,LINE);
                    break;

                case 31:
                    for (int y : {-9,-2,5})
                        D(0,y,3.5f,LIGHT);
                    break;

                case 32:
                    R(-3,-8,9,1.5f,LINE,30);
                    R(2,-3,8,1.5f,LIGHT,30);
                    R(0,2,5,1.5f,LINE,30);
                    break;

                case 33:
                    D(0,-8,7,LINE);
                    D(0,0,4,LIGHT);
                    R(0,-6,1,16,LINE);
                    break;

                case 34:
                    D(0,-6,10,LINE);
                    D(0,-6,7,BODY);
                    R(0,-6,1,11,LIGHT);
                    break;

                case 35:
                    R(-2,-6,2,15,LINE,18);
                    R(4,-9,1.5f,8,LINE,-30);
                    D(0,4,3,LIGHT);
                    break;

                case 36:
                    R(0,-7,2,12,LINE);
                    R(-3,-6,7,1.5f,LINE,40);
                    R(3,-6,7,1.5f,LINE,-40);
                    D(0,3,3,LIGHT);
                    break;

                case 37:
                    D(-5,-10,4,LINE);
                    D(5,-10,4,LINE);
                    D(0,-4,5,LIGHT);
                    D(0,4,3,LINE);
                    break;

                case 38:
                    R(-3,-9,2,8,LINE,40);
                    R(2,-4,2,9,LINE,-25);
                    R(-1,3,1.5f,7,LIGHT,30);
                    break;

                case 39:
                    R(-5,-9,3,8,LINE);
                    R(0,-6,3,14,LINE);
                    R(5,-9,3,8,LINE);
                    D(0,4,3,LIGHT);
                    break;

                case 40:
                    D(-4,-8,5,LIGHT);
                    D(4,-8,5,LIGHT);
                    R(0,-3,12,2,LIGHT,30);
                    R(0,3,12,2,LIGHT,-30);
                    D(0,7,3,BODY);
                    break;

                case 41:
                    D(0,-7,8,LIGHT);
                    D(0,-7,5,BODY);
                    D(0,-7,2,LINE);
                    D(0,3,3,LIGHT);
                    break;

                case 42:
                    // SLAUGHTERHOUSE: layered serrated blade crest.
                    R(0,-7,18,2.4f,LINE);
                    R(-6,-5,2,10,LIGHT,-28);
                    R(0,-5,2,13,LINE);
                    R(6,-5,2,10,LIGHT,28);
                    R(0,1,13,1.4f,LIGHT);
                    D(-7,-11,3,LINE); D(7,-11,3,LINE);
                    D(0,7,4,LIGHT);
                    break;
            }
        }
    }

    // --------------------------------------------------------
    // OBJECT DECORATION HELPERS
    // --------------------------------------------------------

    GameObject* item(
        int id,
        CCPoint p,
        float target,
        int side
    ) {
        if (m_fields->drawing || !m_editorLayer)
            return nullptr;

        auto obj = m_editorLayer->createObject(
            id,
            p,
            true
        );

        if (!obj)
            return nullptr;

        auto size = obj->getContentSize();

        float k = std::min(
            1.f,
            target / std::max(
                1.f,
                std::max(size.width, size.height)
            )
        );

        obj->updateCustomScaleX(k);
        obj->updateCustomScaleY(k);

        if (side) {
            this->moveObject(
                obj,
                {0, side * (15.f + size.height * k / 2.f)}
            );
        }

        if (side < 0 && (id == 179 || id == 123))
            obj->setRotation(180);

        obj->m_isNoTouch = true;
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = side ? ZLayer::B1 : ZLayer::T1;
        obj->m_zOrder = 5;

        if (obj->m_baseColor)
            obj->m_baseColor->m_colorID = LINE;

        if (obj->m_detailColor)
            obj->m_detailColor->m_colorID = LIGHT;

        return obj;
    }

    void drawClassic(
        int s,
        CCPoint p,
        unsigned h,
        bool U,
        bool D
    ) {
        auto const& set = SETS[s];

        put(
            p,
            30,
            30,
            BODY,
            ZLayer::T1,
            1
        );

        item(
            set.face,
            p,
            h % 3 ? 28.f : 20.f,
            0
        );

        if (D && h % 3 == 0)
            item(set.hang, p, 30, -1);

        (void)U;
    }

    // --------------------------------------------------------
    // DECORATION PATTERNS
    // --------------------------------------------------------

    void edge(
        CCPoint p,
        float width,
        float height,
        int channel,
        float rotation = 0.f
    ) {
        put(
            p,
            width,
            height,
            channel,
            ZLayer::T1,
            3,
            rotation
        );
    }

    void ornament(
        CCPoint p,
        unsigned h,
        float scale = 1.f
    ) {
        auto diamond = [&](float x, float y, float size, int channel) {
            put(
                {p.x + x * scale, p.y + y * scale},
                size * scale,
                size * scale,
                channel,
                ZLayer::T1,
                4,
                45.f
            );
        };

        if (h % 4 == 0) {
            diamond(-9, 8, 4, LIGHT);
            diamond(9, -8, 4, LINE);
        }
        else if (h % 4 == 1) {
            put(
                {p.x, p.y + 9 * scale},
                12 * scale,
                1.5f * scale,
                LINE,
                ZLayer::T1,
                4
            );
        }
        else if (h % 4 == 2) {
            diamond(0, 0, 5, LIGHT);
        }
        else {
            put(
                {p.x - 8 * scale, p.y},
                2 * scale,
                9 * scale,
                LIGHT,
                ZLayer::T1,
                4
            );

            put(
                {p.x + 8 * scale, p.y},
                2 * scale,
                9 * scale,
                LINE,
                ZLayer::T1,
                4
            );
        }
    }

    void depth(
        CCPoint p,
        bool down,
        bool right
    ) {
        if (down) {
            put(
                {p.x, p.y - 16},
                26,
                2,
                FAR_CH,
                ZLayer::B2,
                0
            );

            put(
                {p.x, p.y - 18},
                22,
                1,
                BG_CH,
                ZLayer::B2,
                0
            );
        }

        if (right) {
            put(
                {p.x + 16, p.y},
                2,
                26,
                FAR_CH,
                ZLayer::B2,
                0
            );
        }
    }

    // --------------------------------------------------------
    // SMART GLOW
    // --------------------------------------------------------

    void smartGlow(
        CCPoint p,
        bool up,
        bool down,
        bool left,
        bool right,
        unsigned h
    ) {
        auto band = [&](
            CCPoint at,
            float width,
            float height,
            int channel,
            int order
        ) {
            put(
                at,
                width,
                height,
                channel,
                ZLayer::B2,
                order
            );
        };

        // Outer colored rim is drawn only on exposed sides.
        if (up)
            band({p.x, p.y + 16.6f}, 30.f, 3.2f, FAR_CH, -2);
        if (down)
            band({p.x, p.y - 16.6f}, 30.f, 3.2f, FAR_CH, -2);
        if (left)
            band({p.x - 16.6f, p.y}, 3.2f, 30.f, FAR_CH, -2);
        if (right)
            band({p.x + 16.6f, p.y}, 3.2f, 30.f, FAR_CH, -2);

        // A short highlight gives the halo a brighter, layered edge.
        switch (h % 4) {
            case 0:
                if (up)
                    band({p.x, p.y + 18.5f}, 18.f, 1.f, LIGHT, -1);
                else if (down)
                    band({p.x, p.y - 18.5f}, 18.f, 1.f, LIGHT, -1);
                break;
            case 1:
                if (right)
                    band({p.x + 18.5f, p.y}, 1.f, 18.f, LIGHT, -1);
                else if (left)
                    band({p.x - 18.5f, p.y}, 1.f, 18.f, LIGHT, -1);
                break;
            case 2:
                if (down)
                    band({p.x, p.y - 18.5f}, 18.f, 1.f, LIGHT, -1);
                else if (up)
                    band({p.x, p.y + 18.5f}, 18.f, 1.f, LIGHT, -1);
                break;
            default:
                if (left)
                    band({p.x - 18.5f, p.y}, 1.f, 18.f, LIGHT, -1);
                else if (right)
                    band({p.x + 18.5f, p.y}, 1.f, 18.f, LIGHT, -1);
                break;
        }
    }

    void detail(
        int s,
        CCPoint p,
        unsigned h,
        bool up,
        bool down,
        bool left,
        bool right,
        bool glow,
        int amount
    ) {
        float a = std::min(
            1.f,
            std::max(.25f, amount / 6.f)
        );

        auto line = [&](float x, float y,
                        float w, float height,
                        int channel,
                        float rotation = 0.f) {
            put(
                {p.x + x, p.y + y},
                w * a,
                height * a,
                channel,
                ZLayer::T1,
                5,
                rotation
            );
        };

        switch (s % 43) {
            case 0:
                line(-8, 0, 8, 1.5f, LIGHT);
                line(8, 0, 8, 1.5f, LINE);
                break;

            case 1:
                line(0, 0, 15, 1.5f, LIGHT, 45);
                line(0, 0, 15, 1.5f, LINE, -45);
                break;

            case 2:
                line(-7, 5, 5, 2, LIGHT);
                line(7, -5, 5, 2, LINE);
                break;

            case 3:
                line(0, 0, 18, 1.5f, LIGHT);
                line(0, 0, 1.5f, 18, LINE);
                break;

            case 4:
                line(-6, -6, 8, 1.5f, LINE, 45);
                line(6, 6, 8, 1.5f, LIGHT, 45);
                break;

            case 42:
                // Additional micro-detail for the new theme only.
                line(-9, 8, 7, 1.4f, LIGHT, -32);
                line(9, -8, 7, 1.4f, LINE, -32);
                line(-8, -8, 4, 1.2f, LINE, 45);
                line(8, 8, 4, 1.2f, LIGHT, 45);
                break;

            default:
                if (h % 2 == 0) {
                    line(-7, 0, 7, 1.5f, LIGHT);
                    line(7, 0, 7, 1.5f, LINE);
                }
                else {
                    line(0, -7, 1.5f, 7, LIGHT);
                    line(0, 7, 1.5f, 7, LINE);
                }
                break;
        }

        if (up)
            line(0, 13, 12, 1.2f, LIGHT);

        if (down)
            line(0, -13, 12, 1.2f, LINE);

        if (left)
            line(-13, 0, 1.2f, 12, FAR_CH);

        if (right)
            line(13, 0, 1.2f, 12, FAR_CH);

        if (glow)
            line(0, 0, 20, 1, LIGHT);
    }

    void drawStyle(
        int s,
        CCPoint p,
        unsigned h,
        bool up,
        bool down,
        bool left,
        bool right
    ) {
        auto const& t = THEMES[s];

        auto line = [&](float x, float y,
                        float w, float height,
                        int channel,
                        float rotation = 0.f) {
            put(
                {p.x + x, p.y + y},
                w,
                height,
                channel,
                ZLayer::T1,
                3,
                rotation
            );
        };

        int variant = m_fields->style % 6;

        switch (s) {
            case 0:
                line(0, 0, 20, 2, LINE);
                line(0, 0, 2, 20, LIGHT);
                line(-7, 7, 5, 2, LIGHT, 45);
                line(7, -7, 5, 2, LINE, 45);
                break;

            case 1:
                line(0, 0, 24, 1.5f, LIGHT);
                line(0, 0, 1.5f, 24, LINE);
                line(-7, -7, 5, 1.5f, LIGHT, 45);
                line(7, 7, 5, 1.5f, LINE, 45);
                break;

            case 2:
                line(0, 9, 20, 2, LIGHT);
                line(0, -9, 20, 2, LINE);
                line(-9, 0, 2, 18, LINE);
                line(9, 0, 2, 18, LIGHT);
                break;

            case 3:
                line(0, 0, 25, 1.5f, LIGHT, 45);
                line(0, 0, 25, 1.5f, LINE, -45);
                break;

            case 4:
                line(-7, 0, 8, 2, LINE);
                line(7, 0, 8, 2, LIGHT);
                line(0, -7, 2, 8, FAR_CH);
                line(0, 7, 2, 8, FAR_CH);
                break;

            case 5:
                line(0, 0, 24, 2, LIGHT);
                line(0, 0, 2, 24, LINE);
                line(0, 0, 12, 1, FAR_CH, 45);
                break;

            case 42: {
                // SLAUGHTERHOUSE signature: layered industrial frame,
                // inset plates, segmented warning bars and blade geometry.
                // All geometry is exclusive to this new theme.
                line(0, 13, 27, 2.8f, LINE);
                line(0, -13, 27, 2.8f, LINE);
                line(-13, 0, 2.8f, 27, LINE);
                line(13, 0, 2.8f, 27, LINE);

                line(0, 9, 21, 1.2f, LIGHT);
                line(0, -9, 21, 1.2f, LIGHT);
                line(-9, 0, 1.2f, 18, LIGHT);
                line(9, 0, 1.2f, 18, LIGHT);

                // Broken corner braces and rivet plates.
                for (int sign : {-1, 1}) {
                    line(sign * 8, sign * 11, 7, 1.8f, LIGHT, sign * 35.f);
                    line(sign * 11, sign * 8, 1.8f, 7, LINE, sign * 35.f);
                    line(sign * 10, sign * 10, 3.2f, 3.2f, LIGHT, 45);
                    line(sign * 6, -sign * 6, 2.2f, 2.2f, LINE, 45);
                }

                // Central layered hazard plate.
                line(0, 0, 17, 17, BODY, 45);
                line(0, 0, 12, 12, LINE, 45);
                line(0, 0, 7, 7, LIGHT, 45);
                line(0, 0, 2.4f, 2.4f, BODY, 45);

                // Parallel slash cuts with alternating highlights.
                line(-5, 1, 15, 1.8f, LIGHT, 38);
                line(5, -1, 15, 1.8f, LINE, 38);
                line(-4, -5, 10, 1.1f, FAR_CH, 38);
                line(4, 5, 10, 1.1f, LIGHT, 38);

                // Fine segmented warning marks on the frame.
                for (int i = -1; i <= 1; ++i) {
                    line(i * 6.f, 15.8f, 3.2f, 1.2f, LIGHT);
                    line(i * 6.f, -15.8f, 3.2f, 1.2f, LINE);
                    line(-15.8f, i * 6.f, 1.2f, 3.2f, LINE);
                    line(15.8f, i * 6.f, 1.2f, 3.2f, LIGHT);
                }

                // Exposed edges receive additional blade-like fins.
                if (up) {
                    line(-7, 18, 8, 1.8f, LIGHT, -24);
                    line(7, 18, 8, 1.8f, LINE, 24);
                }
                if (down) {
                    line(-7, -18, 8, 1.8f, LINE, 24);
                    line(7, -18, 8, 1.8f, LIGHT, -24);
                }
                if (left) {
                    line(-18, -7, 1.8f, 8, LINE, 24);
                    line(-18, 7, 1.8f, 8, LIGHT, -24);
                }
                if (right) {
                    line(18, -7, 1.8f, 8, LIGHT, -24);
                    line(18, 7, 1.8f, 8, LINE, 24);
                }

                // Variant-specific density: preserve the six existing modes.
                if (variant == 1 || variant == 2 || variant == 3) {
                    for (int i = -1; i <= 1; ++i) {
                        line(i * 5.f, -3, 5, 1.1f, LIGHT, 90);
                        line(i * 5.f, 3, 5, 1.1f, LINE, 90);
                    }
                    line(0, 0, 23, 1.f, FAR_CH, -45);
                }
                if (variant == 2 || variant == 3) {
                    for (int i = 0; i < 8; ++i) {
                        float a = i * 0.785398163f;
                        line(std::cos(a) * 8.f, std::sin(a) * 8.f,
                             2.4f, 2.4f, i % 2 ? LINE : LIGHT, 45);
                    }
                }
                if (variant == 3) {
                    line(0, 0, 25, 1.1f, LIGHT, 45);
                    line(0, 0, 25, 1.1f, LINE, -45);
                }
                if (variant == 4) {
                    line(0, 0, 20, 1.5f, FAR_CH, 45);
                    line(0, 0, 20, 1.5f, FAR_CH, -45);
                }
                if (variant == 5) {
                    line(0, 0, 26, 1.5f, LIGHT, 45);
                    line(0, 0, 26, 1.5f, LINE, -45);
                    line(0, 0, 14, 1.2f, BODY);
                }
                break;
            }

            default:
                line(0, 0, 20, 2, LINE);
                break;
        }

        if (variant == 1 || variant == 2) {
            if (up)
                line(0, 12, 18, 2, LIGHT);

            if (down)
                line(0, -12, 18, 2, LINE);

            if (left)
                line(-12, 0, 2, 18, LIGHT);

            if (right)
                line(12, 0, 2, 18, LINE);
        }

        if (variant == 2 || variant == 3)
            ornament(p, h, .75f);

        if (variant == 3) {
            line(0, 0, 26, 1, LIGHT);
            line(0, 0, 1, 26, LIGHT);
        }

        if (variant == 4) {
            line(0, 0, 18, 1.5f, FAR_CH);
            line(0, 0, 1.5f, 18, FAR_CH);
        }

        if (variant == 5) {
            line(0, 0, 18, 2, LIGHT, 45);
            line(0, 0, 18, 2, LINE, -45);
        }

        if (h % 5 == 0 && variant != 0) {
            line(-8, 8, 4, 2, LIGHT, 45);
            line(8, -8, 4, 2, LINE, 45);
        }
    }

    // --------------------------------------------------------
    // OTHER OBJECTS
    // --------------------------------------------------------

    bool isSpeed(GameObject* obj) {
        if (!obj)
            return false;

        switch (obj->m_objectID) {
            case 200:
            case 201:
            case 202:
            case 203:
            case 1334:
                return true;

            default:
                return false;
        }
    }

    void other(GameObject* obj) {
        if (!obj || !m_editorLayer)
            return;

        CCPoint p = obj->getPosition();

        unsigned h = hashCell(
            (int)std::lround(p.x / 30.f),
            (int)std::lround(p.y / 30.f)
        );

        int id = obj->m_objectID;

        if (id == 8 || id == 39 || id == 103 || id == 392) {
            auto line = [&](float x, float y,
                            float w, float height,
                            int channel,
                            float rotation = 0.f) {
                put(
                    {p.x + x, p.y + y},
                    w,
                    height,
                    channel,
                    ZLayer::T1,
                    4,
                    rotation
                );
            };

            line(0, 0, 22, 1.5f, LIGHT);
            line(-7, -5, 8, 1.5f, LINE, 35);
            line(7, 5, 8, 1.5f, LINE, -35);
            return;
        }

        if (obj->m_objectType == GameObjectType::Modifier) {
            if (isSpeed(obj)) {
                put(
                    p,
                    18,
                    2,
                    LIGHT,
                    ZLayer::T1,
                    4
                );
            }
            return;
        }

        if (h % 2 == 0) {
            put(
                p,
                12,
                1.5f,
                LIGHT,
                ZLayer::T1,
                3
            );
        }
    }

    // --------------------------------------------------------
    // EDGE / LAYER HELPERS
    // --------------------------------------------------------

    void syncLayerVisibility() {
        if (!m_editorLayer || !m_editorLayer->m_objects)
            return;

        for (auto obj : CCArrayExt<GameObject*>(
            m_editorLayer->m_objects
        )) {
            if (!obj || obj->m_editorLayer != DECO_LAYER)
                continue;

            obj->setVisible(true);
        }
    }

    // --------------------------------------------------------
    // APPLY DECORATION
    // --------------------------------------------------------

    void onApply(CCObject*) {
        if (!m_editorLayer)
            return;

        if (m_editorLayer->m_currentLayer == 0) {
            FLAlertLayer::create(
                "Free Deco",
                "Switch to a layer other than 0.",
                "OK"
            )->show();

            return;
        }

        std::vector<GameObject*> blocks;

        std::set<Cell> picked;
        std::set<Cell> solid;
        std::set<Cell> used;

        auto consider = [&](GameObject* o) {
            if (!o ||
                o->m_editorLayer == DECO_LAYER ||
                (
                    o->m_objectType == GameObjectType::Modifier &&
                    !isSpeed(o)
                ))
                return;

            if (o->m_objectType == GameObjectType::Solid) {
                if (
                    o->m_isNoTouch ||
                    !picked.insert(
                        cellOf(o->getPosition())
                    ).second
                )
                    return;
            }

            blocks.push_back(o);
        };

        if (m_selectedObject) {
            consider(m_selectedObject);
        }
        else if (m_selectedObjects) {
            for (auto o : CCArrayExt<GameObject*>(
                m_selectedObjects
            )) {
                consider(o);
            }
        }

        if (blocks.empty()) {
            FLAlertLayer::create(
                "Free Deco",
                "Select some objects first.",
                "OK"
            )->show();

            return;
        }

        for (auto o : CCArrayExt<GameObject*>(
            m_editorLayer->m_objects
        )) {
            if (!o || o->m_editorLayer == DECO_LAYER)
                continue;

            used.insert(cellOf(o->getPosition()));

            if (o->m_objectType == GameObjectType::Solid) {
                solid.insert(cellOf(o->getPosition()));
            }
        }

        int s = themeIndex();

        int kind = std::min(
            m_fields->style % 6,
            3
        );

        bool modern = kind > 0;

        if (s == 41) {
            int v = m_fields->style % 6;

            kind =
                v == 0 ? 2 :
                v == 3 ? 3 :
                1;
        }

        auto const& t = THEMES[s];

        setChannel(LINE, t.line);
        setChannel(LIGHT, t.light);
        setChannel(BODY, t.body);
        setChannel(FAR_CH, t.back);
        setChannel(BG_CH, t.bg);

        Cell lo = cellOf(blocks.front()->getPosition());
        Cell hi = lo;

        for (auto block : blocks) {
            if (!block)
                continue;

            auto p = block->getPosition();

            auto [x, y] = cellOf(p);

            lo = {
                std::min(lo.first, x),
                std::min(lo.second, y)
            };

            hi = {
                std::max(hi.first, x),
                std::max(hi.second, y)
            };

            if (block->m_objectType != GameObjectType::Solid) {
                other(block);
                continue;
            }

            unsigned h = hashCell(x, y);

            auto open = [&](int dx, int dy) {
                return !solid.count({x + dx, y + dy});
            };

            if (m_fields->smartGlow) {
                smartGlow(
                    p,
                    open(0, 1),
                    open(0, -1),
                    open(-1, 0),
                    open(1, 0),
                    h
                );
            }

            if (s != 41) {
                depth(
                    p,
                    open(0, -1),
                    open(1, 0)
                );
            }

            if (modern || s >= 41) {
                put(
                    p,
                    30,
                    30,
                    BODY,
                    ZLayer::T1,
                    1
                );

                drawStyle(
                    s,
                    p,
                    h,
                    open(0, 1),
                    open(0, -1),
                    open(-1, 0),
                    open(1, 0)
                );
            }
            else {
                drawClassic(
                    s,
                    p,
                    h,
                    open(0, 1),
                    open(0, -1)
                );

                detail(
                    s,
                    p,
                    h,
                    open(0, 1),
                    open(0, -1),
                    open(-1, 0),
                    open(1, 0),
                    false,
                    6
                );
            }

            // Detailed and Glow real objects.
            if (kind >= 2) {
                if (h % 3 == 0) {
                    item(
                        SETS[s].face,
                        p,
                        16,
                        0
                    );
                }

                if (open(0, -1) && h % 3 == 1) {
                    item(
                        SETS[s].hang,
                        p,
                        30,
                        -1
                    );
                }
            }

            // Hanging chains.
            if (
                modern &&
                (s == 7 || s == 20 || s == 23) &&
                open(0, -1) &&
                h % 4 == 1
            ) {
                int len = 2 + h % 3;

                for (int i = 0; i < len; i++) {
                    put(
                        {p.x, p.y - 20 - i * 9.f},
                        5,
                        5,
                        FAR_CH,
                        ZLayer::B2,
                        1,
                        45
                    );
                }

                put(
                    {p.x, p.y - 22 - len * 9.f},
                    7,
                    7,
                    LIGHT,
                    ZLayer::B2,
                    2,
                    45
                );
            }
        }

        syncLayerVisibility();
    }
};
