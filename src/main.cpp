#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <set>
#include <algorithm>
#include <cmath>
using namespace geode::prelude;

struct Theme { char const* name; ccColor3B line, light, body, back, bg; };
static Theme const THEMES[32] = {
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
    {"Acheron-like", {232,220,220}, {255,255,255}, {62,48,52}, {24,17,20}, {82,58,60}},
    {"Snow Deluxe", {245,252,255}, {170,230,255}, {74,108,150}, {36,62,100}, {104,146,190}},
};

static constexpr int SQUARE = 211, DECO_LAYER = 100;
static constexpr int LINE = 900, LIGHT = 901, BODY = 902, FAR_CH = 903, BG_CH = 1000;
using Cell = std::pair<int,int>;
static Cell cellOf(CCPoint p) { return { (int)std::lround((p.x - 15) / 30), (int)std::lround((p.y - 15) / 30) }; }
static unsigned hashCell(int x, int y) {
    unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
    return h ^ (h >> 13);
}

class $modify(DecoUI, EditorUI) {
    struct Fields { int style = 0; bool bg = true; CCNode* panel = nullptr; CCNode* art = nullptr; CCNode* drawing = nullptr; CCLabelBMFont* label = nullptr; };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto win = CCDirector::get()->getWinSize();
        float cx = win.width / 2, cy = win.height / 2;
        auto button = [&](CCMenu* menu, char const* text, CCPoint at, float scale, SEL_MenuHandler fn) {
            auto spr = ButtonSprite::create(text);
            spr->setScale(scale);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, fn);
            btn->setPosition(at);
            menu->addChild(btn);
        };
        auto open = CCMenu::create();
        open->setPosition({0, 0});
        button(open, "Free Deco", {95, cy - 10}, .6f, menu_selector(DecoUI::onToggle));
        this->addChild(open, 100);

        auto panel = CCNode::create();
        auto back = CCLayerColor::create(ccc4(20, 14, 40, 235), 320, 210);
        back->setPosition({cx - 160, cy - 105});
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
        button(menu, "-10", {-100, -45}, .6f, menu_selector(DecoUI::onBack10));
        button(menu, "Random", {0, -45}, .6f, menu_selector(DecoUI::onRandom));
        button(menu, "+10", {100, -45}, .6f, menu_selector(DecoUI::onNext10));
        button(menu, "Deco", {-95, -82}, .7f, menu_selector(DecoUI::onApply));
        button(menu, "Clear", {0, -82}, .7f, menu_selector(DecoUI::onClear));
        button(menu, "BG", {65, -82}, .7f, menu_selector(DecoUI::onBackground));
        button(menu, "X", {125, -82}, .7f, menu_selector(DecoUI::onToggle));
        panel->addChild(menu, 3);
        panel->setVisible(false);
        this->addChild(panel, 200);
        m_fields->panel = panel;
        m_fields->art = art;
        m_fields->label = label;
        shift(0);
        return true;
    }

    void onToggle(CCObject*) { m_fields->panel->setVisible(!m_fields->panel->isVisible()); }
    void onBackground(CCObject*) {
        m_fields->bg = !m_fields->bg;
        FLAlertLayer::create("Free Deco", m_fields->bg ? "Background: ON" : "Background: OFF", "OK")->show();
    }

    int themeIndex() { int st = m_fields->style; return st < 180 ? st / 6 : 30 + st - 180; }

    ccColor3B tint(ccColor3B c) {
        int kind = m_fields->style < 180 ? m_fields->style % 6 : 0;
        if (kind == 4) return ccc3(c.r / 2, c.g / 2, c.b * 3 / 4);
        if (kind == 5) return ccc3(255 - c.r, 255 - c.g, 255 - c.b);
        return c;
    }

    void preview() {
        m_fields->art->removeAllChildren();
        int s = themeIndex();
        auto back = CCLayerColor::create(ccc4(tint(THEMES[s].bg).r, tint(THEMES[s].bg).g, tint(THEMES[s].bg).b, 255), 150, 90);
        back->setPosition({-30, -38});
        m_fields->art->addChild(back);
        m_fields->drawing = m_fields->art;
        for (int x = 0; x < 3; x++) {
            CCPoint p = {x * 30 + 15.f, 0};
            put(p, 30, 30, BODY, ZLayer::T1, 1);
            if (s < 30) depth(p, true, x == 2);
            if (s >= 30) deluxe(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
            else drawStyle(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
        }
        m_fields->drawing = nullptr;
    }

    void shift(int d) {
        static char const* KINDS[6] = {"Objects", "Modern", "Detailed", "Glow", "Dusk", "Invert"};
        int st = (m_fields->style + d % 182 + 182) % 182;
        m_fields->style = st;
        auto text = fmt::format("{}/182 {} {}", st + 1, THEMES[themeIndex()].name, st < 180 ? KINDS[st % 6] : "Deluxe");
        m_fields->label->setString(text.c_str());
        preview();
    }
    void onPrev(CCObject*) { shift(-1); }
    void onNext(CCObject*) { shift(1); }
    void onBack10(CCObject*) { shift(-10); }
    void onNext10(CCObject*) { shift(10); }
    void onRandom(CCObject*) { shift(1 + std::rand() % 181); }

    void setChannel(int id, ccColor3B color) {
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        action->m_color = tint(color);
        action->m_fromColor = tint(color);
    }

    void onClear(CCObject*) {
        this->deselectAll();
        std::vector<GameObject*> old;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects))
            if (o->m_editorLayer == DECO_LAYER) old.push_back(o);
        for (auto o : old) m_editorLayer->removeObject(o, true);
    }

    void put(CCPoint c, float w, float h, int ch, ZLayer z, int order, float rot = 0) {
        if (m_fields->drawing) {
            auto const& t = THEMES[themeIndex()];
            ccColor3B col = tint(ch == LINE ? t.line : ch == LIGHT ? t.light : ch == BODY ? t.body : ch == FAR_CH ? t.back : t.bg);
            auto rect = CCLayerColor::create(ccc4(col.r, col.g, col.b, 255), w, h);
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
        if (obj->m_baseColor) obj->m_baseColor->m_colorID = ch;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = ch;
    }

    template <class Fn> static void spikeArt(int theme, Fn R) {
        auto D = [&](float x, float y, float size, int ch) { R(x, y, size, size, ch, 45.f); };
        auto line = [&](float x, float y, float w, float h, int ch, float r = 0) { R(x, y, w, h, ch, r); };
        {
            auto R = line;
            switch (theme) {
                case 0: D(0,-7,6,LIGHT); D(-5,-10,3,LINE); D(5,-10,3,LINE); break;
                case 1: D(0,-6,7,LINE); R(0,-6,15,1,LIGHT,-25); D(0,4,2,LIGHT); break;
                case 2: R(-2,-9,1.5f,9,LINE,30); R(1,-3,1.5f,9,LIGHT,-30); R(-1,3,1.5f,7,LINE,30); break;
                case 3: for(int i=0;i<3;i++) R(0,-6,1.2f,11,LIGHT,i*60); break;
                case 4: R(0,-4,1.5f,18,LINE); R(-3,-6,7,1.5f,LINE,35); R(3,-2,6,1.5f,LINE,-35); break;
                case 5: R(0,-10,16,2,LINE); R(0,-6,11,2,LINE); R(0,-2,7,2,LINE); D(0,4,3,LIGHT); break;
                case 6: R(0,-6,1.2f,14,LINE); R(-3,-9,6,1.2f,LINE); D(-6,-9,3,LIGHT); D(0,2,3,LIGHT); break;
                case 7: R(0,-10,18,1,LINE); R(0,-4,11,1,LINE); R(-3,-7,1,6,LINE); R(3,-12,1,4,LINE); R(0,-1,1,6,LINE); break;
                case 8: R(0,-10,17,2.5f,LIGHT); R(0,-4,11,2.5f,LINE); R(0,2,6,2.5f,LIGHT); break;
                case 9: for(int x:{-6,0,6}) R(x,-9,7,1.5f,LINE,x==0?-20:20); D(0,-1,3,LIGHT); break;
                case 10: for(int x:{-6,0,6}) R(x,-10,2.5f,8,LINE,35); D(0,0,4,LIGHT); break;
                case 11: for(int i=0;i<5;i++) D(4*std::cos(i*1.2566f),-6+4*std::sin(i*1.2566f),3,LINE); D(0,-6,2.5f,LIGHT); break;
                case 12: D(0,-7,6,LIGHT); for(int i=0;i<4;i++) R(0,-7,1,13,LINE,i*45+22); break;
                case 13: D(-4,-9,5,LINE); D(3,-6,3.5f,LIGHT); D(0,2,2.5f,LINE); break;
                case 14: D(0,-7,8,LINE); R(0,-7,12,2,LINE); R(0,-7,2,12,LINE); D(0,-7,3.5f,BODY); break;
                case 15: D(0,-6,9,LINE); D(0,-6,6,BODY); D(0,-6,2.5f,LIGHT); break;
                case 16: R(-3,-6,1.5f,14,LINE,-22); R(3,-6,1.5f,14,LIGHT,22); break;
                case 17: R(0,6,6,2,LIGHT); D(0,8,5,LIGHT); D(-4,-9,2.5f,LINE); D(4,-6,2,LINE); break;
                case 18: R(-3,-6,1.5f,13,LINE,25); R(2,-6,1.5f,13,LINE,25); D(0,5,3,LIGHT); break;
                case 19: R(0,-8,2,11,LINE); R(-3,-5,7,1.5f,LINE,40); R(3,-9,7,1.5f,LINE,-40); break;
                case 20: R(0,-4,1.5f,17,LINE); R(0,-4,9,1.5f,LINE); D(0,5,3,LIGHT); break;
                case 21: for(int y=-11;y<=1;y+=4) R((y%8)?2:-2,y,1.5f,2.5f,LIGHT); R(5,-10,1.5f,3,LINE); R(-6,-10,1.5f,3,LINE); break;
                case 22: R(0,-11,20,3,LIGHT); R(0,-6,13,2,LINE); R(0,-2,9,1,LINE); break;
                case 23: R(0,-5,2.5f,14,LINE); R(0,-2,9,2.5f,LINE); break;
                case 24: D(-4,-9,6,LIGHT); D(4,-9,6,LIGHT); D(0,-6,8,LIGHT); break;
                case 25: for(int i=0;i<3;i++) R(0,-7,8,4.6f,LINE,i*60); D(0,-7,3,BODY); break;
                case 26: for(int x:{-4,4}) R(x,-10,4,4,LIGHT); R(0,-6,4,4,LINE); R(0,2,4,4,LIGHT); break;
                case 27: R(-2,-5,.8f,18,LINE,30); R(3,-8,.8f,11,LINE,-40); R(0,-12,18,2,LIGHT); break;
                case 28: R(2,0,2.5f,9,LINE,35); R(0,-4,8,2,LINE,10); R(-2,-9,2.5f,9,LIGHT,35); break;
                case 29: R(0,-10,13,3,LINE); for(int x:{-5,0,5}) R(x,-6,2.5f,6,LINE); D(0,0,3,LIGHT); break;
                case 30: R(0,-6,1,17,LIGHT); R(0,-10,17,1,LINE); R(0,-4,10,1,LINE); break;
                case 31: for(int y:{-9,-2,5}) D(0,y,3.5f,LIGHT); break;
            }
        }
    }

    void other(GameObject* o) {
        auto p = o->getPosition();
        auto type = o->m_objectType;
        float a = -o->getRotation() * 0.0174533f;
        float flip = o->isFlipY() ? -1.f : 1.f;
        auto at = [&](float x, float y, float w, float h, int ch, float r = 0) {
            y *= flip;
            CCPoint c = {p.x + x * std::cos(a) - y * std::sin(a), p.y + x * std::sin(a) + y * std::cos(a)};
            put(c, w, h, ch, ZLayer::B1, ch == LIGHT ? 3 : 2, o->getRotation() + r);
        };
        bool hazard = type == GameObjectType::Hazard || type == GameObjectType::AnimatedHazard;
        if (hazard && (o->m_objectRadius > 0 || type == GameObjectType::AnimatedHazard)) {
            float scale = std::abs(o->getScaleX());
            float radius = o->m_objectRadius > 0 ? o->m_objectRadius * scale
                                                 : o->getContentSize().width * scale / 2;
            int count = std::clamp((int)(radius / 3), 8, 28);
            for (int i = 0; i < count; i++) {
                float ang = i * 6.2831853f / count;
                float deg = -ang * 57.29578f;
                CCPoint outer = {p.x + std::cos(ang) * (radius + 5), p.y + std::sin(ang) * (radius + 5)};
                put(outer, 6, 6, i % 2 ? LINE : LIGHT, ZLayer::B1, 3, deg + 45);
                CCPoint ring = {p.x + std::cos(ang) * radius, p.y + std::sin(ang) * radius};
                put(ring, 3, radius * 6.3f / count, BODY, ZLayer::B1, 2, deg);
            }
            put(p, 8, 8, LINE, ZLayer::T1, 4, 45);
            put(p, 4, 4, LIGHT, ZLayer::T1, 5, 45);
        } else if (hazard) {
            auto size = o->getContentSize();
            float kx = size.width * std::abs(o->getScaleX()) / 30;
            float ky = size.height * std::abs(o->getScaleY()) / 30;
            auto top = [&](float x, float y, float w, float h, int ch, int order, float r = 0) {
                y *= ky * flip;
                x *= kx;
                CCPoint c = {p.x + x * std::cos(a) - y * std::sin(a), p.y + x * std::sin(a) + y * std::cos(a)};
                put(c, w, h, ch, ZLayer::T1, order, o->getRotation() + r * flip);
            };
            bool clean = m_fields->style < 180 && m_fields->style % 6 == 1;

            const int N = 7;
            for (int i = 0; i < N; i++) {
                float t = (float)i / (N - 1);
                float y = -13.f + t * 26.f;
                float w = (26.f * (1.f - t)) * 0.97f;
                if (w < 1.f) continue;
                top(0, y, w * kx, 4.6f * ky, BODY, 1);
            }

            float len2 = std::hypot(15 * kx, 30 * ky);
            float deg2 = std::atan2(30 * ky, 15 * kx) * 57.29578f;
            top(-7.5f, 0, len2, 2.2f, LINE, 4, -deg2);
            top( 7.5f, 0, len2, 2.2f, LINE, 4,  deg2);
            top(0, -14.3f, 30 * kx, 2.2f * ky, LINE, 4);

            if (!clean) {
                int v = themeIndex() % 8;
                auto in = [&](float x, float y, float w, float h, int ch, float r = 0) {
                    float limit = 13.f * (1.f - (y + 13.f) / 26.f);
                    if (std::abs(x) > limit || y > 11.f || y < -12.f) return;
                    top(x, y, w * kx * .85f, h * ky * .85f, ch, 3, r);
                };
                switch (v) {
                    case 0:
                        in(-4.2f, -3, 1, 19, LIGHT, 26.6f); in(4.2f, -3, 1, 19, LIGHT, -26.6f); in(0, -11.5f, 17, 1, LIGHT); break;
                    case 1:
                        for (int i = 0; i < 6; i++) in(5.5f - i, -12 + i * 4, 11 - i * 2.f, 4, FAR_CH); break;
                    case 2:
                        for (int k = 0; k < 3; k++) { float y = -10 + k * 6.f, w = 9 - k * 2.5f;
                            in(-w / 2, y, w, 1.4f, FAR_CH, 30); in(w / 2, y, w, 1.4f, FAR_CH, -30); } break;
                    case 3:
                        for (int k = 0; k < 4; k++) in(0, -11 + k * 6.f, 21 - k * 6.f, 2.4f, FAR_CH); break;
                    case 4:
                        in(-9, -11, 3.5f, 3.5f, LIGHT, 45); in(9, -11, 3.5f, 3.5f, LIGHT, 45); in(0, 7, 3, 3, LIGHT, 45); break;
                    case 5:
                        in(0, -3, 3.5f, 22, FAR_CH); in(0, -3, 1, 22, LINE); break;
                    case 6:
                        in(0, -6, 13, 13, FAR_CH, 45); in(0, -6, 10, 10, BODY, 45); break;
                    default:
                        for (int k = 0; k < 4; k++) for (int side : {-1, 1})
                            in(side * (9 - k * 2.2f), -11 + k * 4.4f, 1.8f, 1.8f, LIGHT, 45); break;
                }
            }

            if (clean) {
                spikeArt(themeIndex(), [&](float x, float y, float w, float h, int ch, float r) {
                    float limit = 13.f * (1.f - (y + 13.f) / 26.f);
                    if (std::abs(x) > limit || y > 10.f || y < -12.f) return;
                    top(x, y, w * kx * .8f, h * ky * .8f, ch, 5, r);
                });
            }
            at(0, -19, 22, 3, FAR_CH);
        } else if (type == GameObjectType::Slope) {
            auto size = o->getContentSize();
            float w = size.width * std::abs(o->getScaleX());
            float h = size.height * std::abs(o->getScaleY());
            float fx = o->isFlipX() ? -1.f : 1.f;
            float len = std::hypot(w, h);
            float turn = o->getRotation() - std::atan2(h, w) * 57.29578f * fx * flip;
            put(p, len, 2.5f, LINE, ZLayer::T1, 4, turn);
            put(p, len * .7f, 1, LIGHT, ZLayer::T1, 5, turn);
            for (float k : {-.5f, 0.f, .5f})
                at(k * w * fx, k * h, 6, 6, k == 0 ? LIGHT : LINE, 45);
        } else if (type == GameObjectType::Decoration) {
            at(0, 0, 9, 9, FAR_CH, 45);
        } else {
            auto size = o->getContentSize();
            float w = size.width * std::abs(o->getScaleX());
            float h = size.height * std::abs(o->getScaleY());
            if (h > 55 || isSpeed(o)) {
                for (int i : {-1, 1}) {
                    float x = i * (w / 2 + 9);
                    at(x, 0, 5, h, BODY);
                    at(x + i * 4, 0, 1.5f, h + 8, LINE);
                    at(x, i * (h / 2 + 5), 11, 11, LINE, 45);
                    at(x, i * (h / 2 + 5), 5, 5, LIGHT, 45);
                    at(0, i * (h / 2 + 10), w * .8f, 2.5f, LINE);
                    at(0, i * (h / 2 + 18), 8, 8, FAR_CH, 45);
                    for (int k : {-1, 0, 1})
                        at(x + i * 12, k * h / 3, 5, 5, k == 0 ? LIGHT : FAR_CH, 45);
                }
            } else if (h < 16) {
                at(0, -h / 2 - 3, w + 10, 3, LINE);
                at(0, -h / 2 - 7, w, 4, BODY);
                for (int k : {-1, 0, 1})
                    at(k * 9, h / 2 + 9 + (k == 0 ? 7 : 0), 4, 4, LIGHT, 45);
            } else {
                float radius = std::max(w, h) / 2 + 7;
                for (int i = 0; i < 12; i++) {
                    float ang = i * 0.5235988f;
                    float size2 = i % 3 == 0 ? 6.f : 3.f;
                    at(std::cos(ang) * radius, std::sin(ang) * radius, size2, size2, i % 3 == 0 ? LIGHT : LINE, 45);
                }
                for (int i : {-1, 1}) {
                    at(i * (radius + 10), 0, 9, 1.5f, LINE);
                    at(0, i * (radius + 10), 1.5f, 9, LINE);
                }
            }
        }
    }

    static bool isSpeed(GameObject* o) {
        int id = o->m_objectID;
        return (id >= 200 && id <= 203) || id == 1334;
    }

    void edge(int type, CCPoint p, int nx, int ny) {
        auto at = [&](float along, float in, float len, float thick, int ch, float rot = 0) {
            CCPoint c = {p.x + nx * (15 - in) + (ny ? along : 0), p.y + ny * (15 - in) + (nx ? along : 0)};
            put(c, ny ? len : thick, ny ? thick : len, ch, ZLayer::T1, 4, rot);
        };
        switch (type) {
            case 0: at(0,1,30,2,LINE); at(0,4.5f,30,.8f,LIGHT); break;
            case 1: at(0,2.5f,30,5,LINE); at(0,2.5f,30,1.5f,BODY); break;
            case 2: for (int k : {-10, 0, 10}) at(k,1.5f,7,3,LINE); at(0,5,30,.8f,LINE); break;
            case 3: for (int k : {-11, 11}) { at(k,1.5f,8,3,LINE); at(k,6,2,2,LIGHT); } at(0,1,14,1,LINE); break;
            case 4: for (int k :
