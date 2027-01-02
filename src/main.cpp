#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <set>
using namespace geode::prelude;

// 30 separate decor styles, each with its own shapes and colors
struct Theme { char const* name; ccColor3B line, light, body, back, bg; };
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
    {"Slaughterhouse", {215,20,20}, {255,70,55}, {34,3,3}, {9,0,0}, {140,14,10}},
};

static constexpr int SQUARE = 211, DECO_LAYER = 999;
static constexpr int LINE = 900, LIGHT = 901, BODY = 902, FAR_CH = 903, BG_CH = 904;
using Cell = std::pair<int,int>;
static Cell cellOf(CCPoint p) { return { (int)std::lround((p.x - 15) / 30), (int)std::lround((p.y - 15) / 30) }; }
static unsigned hashCell(int x, int y) {
    unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
    return h ^ (h >> 13);
}

static ccColor3B hsv(float h, float s, float v) {
    auto f = [&](float n) {
        float k = std::fmod(n + h / 60.f, 6.f);
        return (int)(255 * (v - v * s * std::max(0.f, std::min({k, 4.f - k, 1.f}))));
    };
    return ccc3(f(5), f(3), f(1));
}

class $modify(DecoUI, EditorUI) {
    struct Fields { int style = 0; float sx = 1.f, sy = 1.f; CCPoint base = {0, 0}; bool bg = true; bool custom = false; int hue = 200; int sat = 80; int val = 90; CCNode* panel = nullptr; CCNode* art = nullptr; CCNode* drawing = nullptr; CCLabelBMFont* label = nullptr; };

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
        auto box = CCScale9Sprite::create("GJ_button_01.png");
        box->setContentSize({40, 40});
        auto boxText = CCLabelBMFont::create("deco", "bigFont.fnt");
        boxText->setScale(.38f);
        boxText->setPosition({20, 21});
        box->addChild(boxText);
        auto boxBtn = CCMenuItemSpriteExtra::create(box, this, menu_selector(DecoUI::onToggle));
        boxBtn->setPosition({95, cy - 10});
        open->addChild(boxBtn);
        this->addChild(open, 100);

        auto panel = CCNode::create();
        auto back = CCLayerColor::create(ccc4(20, 14, 40, 235), 320, 245);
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

    void onToggle(CCObject*) { m_fields->panel->setVisible(!m_fields->panel->isVisible()); }

    int themeIndex() { return m_fields->style / 6; }

    // Dusk and Invert are recolors of Glow
    ccColor3B tint(ccColor3B c) {
        int kind = themeIndex() >= 41 ? 0 : m_fields->style % 6;   // keep their own colors
        if (kind == 4) return ccc3(c.r / 2, c.g / 2, c.b * 3 / 4);
        if (kind == 5) return ccc3(255 - c.r, 255 - c.g, 255 - c.b);
        return c;
    }

