#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>
#include <vector>

using namespace geode::prelude;

struct Theme {
    char const* name;
    ccColor3B line, light, body, back, bg;
};

static Theme const THEMES[42] = {
    {"Amethyst",{215,180,255},{255,255,255},{75,45,105},{85,60,115},{35,22,48}},
    {"Cosmic",{143,168,255},{255,233,255},{20,16,58},{59,42,122},{5,3,26}},
    {"Lava",{255,106,0},{255,224,102},{42,10,5},{107,26,8},{28,5,2}},
    {"Ice",{200,244,255},{255,255,255},{63,127,192},{90,154,208},{29,63,110}},
    {"Jungle",{95,208,74},{216,255,106},{31,61,24},{46,90,40},{12,32,16}},
    {"Temple",{224,184,96},{255,240,176},{107,74,34},{122,90,48},{42,28,10}},
    {"Circuit",{0,224,138},{176,255,216},{6,42,34},{13,74,58},{2,21,18}},
    {"Castle",{192,198,208},{255,211,106},{74,79,92},{88,94,112},{32,36,46}},
    {"Candy",{255,122,192},{184,255,240},{208,80,143},{185,104,156},{106,42,88}},
    {"Ocean",{63,208,255},{192,255,240},{10,58,106},{18,89,138},{4,32,60}},
    {"Industrial",{255,196,0},{255,255,255},{58,58,58},{85,85,85},{30,30,30}},
    {"Sakura",{255,176,208},{255,255,255},{106,48,80},{138,74,106},{46,20,36}},
    {"Desert",{240,200,120},{255,244,204},{168,116,58},{184,138,80},{90,58,24}},
    {"Toxic",{170,255,0},{240,255,144},{36,56,0},{58,90,8},{16,26,0}},
    {"Steampunk",{201,138,75},{255,224,160},{61,38,20},{92,60,32},{28,16,8}},
    {"Void",{106,76,255},{224,216,255},{5,2,12},{28,16,56},{0,0,0}},
    {"Neon",{0,255,255},{255,0,204},{10,10,32},{32,48,106},{4,4,26}},
    {"Snow",{255,255,255},{191,232,255},{143,180,216},{122,160,200},{58,90,128}},
    {"Blood",{255,32,56},{255,154,154},{58,0,8},{96,10,24},{22,0,4}},
    {"Forest",{143,224,112},{255,240,154},{58,40,20},{28,74,36},{10,36,18}},
    {"Gothic",{184,168,200},{255,64,112},{22,18,30},{48,40,64},{10,8,16}},
    {"Matrix",{0,255,65},{176,255,176},{0,24,0},{0,64,16},{0,8,0}},
    {"Sunset",{255,208,96},{255,240,192},{176,64,90},{138,58,112},{58,24,72}},
    {"Crypt",{154,176,154},{208,255,128},{42,50,44},{56,68,58},{16,22,15}},
    {"Clouds",{255,255,255},{255,246,192},{156,200,240},{192,224,255},{90,144,208}},
    {"Honey",{255,194,26},{255,243,160},{168,100,0},{184,122,16},{74,42,0}},
    {"Retro",{255,79,216},{255,230,0},{42,16,96},{64,32,138},{18,8,48}},
    {"Marble",{244,244,244},{212,175,55},{184,188,196},{138,142,152},{58,60,68}},
    {"Thunder",{255,240,0},{255,255,255},{26,32,56},{48,58,96},{10,14,28}},
    {"Royal",{255,215,0},{255,255,255},{58,10,90},{88,32,122},{26,4,48}},
    {"Cyberpunk",{255,0,170},{0,255,255},{28,8,56},{48,16,96},{8,4,24}},
    {"Autumn",{255,140,40},{255,220,120},{96,40,8},{128,64,16},{42,20,6}},
    {"Emerald",{40,255,140},{180,255,220},{8,64,40},{16,96,60},{4,28,18}},
    {"Obsidian",{220,220,220},{255,255,255},{18,18,22},{40,40,48},{6,6,10}},
    {"Coral",{255,120,110},{255,220,210},{120,40,40},{150,60,56},{50,18,18}},
    {"Mint",{120,255,200},{240,255,250},{30,90,70},{50,130,100},{12,40,30}},
    {"Magma",{255,80,40},{255,200,120},{48,12,8},{90,24,12},{20,6,4}},
    {"Cobalt",{80,160,255},{220,240,255},{12,32,88},{24,56,128},{4,12,40}},
    {"Midnight",{140,140,255},{255,255,255},{8,8,40},{20,20,80},{2,2,14}},
    {"Frost",{200,240,255},{255,255,255},{60,100,140},{90,140,180},{20,50,80}},
    {"Beach",{255,245,200},{255,255,255},{235,195,120},{190,145,85},{65,175,200}},
    {"Tidal Wave",{215,250,255},{70,220,255},{8,24,72},{3,8,32},{14,52,140}}
};

