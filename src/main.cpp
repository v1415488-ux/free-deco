#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <set>
using namespace geode::prelude;

// 30 separate decor styles, each with its own shapes and colors
struct Theme { char const* name; ccColor3B line, light, body, back, bg; };
static Theme const THEMES[42] = {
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
};

static constexpr int SQUARE = 211, DECO_LAYER = 999;
static constexpr int LINE = 900, LIGHT = 901, BODY = 902, FAR_CH = 903, BG_CH = 904;
using Cell = std::pair<int,int>;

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

static ccColor3B hsv(float h, float s, float v) {
    auto f = [&](float n) {
        float k = std::fmod(n + h / 60.f, 6.f);
        return (int)(255 * (v - v * s * std::max(0.f, std::min({k, 4.f - k, 1.f}))));
    };
    return ccc3(f(5), f(3), f(1));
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

    void onToggle(CCObject*) {
        m_fields->panel->setVisible(!m_fields->panel->isVisible());
    }

    int themeIndex() {
        return m_fields->style / 6;
    }

    ccColor3B tint(ccColor3B c) {
        int kind = themeIndex() == 41 ? 0 : m_fields->style % 6;
        if (kind == 4) return ccc3(c.r / 2, c.g / 2, c.b * 3 / 4);
        if (kind == 5) return ccc3(255 - c.r, 255 - c.g, 255 - c.b);
        return c;
    }

    void preview() {
        m_fields->art->removeAllChildren();
        int s = themeIndex();

        auto back = CCLayerColor::create(
            ccc4(tint(THEMES[s].bg).r, tint(THEMES[s].bg).g, tint(THEMES[s].bg).b, 255),
            150, 90
        );
        back->setPosition({-30, -38});
        m_fields->art->addChild(back);

        m_fields->drawing = m_fields->art;

        for (int x = 0; x < 3; x++) {
            CCPoint p = {x * 30 + 15.f, 0};
            put(p, 30, 30, BODY, ZLayer::T1, 1);
            if (s != 41) depth(p, true, x == 2);
            drawStyle(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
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
    void onRandom(CCObject*) { shift(1 + std::rand() % 251); }

    void setChannel(int id, ccColor3B color) {
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        action->m_color = tint(color);
        action->m_fromColor = tint(color);
    }

    void onClear(CCObject*) {
        this->deselectAll();

        std::vector<GameObject*> old;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects))
            if (o && o->m_editorLayer == DECO_LAYER)
                old.push_back(o);

        for (auto o : old)
            m_editorLayer->removeObject(o, true);
    }

    void put(CCPoint c, float w, float h, int ch, ZLayer z, int order, float rot = 0) {
        if (m_fields->drawing) {
            auto const& t = THEMES[themeIndex()];
            ccColor3B col = tint(
                ch == LINE ? t.line :
                ch == LIGHT ? t.light :
                ch == BODY ? t.body :
                ch == FAR_CH ? t.back : t.bg
            );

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

    // Декор шипов оставлен без изменений.
    template <class Fn>
    static void spikeArt(int theme, Fn R) {
        auto D = [&](float x, float y, float size, int ch) {
            R(x, y, size, size, ch, 45.f);
        };
        auto line = [&](float x, float y, float w, float h, int ch, float r = 0) {
            R(x, y, w, h, ch, r);
        };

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

    // Остальная часть исходника: other(), edge(), ornament(), detail(),
    // drawStyle(), структуры Set и массив SETS — без изменений.
    // Верхние реальные объекты отключены в drawClassic() и onApply() ниже.

    // side: 0 = inside, 1 = above, -1 = below
    GameObject* item(int id, CCPoint p, float target, int side) {
        if (m_fields->drawing) return nullptr;

        auto obj = m_editorLayer->createObject(id, p, true);
        if (!obj) return nullptr;

        auto size = obj->getContentSize();
        float k = std::min(1.f, target / std::max(1.f, std::max(size.width, size.height)));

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

        if (obj->m_baseColor) obj->m_baseColor->m_colorID = LINE;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = LIGHT;

        return obj;
    }

    void drawClassic(int s, CCPoint p, unsigned h, bool U, bool D) {
        auto const& set = SETS[s];

        put(p, 30, 30, BODY, ZLayer::T1, 1);
        item(set.face, p, h % 3 ? 28.f : 20.f, 0);

        // Верхний объект set.top отключён.
        if (D && h % 3 == 0)
            item(set.hang, p, 30, -1);
    }

    // Остальные методы исходника остаются без изменений.

    void onApply(CCObject*) {
        if (m_editorLayer->m_currentLayer == 0) {
            FLAlertLayer::create("Free Deco", "Switch to a layer other than 0.", "OK")->show();
            return;
        }

        std::vector<GameObject*> blocks;
        std::set<Cell> picked, solid, used;

        auto consider = [&](GameObject* o) {
            if (!o || o->m_editorLayer == DECO_LAYER ||
                (o->m_objectType == GameObjectType::Modifier && !isSpeed(o)))
                return;

            if (o->m_objectType == GameObjectType::Solid &&
                (o->m_isNoTouch || !picked.insert(cellOf(o->getPosition())).second))
                return;

            blocks.push_back(o);
        };

        if (m_selectedObject)
            consider(m_selectedObject);
        else if (m_selectedObjects)
            for (auto o : CCArrayExt<GameObject*>(m_selectedObjects))
                consider(o);

        if (blocks.empty()) {
            FLAlertLayer::create("Free Deco", "Select some objects first.", "OK")->show();
            return;
        }

        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o->m_editorLayer == DECO_LAYER) continue;

            used.insert(cellOf(o->getPosition()));

            if (o->m_objectType == GameObjectType::Solid)
                solid.insert(cellOf(o->getPosition()));
        }

        int s = themeIndex();
        int kind = std::min(m_fields->style % 6, 3);
        bool modern = kind > 0;

        if (s == 41) {
            int v = m_fields->style % 6;
            kind = v == 0 ? 2 : v == 3 ? 3 : 1;
        }

        auto const& t = THEMES[s];

        setChannel(LINE, t.line);
        setChannel(LIGHT, t.light);
        setChannel(BODY, t.body);
        setChannel(FAR_CH, t.back);
        setChannel(BG_CH, t.bg);

        Cell lo = cellOf(blocks.front()->getPosition()), hi = lo;

        for (auto block : blocks) {
            auto p = block->getPosition();
            auto [x, y] = cellOf(p);

            lo = {std::min(lo.first, x), std::min(lo.second, y)};
            hi = {std::max(hi.first, x), std::max(hi.second, y)};

            if (block->m_objectType != GameObjectType::Solid) {
                other(block);
                continue;
            }

            unsigned h = hashCell(x, y);

            auto open = [&](int dx, int dy) {
                return !solid.count({x + dx, y + dy});
            };

            if (s != 41)
                depth(p, open(0,-1), open(1,0));

            if (modern || s == 41) {
                put(p, 30, 30, BODY, ZLayer::T1, 1);
                drawStyle(
                    s, p, h,
                    open(0,1), open(0,-1),
                    open(-1,0), open(1,0)
                );
            } else {
                drawClassic(s, p, h, open(0,1), open(0,-1));
                detail(
                    s, p, h,
                    open(0,1), open(0,-1),
                    open(-1,0), open(1,0),
                    false, 6
                );
            }

            // Detailed and Glow: real objects over the modern base.
            if (kind >= 2) {
                if (h % 3 == 0)
                    item(SETS[s].face, p, 16, 0);

                // Верхний объект SETS[s].top отключён.

                if (open(0,-1) && h % 3 == 1)
                    item(SETS[s].hang, p, 30, -1);
            }

            // Hanging chains
            if (modern && (s == 7 || s == 20 || s == 23) &&
                open(0,-1) && h % 4 == 1) {
                int len = 2 + h % 3;

                for (int i = 0; i < len; i++)
                    put({p.x, p.y - 20 - i * 9}, 5, 5, FAR_CH, ZLayer::B2, 1, 45);

                put({p.x, p.y - 22 - len * 9}, 7, 7, LIGHT, ZLayer::B2, 2, 45);
            }
        }

        syncLayerVisibility();
    }
};