    // live preview: three blocks drawn with the Modern shapes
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
            if (s < 41) depth(p, true, x == 2);
            drawStyle(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
        }
        m_fields->drawing = nullptr;
    }

    // 180 styles: 30 themes, 6 kinds of each
    void shift(int d) {
        static char const* KINDS[6] = {"Objects", "Modern", "Detailed", "Glow", "Dusk", "Invert"};
        int st = (m_fields->style + d % 258 + 258) % 258;
        m_fields->style = st;
        auto text = fmt::format("{}/258 {} {}", st + 1, THEMES[themeIndex()].name, KINDS[st % 6]);
        m_fields->label->setString(text.c_str());
        preview();
    }
    void onPrev(CCObject*) { shift(-1); }
    void onNext(CCObject*) { shift(1); }
    void onNext5(CCObject*) { shift(5); }
    void onNext10(CCObject*) { shift(10); }
    void onRandom(CCObject*) { shift(1 + std::rand() % 257); }

    void setChannel(int id, ccColor3B color) {
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        action->m_color = tint(color);
        action->m_fromColor = tint(color);
    }

    // removes everything on editor layer 100
    void onClear(CCObject*) {
        // changing objects during a playtest can break GD's object lists
        if (m_editorLayer->m_playbackMode != PlaybackMode::Not) {
            FLAlertLayer::create("Free Deco", "Stop the playtest first.", "OK")->show();
            return;
        }
        this->deselectAll();
        std::vector<GameObject*> old;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects))
            if (o && o->m_editorLayer == DECO_LAYER) old.push_back(o);
        for (auto o : old) m_editorLayer->removeObject(o, true);
    }

    // Creates an object that is already no-touch, scaled and on the deco layer.
    // Changing these after creation left stale entries in GD's collision sections.
    GameObject* spawn(int id, CCPoint c, float sx, float sy, float rot, int ch, ZLayer z, int order) {
        if (!m_editorLayer || id <= 0) return nullptr;
        auto str = fmt::format(
            "1,{},2,{:.3f},3,{:.3f},6,{:.3f},128,{:.4f},129,{:.4f},121,1,20,{},21,{},22,{},24,{},25,{};",
            id, c.x, c.y - 90.f, rot, sx, sy, DECO_LAYER, ch, ch, static_cast<int>(z), order);
        auto made = m_editorLayer->createObjectsFromString(str.c_str(), true, true);
        if (!made || made->count() == 0) return nullptr;
        auto obj = static_cast<GameObject*>(made->objectAtIndex(0));
        auto at = obj->getPosition();
        if (std::abs(at.x - c.x) > .1f || std::abs(at.y - c.y) > .1f)
            this->moveObject(obj, {c.x - at.x, c.y - at.y});
        return obj;
    }

    void put(CCPoint c, float w, float h, int ch, ZLayer z, int order, float rot = 0) {
        float sx = m_fields->sx, sy = m_fields->sy;
        if (sx != 1.f || sy != 1.f) {
            auto b = m_fields->base;
            c = CCPoint(b.x + (c.x - b.x) * sx, b.y + (c.y - b.y) * sy);
            float t = rot * 0.0174533f, co = std::cos(t), si = std::sin(t);
            w *= std::hypot(sx * co, sy * si);
            h *= std::hypot(sx * si, sy * co);
            rot = std::atan2(sy * si, sx * co) * 57.29578f;
        }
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
        spawn(SQUARE, c, w / 30.f, h / 30.f, rot, ch, z, order);
    }

    // one neat spike design per theme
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
                case 32: R(-3,-8,9,1.5f,LINE,30); R(2,-3,8,1.5f,LIGHT,30); R(0,2,5,1.5f,LINE,30); break;
                case 33: D(0,-8,7,LINE); D(0,0,4,LIGHT); R(0,-6,1,16,LINE); break;
                case 34: D(0,-6,10,LINE); D(0,-6,7,BODY); R(0,-6,1,11,LIGHT); break;
                case 35: R(-2,-6,2,15,LINE,18); R(4,-9,1.5f,8,LINE,-30); D(0,4,3,LIGHT); break;
                case 36: R(0,-7,2,12,LINE); R(-3,-6,7,1.5f,LINE,40); R(3,-6,7,1.5f,LINE,-40); D(0,3,3,LIGHT); break;
                case 37: D(-5,-10,4,LINE); D(5,-10,4,LINE); D(0,-4,5,LIGHT); D(0,4,3,LINE); break;
                case 38: R(-3,-9,2,8,LINE,40); R(2,-4,2,9,LINE,-25); R(-1,3,1.5f,7,LIGHT,30); break;
                case 39: R(-5,-9,3,8,LINE); R(0,-6,3,14,LINE); R(5,-9,3,8,LINE); D(0,4,3,LIGHT); break;
                case 40: D(-4,-8,5,LIGHT); D(4,-8,5,LIGHT); R(0,-3,12,2,LIGHT,30); R(0,3,12,2,LIGHT,-30); D(0,7,3,BODY); break;
                case 41: D(0,-7,8,LIGHT); D(0,-7,5,BODY); D(0,-7,2,LINE); D(0,3,3,LIGHT); break;
            }
        }
    }

    // spikes, slopes, orbs, pads, portals, decoration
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
        if (themeIndex() == 42 && hazard && o->m_objectRadius <= 0 && type == GameObjectType::Hazard) {
            auto size = o->getContentSize();
            float kx = size.width * std::abs(o->getScaleX()) / 30;
            float ky = size.height * std::abs(o->getScaleY()) / 30;
            auto red = [&](float x, float y, float w, float hh, int ch, int order, float r = 0) {
                y *= ky * flip; x *= kx;
                CCPoint c = {p.x + x * std::cos(a) - y * std::sin(a), p.y + x * std::sin(a) + y * std::cos(a)};
                put(c, w, hh, ch, ZLayer::T1, order, o->getRotation() + r * flip);
            };
            for (int i = 0; i < 7; i++) red(0, -13 + i * 4, (24 - i * 3.6f) * kx, 4.2f * ky, FAR_CH, 1);
            float len = std::hypot(13 * kx, 28 * ky), deg = std::atan2(28 * ky, 13 * kx) * 57.29578f;
            for (int sd : {-1, 1}) {
                red(sd * 6.5f, -1, len, 3, LINE, 3, sd * deg);
                red(sd * 3.8f, -5, len * .6f, 1.5f, BG_CH, 2, sd * deg);
            }
            red(0, 10, 3 * kx, 5 * ky, LIGHT, 4);
            return;
        }
        if (themeIndex() == 42 && hazard && o->m_objectRadius > 0) {
            float radius = o->m_objectRadius * std::abs(o->getScaleX());
            for (int i = 0; i < 12; i++) {
                float ang = i * .523599f, deg = -ang * 57.29578f;
                // black star body with a red zigzag edge
                put(p, radius * 2.1f, radius * .55f, FAR_CH, ZLayer::B1, 1, deg);
                for (float sd : {-1.f, 1.f}) {
                    float a1 = ang, a2 = ang + sd * .2618f;
                    float x1 = std::cos(a1) * radius * 1.25f, y1 = std::sin(a1) * radius * 1.25f;
                    float x2 = std::cos(a2) * radius, y2 = std::sin(a2) * radius;
                    put({p.x + (x1 + x2) / 2, p.y + (y1 + y2) / 2}, std::hypot(x2 - x1, y2 - y1), 1.6f,
                        LINE, ZLayer::B1, 3, -std::atan2(y2 - y1, x2 - x1) * 57.29578f);
                }
            }
            return;
        }
        if (hazard && (o->m_objectRadius > 0 || type == GameObjectType::AnimatedHazard)) {
            // saws and monsters: ring around the hitbox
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
            bool clean = m_fields->style % 6 == 1;
                // neat triangle: fill, two edges, base and the theme's design
                for (int i = 0; i < 7; i++)
                    top(0, -13 + i * 4, (26 - i * 4) * kx, 4.2f * ky, BODY, 1);
                float len2 = std::hypot(15 * kx, 30 * ky);
                float deg2 = std::atan2(30 * ky, 15 * kx) * 57.29578f;
                top(-7.5f, 0, len2, 1.6f, LINE, 4, -deg2);
                top(7.5f, 0, len2, 1.6f, LINE, 4, deg2);
                top(0, -14.3f, 30 * kx, 1.6f, LINE, 4);
                if (!clean) {
                    // extra layer inside, kept within the straight outline
                    int v = themeIndex() % 8;
                    auto in = [&](float x, float y, float w, float h, int ch, float r = 0) {
                        top(x, y, w * kx, h * ky, ch, 3, r);
                    };
                    switch (v) {
                        case 0: // inner triangle
                            in(-4.2f, -3, 1, 19, LIGHT, 26.6f); in(4.2f, -3, 1, 19, LIGHT, -26.6f); in(0, -11.5f, 17, 1, LIGHT); break;
                        case 1: // split half
                            for (int i = 0; i < 6; i++) in(5.5f - i, -12 + i * 4, 11 - i * 2.f, 4, FAR_CH); break;
                        case 2: // chevrons
                            for (int k = 0; k < 3; k++) { float y = -10 + k * 6.f, w = 9 - k * 2.5f;
                                in(-w / 2, y, w, 1.4f, FAR_CH, 30); in(w / 2, y, w, 1.4f, FAR_CH, -30); } break;
                        case 3: // banded
                            for (int k = 0; k < 4; k++) in(0, -11 + k * 6.f, 21 - k * 6.f, 2.4f, FAR_CH); break;
                        case 4: // corner gems
                            in(-9, -11, 3.5f, 3.5f, LIGHT, 45); in(9, -11, 3.5f, 3.5f, LIGHT, 45); in(0, 7, 3, 3, LIGHT, 45); break;
                        case 5: // center spine
                            in(0, -3, 3.5f, 22, FAR_CH); in(0, -3, 1, 22, LINE); break;
                        case 6: // large diamond frame
                            in(0, -6, 13, 13, FAR_CH, 45); in(0, -6, 10, 10, BODY, 45); break;
                        default: // dotted edges
                            for (int k = 0; k < 4; k++) for (int side : {-1, 1})
                                in(side * (9 - k * 2.2f), -11 + k * 4.4f, 1.8f, 1.8f, LIGHT, 45); break;
                    }
                }
                spikeArt(themeIndex(), [&](float x, float y, float w, float h, int ch, float r) {
                    top(x, y, w * kx, h * ky, ch, 5, r);
                });
                // bead chains along both inner edges, and a thin base line
                int bead = themeIndex() % 3;
                for (int k = 0; k < 4; k++) for (float sd : {-1.f, 1.f}) {
                    float y = -8.f + k * 5.f, x = sd * (8.2f - k * 2.5f);
                    if (bead == 0) top(x, y, 1.6f * kx, 1.6f * ky, LIGHT, 6, 45);
                    else if (bead == 1) top(x, y, 2.6f * kx, .55f * ky, LIGHT, 6, sd * 35);
                    else { top(x, y, 2.2f * kx, 2.2f * ky, LINE, 6, 45); top(x, y, .9f * kx, .9f * ky, BODY, 7, 45); }
                }
                top(0, -11.8f, 19 * kx, .45f * ky, LIGHT, 6);
            at(0, -19, 22, 3, FAR_CH);
        } else if (type == GameObjectType::Slope) {
            // outline along the diagonal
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
                    at(i * (w / 2 + 4), 0, 1.2f, h * .6f, LINE);
                    at(0, i * (h / 2 + 5), 6, 6, LINE, 45);
                    at(0, i * (h / 2 + 5), 2.5f, 2.5f, LIGHT, 45);
                }
            } else if (h < 16) {
                // pads: base plate and rising sparks
                at(0, -h / 2 - 3, w + 10, 3, LINE);
                at(0, -h / 2 - 7, w, 4, BODY);
                for (int k : {-1, 0, 1})
                    at(k * 9, h / 2 + 9 + (k == 0 ? 7 : 0), 4, 4, LIGHT, 45);
            } else {
                // orbs and other items: two rings and four rays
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
        // along: position on the side, in: distance inward from the edge
        auto at = [&](float along, float in, float len, float thick, int ch, float rot = 0) {
            CCPoint c = {p.x + nx * (15 - in) + (ny ? along : 0), p.y + ny * (15 - in) + (nx ? along : 0)};
            put(c, ny ? len : thick, ny ? thick : len, ch, ZLayer::T1, 4, rot);
        };
        switch (type) {
            case 0: at(0,1,30,2,LINE); at(0,4.5f,30,.8f,LIGHT); break;
            case 1: at(0,2.5f,30,5,LINE); at(0,2.5f,30,1.5f,BODY); break;
            case 2: for (int k : {-10, 0, 10}) at(k,1.5f,7,3,LINE); at(0,5,30,.8f,LINE); break;
            case 3: for (int k : {-11, 11}) { at(k,1.5f,8,3,LINE); at(k,6,2,2,LIGHT); } at(0,1,14,1,LINE); break;
            case 4: for (int k : {-10, 0, 10}) at(k,3,4.5f,4.5f,k ? LINE : LIGHT,45); break;
            default: at(0,.5f,30,1,LINE); at(0,3.5f,30,1,LIGHT); at(0,6.5f,30,1,LINE); break;
        }
    }

    void ornament(int type, CCPoint p) {
        auto at = [&](float x, float y, float w, float h, int ch, float rot = 0) {
            put({p.x + x, p.y + 15 + y}, w, h, ch, ZLayer::B1, ch == LIGHT ? 2 : 1, rot);
        };
        switch (type) {
            case 0: // crystals
                for (int i : {-1, 0, 1}) {
                    float size = i ? 7.f : 11.f;
                    at(i * 8, 1, size, size, LINE, 45);
                    at(i * 8, 1, size * .45f, size * .45f, LIGHT, 45);
                }
                break;
            case 1: // antenna
                at(0, 10, 2, 20, LINE); at(0, 13, 12, 1.5f, LINE); at(0, 22, 6, 6, LIGHT, 45);
                break;
            case 2: // battlements
                for (int x : {-10, 10}) { at(x, 5, 8, 10, BODY); at(x, 11, 10, 2.5f, LINE); at(x, 5, 2, 5, LIGHT); }
                break;
            case 4: // tall horns
                for (int i : {-1, 1}) {
                    at(i * 7, 7, 4, 16, LINE, i * 20);
                    at(i * 12, 17, 2.5f, 10, LIGHT, i * 40);
                }
                at(0, 6, 9, 9, BODY, 45); at(0, 6, 4, 4, LIGHT, 45);
                break;
            case 5: // hooks and ribs
                at(0, 9, 3, 18, LINE); at(5, 18, 12, 3, LINE); at(10, 14, 3, 8, LIGHT);
                for (int x : {-9, 9}) at(x, 4, 2.5f, 10, LINE, x > 0 ? -30 : 30);
                break;
            default: // arch
                at(-9, 5, 2, 10, LINE); at(9, 5, 2, 10, LINE);
                at(-5, 12, 11, 2, LINE, -35); at(5, 12, 11, 2, LINE, 35); at(0, 8, 5, 5, LIGHT, 45);
                break;
        }
    }

    // every style is drawn by its own code
    // Tidal Wave level of detail for the other themes:
    // a faint pattern inside (8 kinds) and small ornaments along open sides (6 kinds)
    void detail(int s, CCPoint p, unsigned h, bool U, bool D, bool Lf, bool Rt, bool inside, int order) {
        auto R = [&](float x, float y, float w, float hh, int ch, float rot = 0) {
            put({p.x + x, p.y + y}, w, hh, ch, ZLayer::T1, order, rot);
        };
        if (inside) {
            auto ring = [&](float cx, float cy, float r, int parts) {
                for (int i = 0; i < parts; i++) {
                    float a = i * 6.2831853f / parts;
                    R(cx + std::cos(a) * r, cy + std::sin(a) * r, .9f, r * 4.6f / parts, FAR_CH, -a * 57.29578f);
                }
            };
            float side = h % 2 ? 1.f : -1.f;
            switch ((s + h % 2 * 3) % 8) {
                case 0: ring(side * 3, -2, 8, 14); ring(side * -6, 6, 3.5f, 8); break;
                case 1: for (int k = -2; k <= 2; k++) R(k * 6, 0, .8f, 34, FAR_CH, 45); break;
                case 2: for (int x : {-6, 6}) for (int y : {-6, 6}) { R(x, y, 6, 6, FAR_CH, 45); R(x, y, 3.5f, 3.5f, BODY, 45); } break;
                case 3: for (int y : {-8, -2, 4, 10}) { R(-3, y, 8, .9f, FAR_CH, 30); R(3, y, 8, .9f, FAR_CH, -30); } break;
                case 4: for (float z : {22.f, 16.f, 10.f}) { R(0, z / 2, z, .8f, FAR_CH); R(0, -z / 2, z, .8f, FAR_CH); R(z / 2, 0, .8f, z, FAR_CH); R(-z / 2, 0, .8f, z, FAR_CH); } break;
                case 5: for (int x = -9; x <= 9; x += 6) for (int y = -9; y <= 9; y += 6) R(x, y, 1.8f, 1.8f, FAR_CH, 45); break;
                case 6: for (int i = 0; i < 8; i++) R(0, 0, .8f, 24, FAR_CH, i * 22.5f); R(0, 0, 7, 7, BODY, 45); break;
                default: for (int y : {-7, 0, 7}) for (int x : {-9, 0, 9}) R(x, y + (x ? 1.5f : -1.5f), 10, .9f, FAR_CH, x * 2.f); break;
            }
            return;
        }
        // sides: (nx, ny) points outwards, t runs along the side
        auto at = [&](int nx, int ny, float t, float in, float len, float thick, int ch, float rot = 0) {
            R(nx * (15 - in) + (ny ? t : 0), ny * (15 - in) + (nx ? t : 0),
              ny ? thick : len, ny ? len : thick, ch, rot);
        };
        auto edge = [&](int nx, int ny) {
            for (int k : {-8, 0, 8}) switch (s % 6) {
                case 0: at(nx, ny, k, 4.5f, 2.6f, 2.6f, LIGHT, 45); at(nx, ny, k, 2, 3, .7f, LIGHT); break;
                case 1: at(nx, ny, k, 3.5f, 2.5f, 4.5f, LIGHT); at(nx, ny, k, 6, 1.5f, 1.5f, LINE); break;
                case 2: at(nx, ny, k - 1.6f, 3.5f, 4.5f, .9f, LIGHT, 35); at(nx, ny, k + 1.6f, 3.5f, 4.5f, .9f, LIGHT, -35); break;
                case 3: at(nx, ny, k, 4, 3.6f, 3.6f, LINE, 45); at(nx, ny, k, 4, 1.6f, 1.6f, BODY, 45); break;
                case 4: at(nx, ny, k, 3, .9f, 6, LIGHT); at(nx, ny, k, 6, .9f, 2.5f, LINE); break;
                default: at(nx, ny, k, 3.5f, 4.5f, 1, LIGHT, 45); at(nx, ny, k, 3.5f, 4.5f, 1, LIGHT, -45); break;
            }
        };
        if (U) edge(0, 1);
        if (D) edge(0, -1);
        if (Lf) edge(-1, 0);
        if (Rt) edge(1, 0);
    }

    // thin-line art: every theme has its own pair of motifs, edge chain and outline
    void drawStyle(int s, CCPoint p, unsigned h, bool U, bool D, bool Lf, bool Rt) {
        int order = 2;
        auto R = [&](float x, float y, float w, float hh, int ch, float rot = 0) {
            put({p.x + x, p.y + y}, w, hh, ch, ZLayer::T1, order++, rot);
        };
        auto G = [&](float x, float y, float size, int ch) { R(x, y, size, size, ch, 45); };
        auto F = [&](float in, float t, int ch) {
            if (U)  R(0, 15 - in, 30, t, ch);
            if (D)  R(0, in - 15, 30, t, ch);
            if (Lf) R(in - 15, 0, t, 30, ch);
            if (Rt) R(15 - in, 0, t, 30, ch);
        };
        if (s == 42) {   // Slaughterhouse: dark blocks, glowing red rim
            R(0, 0, 30, 30, FAR_CH);
            float t = U ? 7.f : 15.f, bt = D ? -7.f : -15.f, l = Lf ? -7.f : -15.f, r = Rt ? 7.f : 15.f;
            R((l + r) / 2, (t + bt) / 2, r - l, t - bt, BODY);
            // rim with a soft falloff and uneven ticks, on open sides only
            auto side = [&](int nx, int ny) {
                auto bar = [&](float in, float thick, int ch) {
                    R(nx * (15 - in), ny * (15 - in), ny ? 30 : thick, ny ? thick : 30, ch);
                };
                bar(.7f, 1.4f, LINE); bar(2.4f, 2, BG_CH); bar(5, 1, BODY); bar(6.4f, .6f, BG_CH);
                for (int i = 0; i < 9; i++) {
                    float k = -13 + i * 3.25f, len = 1.5f + (h >> i) % 4;
                    R(nx * (15 - 1.5f - len / 2) + (ny ? k : 0), ny * (15 - 1.5f - len / 2) + (nx ? k : 0),
                      ny ? .8f : len, ny ? len : .8f, i % 3 ? BG_CH : LINE);
                }
            };
            if (U) side(0, 1);
            if (D) side(0, -1);
            if (Lf) side(-1, 0);
            if (Rt) side(1, 0);
            // red studs in outer corners
            for (int sx : {-1, 1}) for (int sy : {-1, 1})
                if ((sx < 0 ? Lf : Rt) && (sy < 0 ? D : U)) {
                    R(sx * 8.f, sy * 8.f, 4, 4, LINE); R(sx * 8.f, sy * 8.f, 4, 4, LINE, 45);
                }
            // detail inside the block, six kinds
            auto ln = [&](float x1, float y1, float x2, float y2, float w, int ch) {
                R((x1 + x2) / 2, (y1 + y2) / 2, std::hypot(x2 - x1, y2 - y1), w, ch,
                  -std::atan2(y2 - y1, x2 - x1) * 57.29578f);
            };
            auto star = [&](float rad, int points, int ch) {
                for (int i = 0; i < points * 2; i++) {
                    float a1 = i * 3.14159f / points, a2 = (i + 1) * 3.14159f / points;
                    float r1 = i % 2 ? rad : rad * .7f, r2 = i % 2 ? rad * .7f : rad;
                    ln(std::cos(a1) * r1, std::sin(a1) * r1, std::cos(a2) * r2, std::sin(a2) * r2, .7f, ch);
                }
            };
            switch (h % 6) {
                case 0: star(9, 9, LINE); star(5, 7, BG_CH); R(0, 0, 2.5f, 2.5f, LIGHT, 45); break;
                case 1: for (int k : {-5, 0, 5}) { ln(k - 4, -8, k + 4, 8, 1.1f, BG_CH); ln(k - 2, -4, k + 2, 4, .6f, LINE); }
                        for (int sx : {-9, 9}) R(sx, -sx * .8f, 2, 2, LINE, 45); break;
                case 2: for (int sd : {-1, 1}) {          // evil eyes
                            ln(sd * 2, -2, sd * 9, -2, .7f, LINE); ln(sd * 9, -2, sd * 9, 6, .7f, LINE);
                            ln(sd * 2, -2, sd * 9, 6, .7f, LINE); R(sd * 7.f, .5f, 1.6f, 1.6f, LIGHT, 45);
                        }
                        for (int i = 0; i < 6; i++) ln(-9 + i * 3, -7, -7.5f + i * 3, -10, .6f, BG_CH);
                        for (int i = 0; i < 6; i++) ln(-7.5f + i * 3, -10, -6 + i * 3, -7, .6f, BG_CH); break;
                case 3: for (int x : {-6, 6}) for (int i = 0; i < 4; i++) {   // chains
                            float y = 8 - i * 5.5f;
                            R(x, y, 3.6f, 5, i % 2 ? BG_CH : LINE); R(x, y, 1.8f, 3, BODY);
                        }
                        R(0, 0, .6f, 20, BG_CH); break;
                case 4: for (float z : {9.f, 6.f, 3.f}) { ln(0, z, z, 0, .7f, z == 6 ? LINE : BG_CH); ln(z, 0, 0, -z, .7f, z == 6 ? LINE : BG_CH);
                            ln(0, -z, -z, 0, .7f, z == 6 ? LINE : BG_CH); ln(-z, 0, 0, z, .7f, z == 6 ? LINE : BG_CH); }
                        for (int x : {-9, 9}) for (int y : {-9, 9}) R(x, y, 1.5f, 1.5f, LINE, 45); break;
                default: for (int i = 0; i < 7; i++) {     // dripping blood
                            float x = -9 + i * 3.f, len = 3 + (h >> (i + 3)) % 11;
                            R(x, 9 - len / 2, .8f, len, i % 2 ? BG_CH : LINE); R(x, 9 - len, 1.6f, 1.6f, i % 2 ? BG_CH : LINE, 45);
                        }
                        R(0, 9.5f, 21, .8f, LINE); break;
            }
            // thin streaks rising from the floor
            if (U && h % 3 == 0) for (int i = 0; i < 2; i++) {
                float x = -8 + i * 11.f + h % 4, len = 12 + (h >> (i + 2)) % 14;
                R(x, 15 + len / 2, 1, len, BG_CH); R(x, 15 + len / 4, 1.6f, len / 2, LINE);
            }
            return;
        }
        if (s == 41) {   // Tidal Wave
 // Tidal Wave: thin-line art like the reference level
                int v = m_fields->style % 6;
                auto ring = [&](float cx, float cy, float r, int ch, int parts, float fill) {
                    for (int i = 0; i < parts; i++) {
                        float a = i * 6.2831853f / parts;
                        R(cx + std::cos(a) * r, cy + std::sin(a) * r, .55f, r * 6.3f / parts * fill, ch, -a * 57.29578f);
                    }
                };
                // glass: dark rim, lighter middle, very faint stripes
                R(0, 0, 30, 30, FAR_CH);
                float t = U ? 11.f : 15.f, bt = D ? -11.f : -15.f, l = Lf ? -11.f : -15.f, r = Rt ? 11.f : 15.f;
                R((l + r) / 2, (t + bt) / 2, r - l, t - bt, BODY);
                for (int x : {-7, 0, 7}) R(x, 0, .35f, t - bt, BG_CH);
                // main motif, four kinds
                switch (h % 4) {
                    case 0: ring(0,0,8.5f,BG_CH,20,1); ring(0,0,6.2f,LIGHT,12,.6f); ring(0,0,3.6f,LINE,12,1); G(0,0,1.8f,LIGHT); break;
                    case 1: ring(-4,4.5f,4.5f,LIGHT,14,1); ring(-4,4.5f,2,BG_CH,8,1); ring(4.5f,-4,5.2f,BG_CH,16,1); ring(4.5f,-4,3,LIGHT,10,.6f); G(4.5f,-4,1.4f,LINE); G(6,6,2.2f,BG_CH); G(-7,-7,2.2f,BG_CH); break;
                    case 2: for (int k = -5; k <= 5; k++) {   // S-shaped flowing line
                                float y = k * 2.7f, x = std::sin(k * .628f) * 4.5f, turn = std::cos(k * .628f) * 46;
                                R(x, y, .6f, 3.6f, LINE, turn); R(x + 3, y, .35f, 3.4f, LIGHT, turn);
                            }
                            ring(-7,5,3,LIGHT,10,1); ring(7,-6,3.5f,BG_CH,12,1); break;
                    default: ring(0,-5,8,BG_CH,22,.7f); ring(0,-2,5,LIGHT,16,1); G(0,-2,2,LINE);
                             for (int x : {-6, 0, 6}) { R(x,7,.5f,6,LIGHT); G(x,7,2,LIGHT); G(x,3.8f,1,LINE); } break;
                }
                // bead chains along open sides: stem, arrow head, dot
                auto chain = [&](int nx, int ny) {
                    for (int k : {-10, -5, 0, 5, 10}) {
                        auto at = [&](float in, float size, int ch) {
                            G(nx * (15 - in) + (ny ? k : 0), ny * (15 - in) + (nx ? k : 0), size, ch);
                        };
                        R(nx * 12.2f + (ny ? k : 0), ny * 12.2f + (nx ? k : 0), ny ? .45f : 2.6f, ny ? 2.6f : .45f, LIGHT);
                        if (k % 10 == 0) { at(4.6f, 2.4f, LIGHT); at(4.6f, 1.1f, FAR_CH); at(7, .9f, LINE); }
                        else at(3.6f, 1.2f, LINE);
                    }
                    R(nx * 9.3f, ny * 9.3f, ny ? 24.f : .3f, ny ? .3f : 24.f, BG_CH);
                };
                if (U) chain(0, 1);
                if (D) chain(0, -1);
                if (Lf) chain(-1, 0);
                if (Rt) chain(1, 0);
                // thin double outline and corner marks
                F(.6f, .9f, LINE);
                F(2.1f, .35f, LIGHT);
                for (int sx : {-1, 1}) for (int sy : {-1, 1})
                    if ((sx < 0 ? Lf : Rt) && (sy < 0 ? D : U)) { G(sx * 12.5f, sy * 12.5f, 3, LINE); G(sx * 12.5f, sy * 12.5f, 1.4f, LIGHT); }
                // small differences between the six kinds
                if (v == 2 || v == 5) F(10.4f, .35f, LIGHT);
                if (v == 3 || v == 5) { G(0, 0, 3, LINE); G(0, 0, 5, BG_CH); G(0, 0, 2, LINE); }
                if (v == 4) for (int x : {-8, 8}) ring(x, 0, 1.6f, LINE, 8, 1);
            return;
        }
        int v = m_fields->style % 6;
        auto ring = [&](float cx, float cy, float r, int ch, int parts, float fill) {
            for (int i = 0; i < parts; i++) {
                float a = i * 6.2831853f / parts;
                R(cx + std::cos(a) * r, cy + std::sin(a) * r, .55f, r * 6.3f / parts * fill, ch, -a * 57.29578f);
            }
        };
        R(0, 0, 30, 30, FAR_CH);
        float t = U ? 11.f : 15.f, bt = D ? -11.f : -15.f, l = Lf ? -11.f : -15.f, r = Rt ? 11.f : 15.f;
        R((l + r) / 2, (t + bt) / 2, r - l, t - bt, BODY);

        // 12 motifs, each theme uses two of them
        int motif = (h % 3 ? s : s * 5 + 3) % 12;
        switch (motif) {
            case 0: ring(0,0,8.5f,LINE,18,1); ring(0,0,6,LIGHT,12,.6f); ring(0,0,3.2f,LINE,10,1); G(0,0,1.8f,LIGHT); break;
            case 1: ring(-4,4,4.5f,LINE,14,1); ring(4.5f,-4,5,LIGHT,14,.6f); G(-4,4,2,LIGHT); G(4.5f,-4,2,LINE); G(6,6,1.5f,LINE); G(-7,-7,1.5f,LINE); break;
            case 2: for (int k = -5; k <= 5; k++) {
                        float y = k * 2.7f, x = std::sin(k * .628f) * 4.5f, turn = std::cos(k * .628f) * 46;
                        R(x, y, .7f, 3.6f, LINE, turn); R(x + 3, y, .4f, 3.4f, LIGHT, turn); R(x - 3, y, .4f, 3.4f, LIGHT, turn);
                    } break;
            case 3: for (float z : {13.f, 9.f, 5.f}) { R(0,0,z,z,z == 9 ? LIGHT : LINE,45); R(0,0,z - 1.1f,z - 1.1f,BODY,45); } G(0,0,2,LIGHT); break;
            case 4: for (int i = 0; i < 4; i++) R(0,0,.5f,19,i % 2 ? LINE : LIGHT,i * 45.f);
                    for (int i = 0; i < 8; i++) G(std::cos(i * .7854f) * 9.5f, std::sin(i * .7854f) * 9.5f, 1.8f, LIGHT); G(0,0,3.5f,LINE); break;
            case 5: ring(0,0,9,LINE,6,1); ring(0,0,6,LIGHT,6,1); ring(0,0,3,LINE,6,1); G(0,0,1.5f,LIGHT); break;
            case 6: for (int i = 0; i < 3; i++) { float z = 13 - i * 3.6f, turn = i * 30.f;
                        R(0,0,z,z,i == 1 ? LIGHT : LINE,turn); R(0,0,z - 1,z - 1,BODY,turn); } G(0,0,2,LIGHT); break;
            case 7: for (int y : {-6, 0, 6}) for (int k = -3; k <= 3; k++)
                        R(k * 3.4f, y + std::sin(k * 1.05f) * 2, 3.8f, .6f, y ? LINE : LIGHT, -std::cos(k * 1.05f) * 30); break;
            case 8: R(-5,5,9,.6f,LINE); R(-.5f,1,.6f,8.6f,LINE); R(4,-3,9,.6f,LINE); R(-6,-6,.6f,8,LINE); R(6,6,.6f,7,LINE);
                    for (auto q : {std::pair{-9.5f,5.f}, {8.5f,-3.f}, {-6.f,-10.f}, {6.f,9.5f}}) { G(q.first,q.second,2.4f,LIGHT); G(q.first,q.second,1,FAR_CH); } break;
            case 9: for (float k : {0.f, 3.f}) { R(-6 + k,-3,.6f,12,LINE); R(6 - k,-3,.6f,12,LINE);
                        R(-3 + k / 2,6 - k,.6f,8 - k,LINE,48); R(3 - k / 2,6 - k,.6f,8 - k,LINE,-48); } G(0,-1,3,LIGHT); R(0,-6,.5f,6,LIGHT); break;
            case 10: for (int y : {-8, -3, 2, 7}) { R(-3,y,8,.6f,LINE,32); R(3,y,8,.6f,LINE,-32); G(0,y - 1,1.4f,LIGHT); } break;
            default: for (int i = 0; i < 16; i++) { float a = i * .62f, d = 1.2f + i * .55f;
                        G(std::cos(a) * d, std::sin(a) * d, .8f + i * .12f, i % 3 ? LINE : LIGHT); } break;
        }
        // 7 kinds of edge chains along open sides
        auto chain = [&](int nx, int ny) {
            for (int k : {-10, -5, 0, 5, 10}) {
                auto at = [&](float along, float in, float len, float thick, int ch, float rot = 0) {
                    R(nx * (15 - in) + (ny ? k + along : 0), ny * (15 - in) + (nx ? k + along : 0),
                      ny ? thick : len, ny ? len : thick, ch, rot);
                };
                bool big = k % 10 == 0;
                switch (s % 7) {
                    case 0: at(0,3,3,.5f,LIGHT); at(0,4.8f,big ? 2.4f : 1.2f,big ? 2.4f : 1.2f,LINE,45); break;
                    case 1: at(0,3.6f,big ? 4 : 2.4f,.8f,LINE); at(0,6.4f,1,1,LIGHT,45); break;
                    case 2: at(-1,4,3,.55f,LINE,35); at(1,4,3,.55f,LINE,-35); break;
                    case 3: at(0,4,3,3,big ? LIGHT : LINE,45); at(0,4,1.6f,1.6f,BODY,45); break;
                    case 4: at(0,3.5f,1.4f,1.4f,LIGHT,45); if (big) at(2.5f,4.5f,.5f,4,LINE); break;
                    case 5: at(0,4,3.2f,.55f,big ? LIGHT : LINE,45); at(0,4,3.2f,.55f,big ? LIGHT : LINE,-45); break;
                    default: at(-1,4,3.6f,.55f,LINE,65); at(1,4,3.6f,.55f,LINE,-65); at(0,5.6f,.5f,2.6f,LIGHT); break;
                }
            }
        };
        if (U) chain(0, 1);
        if (D) chain(0, -1);
        if (Lf) chain(-1, 0);
        if (Rt) chain(1, 0);
        // outline
        F(.6f, .9f, LINE);
        if (s % 3 == 0) F(2.1f, .35f, LIGHT);
        else if (s % 3 == 1) F(8.2f, .35f, LINE);
        for (int sx : {-1, 1}) for (int sy : {-1, 1})
            if ((sx < 0 ? Lf : Rt) && (sy < 0 ? D : U)) {
                if (s % 3 == 2) { R(sx * 11.5f, sy * 13, 7, .6f, LIGHT); R(sx * 13, sy * 11.5f, .6f, 7, LIGHT); }
                else { G(sx * 12.5f, sy * 12.5f, 3, LINE); G(sx * 12.5f, sy * 12.5f, 1.4f, LIGHT); }
            }
        // small differences between the six kinds
        if (v == 2 || v == 5) F(10.4f, .35f, LIGHT);
        if (v == 3 || v == 5) { G(0, 0, 3, LINE); G(0, 0, 1.5f, LIGHT); }
        if (v == 4) for (int x : {-8, 8}) ring(x, 0, 1.6f, LIGHT, 8, 1);
    }

    // real GD objects: {inside the block, on top, hanging below}
    struct Set { int face, top, hang; };
    static constexpr Set SETS[43] = {
        {3086,3088,3086}, {997,3625,1764},  {1869,2865,1853}, {3624,3088,179},  {1919,407,3135},
        {1865,2364,498},  {412,1697,1753},  {116,3381,41},    {1058,52,60},     {1856,419,3080},
        {817,137,106},    {939,3478,3476},  {1861,1496,1473}, {1936,1856,1855}, {85,181,498},
        {396,1832,378},   {1170,236,1754},  {658,131,179},    {1596,123,110},   {1873,908,406},
        {2619,152,41},    {1608,1767,1757}, {1835,936,938},   {2207,2208,2620}, {223,222,224},
        {229,405,1853},   {2416,3482,3423}, {867,2360,2362},  {1698,1857,1699}, {3624,190,134},
        {1170,1697,1753}, {1873,908,3135},  {3086,3088,1754}, {396,151,41},     {1856,407,3080},
        {3624,3476,3423}, {1869,2865,1855}, {412,190,134},    {3625,997,1764},  {176,3088,179},
        {151,151,151},      {1856,3088,179},
        {0,0,0},
    };

    // side: 0 = inside, 1 = above, -1 = below
    GameObject* item(int id, CCPoint p, float target, int side) {
        if (m_fields->drawing) return nullptr;
        auto obj = spawn(id, p, 1.f, 1.f, 0.f, LINE, side ? ZLayer::B1 : ZLayer::T1, 5);
        if (!obj) return nullptr;
        auto size = obj->getContentSize();
        float k = std::min(1.f, target / std::max(1.f, std::max(size.width, size.height)))
            * std::min(m_fields->sx, m_fields->sy);
        obj->updateCustomScaleX(k);
        obj->updateCustomScaleY(k);
        if (side) this->moveObject(obj, {0, side * (15 * m_fields->sy + size.height * k / 2)});
        if (side < 0 && (id == 179 || id == 123)) obj->setRotation(180);
        obj->m_isNoTouch = true;
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = side ? ZLayer::B1 : ZLayer::T1;
        obj->m_zOrder = 5;
        if (obj->m_baseColor) obj->m_baseColor->m_colorID = LINE;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = LIGHT;
        return obj;
    }

    void drawClassic(int s, CCPoint p, unsigned h, bool U, bool D) {
        auto const& set = SETS[s];
        put(p, 30, 30, BODY, ZLayer::T1, 1);
        item(set.face, p, h % 3 ? 28.f : 20.f, 0);
        if (U && h % 2 == 0) item(set.top, p, 30, 1);
        if (D && h % 3 == 0) item(set.hang, p, 30, -1);
    }

    // soft light outside an open edge

    // light 3D for every style: thin shaded sides down and to the right
    void depth(CCPoint p, bool D, bool Rt) {
        for (int i = 1; i <= 2; i++) {
            int ch = i == 1 ? BODY : FAR_CH;
            if (D) put({p.x + i * 2.5f, p.y - 15 - i * 2.5f + 1.2f}, 30, 2.6f, ch, ZLayer::B1, 3 - i);
            if (Rt) put({p.x + 15 + i * 2.5f - 1.2f, p.y - i * 2.5f}, 2.6f, 30, ch, ZLayer::B1, 3 - i);
        }
        if (D && Rt) put({p.x + 17.5f, p.y - 17.5f}, 7.5f, .8f, LINE, ZLayer::B1, 4, 45);
    }

    void syncLayerVisibility() {
        if (!m_editorLayer || !m_editorLayer->m_objects) return;
        bool hide = m_editorLayer->m_currentLayer == 0;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects))
            if (o && o->m_editorLayer == DECO_LAYER) o->setVisible(!hide);
    }

    void onApply(CCObject*) {
        // changing objects during a playtest can break GD's object lists
        if (m_editorLayer->m_playbackMode != PlaybackMode::Not) {
            FLAlertLayer::create("Free Deco", "Stop the playtest first.", "OK")->show();
            return;
        }
        if (m_editorLayer->m_currentLayer == 0) {
            FLAlertLayer::create("Free Deco", "Switch to a layer other than 0.", "OK")->show();
            return;
        }
        std::vector<GameObject*> blocks;
        std::set<Cell> picked, solid, used;
        auto consider = [&](GameObject* o) {
            // triggers are skipped
            if (!o || o->m_editorLayer == DECO_LAYER || (o->m_objectType == GameObjectType::Modifier && !isSpeed(o))) return;
            if (o->m_objectType == GameObjectType::Solid
                && (o->m_isNoTouch || !picked.insert({(int)std::lround(o->getPositionX()), (int)std::lround(o->getPositionY())}).second)) return;
            blocks.push_back(o);
        };
        if (m_selectedObject) consider(m_selectedObject);
        else if (m_selectedObjects) for (auto o : CCArrayExt<GameObject*>(m_selectedObjects)) consider(o);
        if (blocks.empty()) {
            FLAlertLayer::create("Free Deco", "Select some objects first.", "OK")->show();
            return;
        }
        // width and height of an object as it stands in the level
        auto sizeOf = [](GameObject* o) {
            auto c = o->getContentSize();
            float w = c.width * std::abs(o->getScaleX()), h = c.height * std::abs(o->getScaleY());
            if ((int)std::lround(std::abs(o->getRotation()) / 90) % 2) std::swap(w, h);
            return CCSize{w, h};
        };
        struct Box { float l, r, b, t; };
        std::vector<Box> boxes;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o->m_editorLayer != DECO_LAYER && o->m_objectType == GameObjectType::Solid && !o->m_isNoTouch) {
                auto q = o->getPosition(); auto z = sizeOf(o);
                boxes.push_back({q.x - z.width / 2, q.x + z.width / 2, q.y - z.height / 2, q.y + z.height / 2});
            }
        }
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o->m_editorLayer == DECO_LAYER) continue;
            used.insert(cellOf(o->getPosition()));
            if (o->m_objectType == GameObjectType::Solid) solid.insert(cellOf(o->getPosition()));
        }
        int s = themeIndex();
        int kind = std::min(m_fields->style % 6, 3);
        bool modern = kind > 0;
        if (s == 42) kind = 1;
        if (s == 41) {   // only Objects and Glow add real objects here
            int v = m_fields->style % 6;
            kind = v == 0 ? 2 : v == 3 ? 3 : 1;
        }
        auto const& t = THEMES[s];
        setChannel(LINE, t.line); setChannel(LIGHT, t.light); setChannel(BODY, t.body);
        setChannel(FAR_CH, t.back); setChannel(BG_CH, t.bg); 

        Cell lo = cellOf(blocks.front()->getPosition()), hi = lo;
        for (auto block : blocks) {
            auto p = block->getPosition();
            auto [x, y] = cellOf(p);
            lo = {std::min(lo.first, x), std::min(lo.second, y)};
            hi = {std::max(hi.first, x), std::max(hi.second, y)};
            if (block->m_objectType != GameObjectType::Solid) { other(block); continue; }
            unsigned h = hashCell(x, y);
            auto size = sizeOf(block);
            m_fields->base = p;
            m_fields->sx = size.width > 1 ? size.width / 30 : 1.f;
            m_fields->sy = size.height > 1 ? size.height / 30 : 1.f;
            // a side is open when no other block touches its middle
            auto open = [&](int dx, int dy) {
                float px = p.x + dx * (size.width / 2 + 1), py = p.y + dy * (size.height / 2 + 1);
                for (auto const& q : boxes)
                    if (px > q.l && px < q.r && py > q.b && py < q.t) return false;
                return true;
            };

            if (s < 41) depth(p, open(0,-1), open(1,0));
            if (modern || s >= 41) { put(p, 30, 30, BODY, ZLayer::T1, 1); drawStyle(s, p, h, open(0,1), open(0,-1), open(-1,0), open(1,0)); }
            else {
                drawClassic(s, p, h, open(0,1), open(0,-1));
                detail(s, p, h, open(0,1), open(0,-1), open(-1,0), open(1,0), false, 6);
            }
            // Detailed and Glow: real objects over the modern base
            if (kind >= 2) {
                if (h % 3 == 0) item(SETS[s].face, p, 16, 0);
                if (open(0,1) && h % 2 == 0) item(SETS[s].top, p, 30, 1);
                if (open(0,-1) && h % 3 == 1) item(SETS[s].hang, p, 30, -1);
            }

            // hanging chains
            if (modern && (s == 7 || s == 20 || s == 23) && open(0,-1) && h % 4 == 1) {
                int len = 2 + h % 3;
                for (int i = 0; i < len; i++)
                    put({p.x, p.y - 20 - i * 9}, 5, 5, FAR_CH, ZLayer::B2, 1, 45);
                put({p.x, p.y - 22 - len * 9}, 7, 7, LIGHT, ZLayer::B2, 2, 45);
            }
            m_fields->sx = m_fields->sy = 1.f;
        }

        syncLayerVisibility();
    }
};