static constexpr int SQUARE = 211;
static constexpr int DECO_LAYER = 999;
static constexpr int LINE = 900;
static constexpr int LIGHT = 901;
static constexpr int BODY = 902;
static constexpr int FAR_CH = 903;
static constexpr int BG_CH = 1000;

using Cell = std::pair<int, int>;

static Cell cellOf(CCPoint p) {
    return {
        (int)std::lround((p.x - 15) / 30),
        (int)std::lround((p.y - 15) / 30)
    };
}

static unsigned hashCell(int x, int y) {
    unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
    return h ^ (h >> 13);
}

class $modify(DecoUI, EditorUI) {
    struct Fields {
        int style = 0;
        bool bg = true;
        bool custom = false;
        int hue = 200;
        int sat = 80;
        int val = 90;

        CCNode* panel = nullptr;
        CCNode* art = nullptr;
        CCNode* drawing = nullptr;
        CCLabelBMFont* label = nullptr;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto win = CCDirector::get()->getWinSize();
        float cx = win.width / 2;
        float cy = win.height / 2;

        auto button = [&](CCMenu* menu, char const* text, CCPoint at,
                          float scale, SEL_MenuHandler fn) {
            auto spr = ButtonSprite::create(text);
            spr->setScale(scale);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, fn);
            btn->setPosition(at);
            menu->addChild(btn);
        };

        auto open = CCMenu::create();
        open->setPosition({0, 0});

        auto box = CCScale9Sprite::create("GJ_button_01.png");
        box->setContentSize({40, 40});

        auto boxText = CCLabelBMFont::create("deco", "bigFont.fnt");
        boxText->setScale(.38f);
        boxText->setPosition({20, 21});
        box->addChild(boxText);

        auto boxBtn = CCMenuItemSpriteExtra::create(
            box, this, menu_selector(DecoUI::onToggle)
        );
        boxBtn->setPosition({95, cy - 10});
        open->addChild(boxBtn);
        this->addChild(open, 100);

        auto panel = CCNode::create();

        auto back = CCLayerColor::create(
            ccc4(20, 14, 40, 235), 320, 245
        );
        back->setPosition({cx - 160, cy - 140});
        panel->addChild(back);

        auto art = CCNode::create();
        art->setPosition({cx - 45, cy + 20});
        panel->addChild(art, 1);

        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setScale(.4f);
        label->setPosition({cx, cy + 88});
        panel->addChild(label, 2);

        auto menu = CCMenu::create();
        menu->setPosition({cx, cy});

        button(menu, "<", {-135, 20}, .7f, menu_selector(DecoUI::onPrev));
        button(menu, ">", {135, 20}, .7f, menu_selector(DecoUI::onNext));
        button(menu, "+5", {-95, -45}, .55f, menu_selector(DecoUI::onNext5));
        button(menu, "+10", {-30, -45}, .55f, menu_selector(DecoUI::onNext10));
        button(menu, "Random", {75, -45}, .55f, menu_selector(DecoUI::onRandom));
        button(menu, "Deco", {-95, -82}, .7f, menu_selector(DecoUI::onApply));
        button(menu, "Clear", {0, -82}, .7f, menu_selector(DecoUI::onClear));
        button(menu, "X", {125, -82}, .7f, menu_selector(DecoUI::onToggle));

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

    void onToggle(CCObject*) {
        m_fields->panel->setVisible(!m_fields->panel->isVisible());
    }

    int themeIndex() {
        return m_fields->style / 6;
    }

    ccColor3B tint(ccColor3B c) {
        int kind = m_fields->style % 6;

        if (kind == 4)
            return ccc3(c.r / 2, c.g / 2, c.b * 3 / 4);

        if (kind == 5)
            return ccc3(255 - c.r, 255 - c.g, 255 - c.b);

        return c;
    }

    void preview() {
        m_fields->art->removeAllChildren();

        int s = themeIndex();
        int mode = m_fields->style % 6;
        auto bg = tint(THEMES[s].bg);

        auto back = CCLayerColor::create(
            ccc4(bg.r, bg.g, bg.b, 255), 150, 90
        );
        back->setPosition({-30, -38});
        m_fields->art->addChild(back);

        m_fields->drawing = m_fields->art;

        for (int x = 0; x < 3; x++) {
            CCPoint p = {x * 30 + 15.f, 0};
            depth(p, true, x == 2);
            drawStyle(s, p, hashCell(x + 2, 3),
                      true, true, x == 0, x == 2, mode);
        }

        m_fields->drawing = nullptr;
    }

    void shift(int d) {
        static char const* KINDS[6] = {
            "Objects", "Modern", "Detailed", "Glow", "Dusk", "Invert"
        };

        int st = (m_fields->style + d % 252 + 252) % 252;
        m_fields->style = st;

        auto text = fmt::format(
            "{}/252 {} {}",
            st + 1,
            THEMES[themeIndex()].name,
            KINDS[st % 6]
        );

        m_fields->label->setString(text.c_str());
        preview();
    }

    void onPrev(CCObject*) { shift(-1); }
    void onNext(CCObject*) { shift(1); }
    void onNext5(CCObject*) { shift(5); }
    void onNext10(CCObject*) { shift(10); }

    void onRandom(CCObject*) {
        shift(1 + std::rand() % 251);
    }

    void setChannel(int id, ccColor3B color) {
        auto action =
            m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);

        action->m_color = tint(color);
        action->m_fromColor = tint(color);
    }

    void onClear(CCObject*) {
        this->deselectAll();

        std::vector<GameObject*> old;

        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o && o->m_editorLayer == DECO_LAYER)
                old.push_back(o);
        }

        for (auto o : old)
            m_editorLayer->removeObject(o, true);
    }

    void put(CCPoint c, float w, float h, int ch,
             ZLayer z, int order, float rot = 0) {
        if (m_fields->drawing) {
            auto const& t = THEMES[themeIndex()];

            ccColor3B col = tint(
                ch == LINE ? t.line :
                ch == LIGHT ? t.light :
                ch == BODY ? t.body :
                ch == FAR_CH ? t.back : t.bg
            );

            auto rect = CCLayerColor::create(
                ccc4(col.r, col.g, col.b, 255), w, h
            );

            rect->ignoreAnchorPointForPosition(false);
            rect->setAnchorPoint({.5f, .5f});
            rect->setPosition(c);
            rect->setRotation(rot);
            m_fields->drawing->addChild(rect, order);
            return;
        }

        auto obj = m_editorLayer->createObject(SQUARE, c, true);
        if (!obj) return;

        obj->updateCustomScaleX(w / 30);
        obj->updateCustomScaleY(h / 30);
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

    // Декор опасных объектов: гладкие контуры вместо шипов.
    void other(GameObject* o) {
        auto p = o->getPosition();
        auto type = o->m_objectType;

        float a = -o->getRotation() * 0.0174533f;
        float flip = o->isFlipY() ? -1.f : 1.f;

        auto at = [&](float x, float y, float w, float h,
                      int ch, float r = 0) {
            y *= flip;

            CCPoint c = {
                p.x + x * std::cos(a) - y * std::sin(a),
                p.y + x * std::sin(a) + y * std::cos(a)
            };

            put(c, w, h, ch, ZLayer::B1,
                ch == LIGHT ? 3 : 2, o->getRotation() + r);
        };

        bool hazard =
            type == GameObjectType::Hazard ||
            type == GameObjectType::AnimatedHazard;

        if (hazard) {
            auto size = o->getContentSize();

            float w = size.width * std::abs(o->getScaleX());
            float h = size.height * std::abs(o->getScaleY());
            float radius = std::max(w, h) * .5f;

            for (int i = 0; i < 16; i++) {
                float ang = i * 6.2831853f / 16.f;
                CCPoint q = {
                    p.x + std::cos(ang) * (radius + 3),
                    p.y + std::sin(ang) * (radius + 3)
                };

                put(q, 2.2f, 2.2f,
                    i % 2 ? FAR_CH : LIGHT,
                    ZLayer::B1, 3, 45);
            }

            for (int ring = 0; ring < 2; ring++) {
                float r = radius - 4.f - ring * 4.f;
                if (r <= 2.f) continue;

                for (int i = 0; i < 12; i++) {
                    float ang = i * 6.2831853f / 12.f;
                    CCPoint q = {
                        p.x + std::cos(ang) * r,
                        p.y + std::sin(ang) * r
                    };

                    put(q, 3.2f, 1.2f,
                        ring ? BODY : LINE,
                        ZLayer::B1, 2,
                        -ang * 57.29578f);
                }
            }

            put(p, 7, 7, BODY, ZLayer::T1, 4, 45);
            put(p, 3, 3, LIGHT, ZLayer::T1, 5, 45);
        }
        else if (type == GameObjectType::Slope) {
            auto size = o->getContentSize();

            float w = size.width * std::abs(o->getScaleX());
            float h = size.height * std::abs(o->getScaleY());
            float fx = o->isFlipX() ? -1.f : 1.f;
            float len = std::hypot(w, h);

            float turn = o->getRotation()
                - std::atan2(h, w) * 57.29578f * fx * flip;

            put(p, len, 2.2f, LINE, ZLayer::T1, 4, turn);
            put(p, len * .72f, .9f, LIGHT, ZLayer::T1, 5, turn);

            for (float k : {-.5f, 0.f, .5f}) {
                at(k * w * fx, k * h, 4, 2,
                   k == 0 ? LIGHT : FAR_CH);
            }
        }
        else if (type == GameObjectType::Decoration) {
            at(0, 0, 8, 8, FAR_CH, 45);
            at(0, 0, 3, 3, LIGHT, 45);
        }
        else {
            auto size = o->getContentSize();

            float w = size.width * std::abs(o->getScaleX());
            float h = size.height * std::abs(o->getScaleY());

            if (h > 55 || isSpeed(o)) {
                for (int i : {-1, 1}) {
                    at(i * (w / 2 + 3), 0,
                       1.2f, h * .6f, LINE);

                    at(0, i * (h / 2 + 4),
                       5, 1.4f, FAR_CH);
                }
            }
            else if (h < 16) {
                at(0, -h / 2 - 3, w + 8, 2, LINE);
                at(0, -h / 2 - 6, w, 2, FAR_CH);

                for (int k : {-1, 0, 1})
                    at(k * 8, h / 2 + 6, 2, 2, LIGHT);
            }
            else {
                float radius = std::max(w, h) / 2 + 5;

                for (int i = 0; i < 12; i++) {
                    float ang = i * 0.5235988f;

                    at(std::cos(ang) * radius,
                       std::sin(ang) * radius,
                       2.5f, 2.5f,
                       i % 3 == 0 ? LIGHT : FAR_CH,
                       45);
                }

                for (int i : {-1, 1}) {
                    at(i * (radius + 6), 0, 6, 1, LINE);
                    at(0, i * (radius + 6), 1, 6, LINE);
                }
            }
        }
    }

    static bool isSpeed(GameObject* o) {
        int id = o->m_objectID;
        return (id >= 200 && id <= 203) || id == 1334;
    }

    void edge(int type, CCPoint p, int nx, int ny) {
        auto at = [&](float along, float in, float len,
                      float thick, int ch, float rot = 0) {
            CCPoint c = {
                p.x + nx * (15 - in) + (ny ? along : 0),
                p.y + ny * (15 - in) + (nx ? along : 0)
            };

            put(c, ny ? len : thick, ny ? thick : len,
                ch, ZLayer::T1, 4, rot);
        };

        switch (type) {
            case 0:
                at(0, 1, 30, 2, LINE);
                at(0, 4.5f, 30, .8f, LIGHT);
                break;
            case 1:
                at(0, 2.5f, 30, 5, LINE);
                at(0, 2.5f, 30, 1.5f, BODY);
                break;
            case 2:
                for (int k : {-10, 0, 10})
                    at(k, 1.5f, 7, 3, LINE);
                at(0, 5, 30, .8f, LINE);
                break;
            case 3:
                for (int k : {-11, 11}) {
                    at(k, 1.5f, 8, 3, LINE);
                    at(k, 6, 2, 2, LIGHT);
                }
                at(0, 1, 14, 1, LINE);
                break;
            case 4:
                for (int k : {-10, 0, 10})
                    at(k, 3, 4.5f, 4.5f,
                       k ? LINE : LIGHT, 45);
                break;
            default:
                at(0, .5f, 30, 1, LINE);
                at(0, 3.5f, 30, 1, LIGHT);
                at(0, 6.5f, 30, 1, LINE);
                break;
        }
    }

    void ornament(int type, CCPoint p) {
        auto at = [&](float x, float y, float w, float h,
                      int ch, float rot = 0) {
            put({p.x + x, p.y + 15 + y},
                w, h, ch, ZLayer::B1,
                ch == LIGHT ? 2 : 1, rot);
        };

        switch (type) {
            case 0:
                for (int i : {-1, 0, 1}) {
                    float size = i ? 7.f : 11.f;
                    at(i * 8, 1, size, size, LINE, 45);
                    at(i * 8, 1, size * .45f, size * .45f, LIGHT, 45);
                }
                break;
            case 1:
                at(0, 10, 2, 20, LINE);
                at(0, 13, 12, 1.5f, LINE);
                at(0, 22, 6, 6, LIGHT, 45);
                break;
            case 2:
                for (int x : {-10, 10}) {
                    at(x, 5, 8, 10, BODY);
                    at(x, 11, 10, 2.5f, LINE);
                    at(x, 5, 2, 5, LIGHT);
                }
                break;
            case 4:
                for (int i : {-1, 1}) {
                    at(i * 7, 7, 4, 16, LINE, i * 20);
                    at(i * 12, 17, 2.5f, 10, LIGHT, i * 40);
                }
                at(0, 6, 9, 9, BODY, 45);
                at(0, 6, 4, 4, LIGHT, 45);
                break;
            case 5:
                at(0, 9, 3, 18, LINE);
                at(5, 18, 12, 3, LINE);
                at(10, 14, 3, 8, LIGHT);
                for (int x : {-9, 9})
                    at(x, 4, 2.5f, 10, LINE, x > 0 ? -30 : 30);
                break;
            default:
                at(-9, 5, 2, 10, LINE);
                at(9, 5, 2, 10, LINE);
                at(-5, 12, 11, 2, LINE, -35);
                at(5, 12, 11, 2, LINE, 35);
                at(0, 8, 5, 5, LIGHT, 45);
                break;
        }
    }

    // Шесть отдельных композиций. Общей рамки для всех стилей нет.
    void drawStyle(int s, CCPoint p, unsigned h,
                   bool U, bool D, bool Lf, bool Rt, int mode) {
        int order = 2;
        int variant = h % 4;

        auto R = [&](float x, float y, float w,
                     float hh, int ch, float rot = 0.f) {
            put({p.x + x, p.y + y},
                w, hh, ch, ZLayer::T1, order++, rot);
        };

        auto dot = [&](float x, float y, float size, int ch) {
            R(x, y, size, size, ch);
        };

        auto diamond = [&](float x, float y, float size, int ch) {
            R(x, y, size, size, ch, 45.f);
        };

        auto sideMarks = [&](int ch) {
            if (U) R(0, 13, 18, 1, ch);
            if (D) R(0, -13, 18, 1, ch);
            if (Lf) R(-13, 0, 1, 18, ch);
            if (Rt) R(13, 0, 1, 18, ch);
        };

        // OBJECTS: центральный эмблемный блок с четырьмя отдельными
        // площадками и вложенным знаком. В игре используется drawClassic.
        if (mode == 0) {
            R(0, 0, 27, 27, BODY);
            R(0, 0, 23, 23, FAR_CH);
            R(0, 0, 19, 19, BODY);

            R(-7, 7, 7, 7, LINE);
            R(7, 7, 7, 7, LINE);
            R(-7, -7, 7, 7, LINE);
            R(7, -7, 7, 7, LINE);

            R(-7, 7, 3, 3, LIGHT);
            R(7, 7, 3, 3, LIGHT);
            R(-7, -7, 3, 3, LIGHT);
            R(7, -7, 3, 3, LIGHT);

            R(0, 0, 13, 13, FAR_CH);
            R(0, 0, 9, 9, LINE);
            R(0, 0, 5, 5, LIGHT);

            R(-11, 0, 1.4f, 15, LIGHT);
            R(11, 0, 1.4f, 15, LIGHT);
            R(0, -11, 15, 1.4f, LIGHT);
            R(0, 11, 15, 1.4f, LIGHT);

            for (int i : {-1, 1}) {
                R(i * 11, i * 11, 3, 3, FAR_CH, 45);
                R(i * 11, -i * 11, 3, 3, LINE, 45);
            }
            sideMarks(LIGHT);
        }

        // MODERN: смещённые панели, широкие полосы и асимметричный узел.
        else if (mode == 1) {
            R(-4, 4, 17, 16, FAR_CH);
            R(-4, 4, 13, 12, BODY);
            R(-4, 4, 9, 2, LINE);
            R(-4, 8, 2, 7, LIGHT);

            R(6, -5, 13, 11, LINE);
            R(6, -5, 9, 7, FAR_CH);
            R(6, -5, 5, 3, BODY);
            R(9, -5, 1.2f, 7, LIGHT);

            R(-1, -1, 8, 2, LIGHT, -35);
            R(1, 2, 8, 2, LINE, -35);
            R(-10, -10, 7, 2, FAR_CH);
            R(9, 9, 7, 2, FAR_CH);

            R(-11, 0, 1.5f, 15, LINE);
            R(11, 0, 1.5f, 15, LINE);
            R(0, 11, 15, 1.5f, LIGHT);
            R(0, -11, 15, 1.5f, LIGHT);

            dot(-10, 10, 3, LIGHT);
            dot(10, -10, 3, LIGHT);
            diamond(0, 0, 5, LINE);
            dot(0, 0, 2, LIGHT);
            sideMarks(FAR_CH);
        }

        // DETAILED: медальон, концентрические кольца, разметка и узлы.
        else if (mode == 2) {
            R(0, 0, 26, 26, BODY);
            R(0, 0, 22, 22, FAR_CH);
            R(0, 0, 19, 19, BODY);

            for (int ring = 0; ring < 3; ring++) {
                float radius = 4.f + ring * 3.2f;
                int count = 16;

                for (int i = 0; i < count; i++) {
                    float a = i * 6.2831853f / count;
                    float x = std::cos(a) * radius;
                    float y = std::sin(a) * radius;

                    R(x, y,
                      ring == 1 ? 2.2f : 1.5f,
                      ring == 1 ? 1.5f : 1.f,
                      ring == 1 ? LIGHT : LINE,
                      -a * 57.29578f);
                }
            }

            for (int x = -8; x <= 8; x += 4)
                R((float)x, 0, .6f, 18, FAR_CH);

            for (int y = -8; y <= 8; y += 4)
                R(0, (float)y, 18, .6f, FAR_CH);

            R(0, 0, 15, 1.3f, LINE);
            R(0, 0, 1.3f, 15, LINE);
            R(0, 0, 10, 10, FAR_CH);
            R(0, 0, 7, 7, BODY);
            diamond(0, 0, 5, LINE);
            diamond(0, 0, 2.5f, LIGHT);

            for (int i = 0; i < 8; i++) {
                float a = i * 0.78539816f;
                float x = std::cos(a) * 11.f;
                float y = std::sin(a) * 11.f;
                dot(x, y, 2.2f, LIGHT);
                dot(x * .82f, y * .82f, 1.2f, FAR_CH);
            }

            for (int x : {-10, 10}) {
                for (int y : {-10, 10}) {
                    diamond((float)x, (float)y, 2.5f, LINE);
                    dot((float)x, (float)y, 1.f, LIGHT);
                }
            }
            sideMarks(LIGHT);
        }

        // GLOW: световой центр и несколько отдельных ореолов.
        else if (mode == 3) {
            R(0, 0, 25, 25, BODY);
            R(0, 0, 21, 21, FAR_CH);
            R(0, 0, 17, 17, BODY);

            for (int ring = 0; ring < 4; ring++) {
                float radius = 3.5f + ring * 2.7f;
                int count = 24;

                for (int i = 0; i < count; i++) {
                    float a = i * 6.2831853f / count;
                    float x = std::cos(a) * radius;
                    float y = std::sin(a) * radius;
                    float len = ring == 1 ? 2.8f : 1.8f;

                    R(x, y, len, ring == 1 ? 1.8f : 1.1f,
                      ring == 0 ? LIGHT :
                      ring == 1 ? LINE :
                      ring == 2 ? LIGHT : FAR_CH,
                      -a * 57.29578f);
                }
            }

            R(0, 0, 12, 12, LINE);
            R(0, 0, 9, 9, BODY);
            R(0, 0, 6, 6, LIGHT);
            R(0, 0, 2.5f, 2.5f, FAR_CH);

            for (int i = 0; i < 8; i++) {
                float a = i * 0.78539816f;
                float radius = 11.f;
                dot(std::cos(a) * radius,
                    std::sin(a) * radius,
                    2.3f, LIGHT);
            }

            for (int i : {-1, 1}) {
                R(i * 12, 0, 3, 1.2f, LINE);
                R(0, i * 12, 1.2f, 3, LINE);
            }
            sideMarks(FAR_CH);
        }

        // DUSK: плавные горизонтальные волны, слои и спокойный горизонт.
        else if (mode == 4) {
            R(0, 0, 28, 28, BODY);

            for (int row = -4; row <= 4; row++) {
                for (int i = -11; i <= 11; i++) {
                    float x = (float)i;
                    float y = row * 2.7f +
                        std::sin(x * .30f + row * .45f) * 2.0f;

                    R(x, y, 2.2f, 1.25f,
                      row % 2 ? FAR_CH : LINE);
                }
            }

            for (int row = -2; row <= 2; row++) {
                float y = row * 4.2f;
                R(0, y, 23, row == 0 ? 1.7f : 1.f,
                  row == 0 ? LIGHT : FAR_CH);
            }

            R(-2, 1, 17, 7, FAR_CH);
            R(-2, 1, 13, 5, BODY);
            R(-2, 1, 9, 2, LINE);
            R(-2, 3, 6, 1, LIGHT);

            R(6, -6, 9, 4, LINE);
            R(6, -6, 6, 2, LIGHT);

            for (int i = -1; i <= 1; i++) {
                dot(i * 8.f, 10.f + (i % 2) * 2.f, 2.f, LIGHT);
                dot(i * 8.f, -10.f, 1.5f, FAR_CH);
            }

            R(-10, 0, 1, 17, LINE);
            R(10, 0, 1, 17, LINE);
            sideMarks(LIGHT);
        }

        // INVERT: четыре зеркальные пластины, пересекающиеся ленты,
        // центральный разделённый знак и ромбические вставки.
        else {
            R(0, 0, 27, 27, LINE);

            R(-6, 6, 12, 12, BODY);
            R(6, 6, 12, 12, FAR_CH);
            R(-6, -6, 12, 12, FAR_CH);
            R(6, -6, 12, 12, BODY);

            R(-6, 6, 8, 8, LIGHT);
            R(6, 6, 8, 8, BODY);
            R(-6, -6, 8, 8, BODY);
            R(6, -6, 8, 8, LIGHT);

            R(0, 0, 24, 2, LINE);
            R(0, 0, 2, 24, LINE);

            R(0, 0, 13, 13, BODY);
            R(0, 0, 9, 9, FAR_CH);
            R(0, 0, 5, 5, LINE);
            R(0, 0, 2, 2, LIGHT);

            diamond(-9, 9, 3, LINE);
            diamond(9, 9, 3, BODY);
            diamond(-9, -9, 3, BODY);
            diamond(9, -9, 3, LINE);

            R(-9, 0, 6, 1.3f, LIGHT);
            R(9, 0, 6, 1.3f, LIGHT);
            R(0, 9, 1.3f, 6, LIGHT);
            R(0, -9, 1.3f, 6, LIGHT);

            dot(-12, 12, 2, LIGHT);
            dot(12, 12, 2, FAR_CH);
            dot(-12, -12, 2, FAR_CH);
            dot(12, -12, 2, LIGHT);
            sideMarks(FAR_CH);
        }

        // Небольшие соединители зависят от открытых соседних сторон.
        // Они не добавляют общую рамку и не унифицируют геометрию стилей.
        if (mode == 0) {
            if (U) R(0, 14, 7, 1.2f, LIGHT);
            if (D) R(0, -14, 7, 1.2f, LIGHT);
            if (Lf) R(-14, 0, 1.2f, 7, LIGHT);
            if (Rt) R(14, 0, 1.2f, 7, LIGHT);
        }
        else if (mode == 1) {
            if (U) R(0, 14, 12, 1.5f, LINE);
            if (D) R(0, -14, 12, 1.5f, FAR_CH);
            if (Lf) R(-14, 0, 1.5f, 12, FAR_CH);
            if (Rt) R(14, 0, 1.5f, 12, LINE);
        }
        else if (mode == 2) {
            if (U) dot(0, 14, 2, LIGHT);
            if (D) dot(0, -14, 2, LIGHT);
            if (Lf) dot(-14, 0, 2, LIGHT);
            if (Rt) dot(14, 0, 2, LIGHT);
        }
        else if (mode == 3) {
            if (U) R(0, 14, 5, 2, LIGHT);
            if (D) R(0, -14, 5, 2, LIGHT);
            if (Lf) R(-14, 0, 2, 5, LIGHT);
            if (Rt) R(14, 0, 2, 5, LIGHT);
        }
        else if (mode == 4) {
            if (U) R(0, 14, 12, 1, FAR_CH);
            if (D) R(0, -14, 12, 1, FAR_CH);
            if (Lf) R(-14, 0, 1, 12, FAR_CH);
            if (Rt) R(14, 0, 1, 12, FAR_CH);
        }
        else {
            if (U) diamond(0, 14, 2, LIGHT);
            if (D) diamond(0, -14, 2, LIGHT);
            if (Lf) diamond(-14, 0, 2, LIGHT);
            if (Rt) diamond(14, 0, 2, LIGHT);
        }

        // Незначительная вариация по координате, без смены композиции.
        if (variant == 1) {
            dot(-4, 0, 1.3f, LIGHT);
            dot(4, 0, 1.3f, LIGHT);
        }
        else if (variant == 2) {
            dot(0, -4, 1.3f, FAR_CH);
            dot(0, 4, 1.3f, FAR_CH);
        }
        else if (variant == 3) {
            dot(-4, -4, 1.3f, LIGHT);
            dot(4, 4, 1.3f, LIGHT);
        }
    }

    struct Set {
        int face, top, hang;
    };

    static constexpr Set SETS[42] = {
        {3086,3088,3086}, {997,3625,1764}, {1869,2865,1853},
        {3624,3088,179}, {1919,407,3135}, {1865,2364,498},
        {412,1697,1753}, {116,3381,41}, {1058,52,60},
        {1856,419,3080}, {817,137,106}, {939,3478,3476},
        {1861,1496,1473}, {1936,1856,1855}, {85,181,498},
        {396,1832,378}, {1170,236,1754}, {658,131,179},
        {1596,123,110}, {1873,908,406}, {2619,152,41},
        {1608,1767,1757}, {1835,936,938}, {2207,2208,2620},
        {223,222,224}, {229,405,1853}, {2416,3482,3423},
        {867,2360,2362}, {1698,1857,1699}, {3624,190,134},
        {1170,1697,1753}, {1873,908,3135}, {3086,3088,1754},
        {396,151,41}, {1856,407,3080}, {3624,3476,3423},
        {1869,2865,1855}, {412,190,134}, {3625,997,1764},
        {176,3088,179}, {151,151,151}, {1856,3088,179}
    };

    GameObject* item(int id, CCPoint p, float target, int side) {
        if (m_fields->drawing)
            return nullptr;

        auto obj = m_editorLayer->createObject(id, p, true);
        if (!obj)
            return nullptr;

        auto size = obj->getContentSize();

        float k = std::min(
            1.f,
            target / std::max(1.f, std::max(size.width, size.height))
        );

        obj->updateCustomScaleX(k);
        obj->updateCustomScaleY(k);

        if (side)
            this->moveObject(obj, {0, side * (15 + size.height * k / 2)});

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

    void drawClassic(int s, CCPoint p, unsigned h, bool U, bool D) {
        auto const& set = SETS[s];

        put(p, 30, 30, BODY, ZLayer::T1, 1);
        item(set.face, p, h % 3 ? 28.f : 20.f, 0);

        if (U && h % 2 == 0)
            item(set.top, p, 30, 1);

        if (D && h % 3 == 0)
            item(set.hang, p, 30, -1);
    }

    void glow(CCPoint p, int nx, int ny, float rotation) {
        auto obj = m_editorLayer->createObject(
            503, {p.x + nx * 22, p.y + ny * 22}, true
        );

        if (!obj)
            return;

        obj->setRotation(rotation);
        obj->m_isNoTouch = true;
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = ZLayer::B1;

        if (obj->m_baseColor)
            obj->m_baseColor->m_colorID = LINE;

        if (obj->m_detailColor)
            obj->m_detailColor->m_colorID = LINE;
    }

    void depth(CCPoint p, bool D, bool Rt) {
        for (int i = 1; i <= 2; i++) {
            int ch = i == 1 ? BODY : FAR_CH;

            if (D) {
                put({p.x + i * 2.5f,
                     p.y - 15 - i * 2.5f + 1.2f},
                    30, 2.6f, ch, ZLayer::B1, 3 - i);
            }

            if (Rt) {
                put({p.x + 15 + i * 2.5f - 1.2f,
                     p.y - i * 2.5f},
                    2.6f, 30, ch, ZLayer::B1, 3 - i);
            }
        }

        if (D && Rt) {
            put({p.x + 17.5f, p.y - 17.5f},
                7.5f, .8f, LINE, ZLayer::B1, 4, 45);
        }
    }

    void syncLayerVisibility() {
        if (!m_editorLayer || !m_editorLayer->m_objects)
            return;

        bool hide = m_editorLayer->m_currentLayer == 0;

        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o && o->m_editorLayer == DECO_LAYER)
                o->setVisible(!hide);
        }
    }

    void onApply(CCObject*) {
        if (m_editorLayer->m_currentLayer == 0) {
            FLAlertLayer::create(
                "Free Deco",
                "Switch to a layer other than 0.",
                "OK"
            )->show();

            return;
        }

        std::vector<GameObject*> blocks;
        std::set<Cell> picked, solid, used;

        blocks.reserve(1000);

        auto consider = [&](GameObject* o) {
            if (!o ||
                o->m_editorLayer == DECO_LAYER ||
                (o->m_objectType == GameObjectType::Modifier && !isSpeed(o))) {
                return;
            }

            if (o->m_objectType == GameObjectType::Solid &&
                (o->m_isNoTouch ||
                 !picked.insert(cellOf(o->getPosition())).second)) {
                return;
            }

            blocks.push_back(o);
        };

        if (m_selectedObject) {
            consider(m_selectedObject);
        }
        else if (m_selectedObjects) {
            for (auto o : CCArrayExt<GameObject*>(m_selectedObjects))
                consider(o);
        }

        if (blocks.empty()) {
            FLAlertLayer::create(
                "Free Deco",
                "Select some objects first.",
                "OK"
            )->show();

            return;
        }

        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (!o || o->m_editorLayer == DECO_LAYER)
                continue;

            if (o->m_objectType == GameObjectType::Solid)
                solid.insert(cellOf(o->getPosition()));
        }

        int s = themeIndex();
        int mode = m_fields->style % 6;

        auto const& t = THEMES[s];

        setChannel(LINE, t.line);
        setChannel(LIGHT, t.light);
        setChannel(BODY, t.body);
        setChannel(FAR_CH, t.back);

        if (m_fields->bg)
            setChannel(BG_CH, t.bg);

        for (auto block : blocks) {
            auto p = block->getPosition();
            auto [x, y] = cellOf(p);

            if (block->m_objectType != GameObjectType::Solid) {
                other(block);
                continue;
            }

            unsigned h = hashCell(x, y);

            auto open = [&](int dx, int dy) {
                return !solid.count({x + dx, y + dy});
            };

            bool up = open(0, 1);
            bool down = open(0, -1);
            bool left = open(-1, 0);
            bool right = open(1, 0);

            depth(p, down, right);

            if (mode == 0) {
                drawClassic(s, p, h, up, down);
            }
            else {
                drawStyle(s, p, h, up, down, left, right, mode);
            }
        }

        // Фоновое заполнение вокруг выбранных блоков отключено.
        syncLayerVisibility();
    }
};
