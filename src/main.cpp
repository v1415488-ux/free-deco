#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <set>
using namespace geode::prelude;

// 12 themes x 10 motifs = 120 styles
struct Theme { char const* name; ccColor3B line, light, body, back, bg; };
static Theme const THEMES[12] = {
    {"Amethyst", {215,180,255},{255,255,255},{75,45,105},{85,60,115},{35,22,48}},
    {"Concrete", {235,235,235},{255,255,255},{75,75,75},{105,105,105},{135,135,135}},
    {"Neon",     {0,255,255},  {255,0,200},  {15,25,60}, {30,60,110}, {8,8,28}},
    {"Hell",     {255,90,30},  {255,200,60}, {70,12,8},  {95,25,15},  {35,5,5}},
    {"Ice",      {200,240,255},{255,255,255},{45,95,150},{80,130,180},{30,60,100}},
    {"Forest",   {140,230,110},{225,255,170},{25,70,40}, {40,85,55},  {12,35,22}},
    {"Gold",     {255,210,80}, {255,250,200},{90,62,15}, {110,82,30}, {40,28,8}},
    {"Candy",    {255,160,210},{170,255,240},{145,60,115},{175,95,150},{80,35,70}},
    {"Ocean",    {60,190,255}, {120,255,220},{8,45,90},  {20,70,115}, {4,22,45}},
    {"Mono",     {255,255,255},{190,190,190},{0,0,0},    {45,45,45},  {12,12,12}},
    {"Toxic",    {170,255,30}, {240,255,150},{35,55,5},  {55,80,15},  {18,25,4}},
    {"Blood",    {230,30,60},  {255,140,140},{50,0,10},  {80,10,25},  {22,0,6}},
};
static char const* MOTIFS[10] = {"Core","Window","Pillar","Beam","Rivets","Rune","Slits","Bricks","Cross","Gem"};

// 20 shape styles + 2 styles inspired by famous levels
struct Style { char const* name; int motif, outline, top; };
static Style const STYLES[22] = {
    {"Classic",0,0,0}, {"Window",1,1,2}, {"Temple",2,5,3}, {"Factory",3,2,2}, {"Steel",4,3,1},
    {"Magic",5,4,0},   {"Cyber",6,2,1},  {"Castle",7,1,2}, {"Runic",5,3,3},   {"Crystal",9,0,0},
    {"Tech",3,3,1},    {"Ruins",7,2,0},  {"Shrine",2,4,3}, {"Laser",6,5,1},   {"Jewel",9,4,3},
    {"Cross",8,0,2},   {"Vault",4,1,3},  {"Glass",1,5,0},  {"Signal",0,2,1},  {"Fortress",8,1,2},
    {"Acheron-like",5,5,4}, {"Slaughter-like",8,3,5},
};
static Theme const ACHERON = {"", {255,40,40}, {255,190,170}, {18,0,4}, {75,5,12}, {28,0,5}};
static Theme const SLAUGHTER = {"", {235,225,220}, {200,0,20}, {45,0,6}, {90,12,18}, {8,0,0}};

static constexpr int SQUARE = 211, DECO_LAYER = 100;
static constexpr int LINE = 900, LIGHT = 901, BODY = 902, FAR_CH = 903, BG_CH = 1000;
using Cell = std::pair<int,int>;
static Cell cellOf(CCPoint p) { return { (int)std::lround((p.x - 15) / 30), (int)std::lround((p.y - 15) / 30) }; }
static unsigned hashCell(int x, int y) {
    unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
    return h ^ (h >> 13);
}

class $modify(DecoUI, EditorUI) {
    struct Fields { int style = 0; int color = 0; CCLabelBMFont* label = nullptr; };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto win = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({win.width / 2, win.height - 55});
        auto add = [&](char const* text, float x, SEL_MenuHandler fn) {
            auto spr = ButtonSprite::create(text);
            spr->setScale(.5f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, fn);
            btn->setPositionX(x);
            menu->addChild(btn);
        };
        add("<", -100, menu_selector(DecoUI::onPrev));
        add("Deco", -50, menu_selector(DecoUI::onApply));
        add(">", 0, menu_selector(DecoUI::onNext));
        add("Color", 55, menu_selector(DecoUI::onColor));
        add("Clear", 125, menu_selector(DecoUI::onClear));
        m_fields->label = CCLabelBMFont::create("", "bigFont.fnt");
        m_fields->label->setScale(.35f);
        m_fields->label->setPositionY(-20);
        menu->addChild(m_fields->label);
        this->addChild(menu, 100);
        shift(0);
        return true;
    }

    void shift(int d) {
        int st = (m_fields->style + d + 22) % 22;
        m_fields->style = st;
        auto color = st < 20 ? THEMES[m_fields->color].name : "own colors";
        auto text = fmt::format("{}/22 {} ({})", st + 1, STYLES[st].name, color);
        m_fields->label->setString(text.c_str());
    }
    void onPrev(CCObject*) { shift(-1); }
    void onNext(CCObject*) { shift(1); }
    void onColor(CCObject*) { m_fields->color = (m_fields->color + 1) % 12; shift(0); }

    void setChannel(int id, ccColor3B color) {
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        action->m_color = color;
        action->m_fromColor = color;
    }

    // removes everything on editor layer 100
    void onClear(CCObject*) {
        this->deselectAll();
        std::vector<GameObject*> old;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects))
            if (o->m_editorLayer == DECO_LAYER) old.push_back(o);
        for (auto o : old) m_editorLayer->removeObject(o, true);
    }

    // square piece: center, size in units (30 = one block), rotation
    void put(CCPoint c, float w, float h, int ch, ZLayer z, int order, float rot = 0) {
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

    void motif(int m, CCPoint c) {
        auto at = [&](float x, float y, float w, float h, int ch, float r = 0) {
            put({c.x + x, c.y + y}, w, h, ch, ZLayer::T1, ch == LIGHT ? 3 : 2, r);
        };
        switch (m) {
            case 0: at(0,0,12,12,LINE,45); at(0,0,8,8,BODY,45); at(0,0,3,3,LIGHT,45); break;
            case 1: at(0,0,16,18,LINE); at(0,0,13,15,BODY); at(0,0,1.5f,15,LINE); at(0,0,13,1.5f,LINE); break;
            case 2: at(0,0,8,22,LINE); at(0,0,5,22,BODY); at(0,11,14,3,LINE); at(0,-11,14,3,LINE); break;
            case 3: at(0,0,30,7,LINE); at(0,0,30,4,BODY); at(0,0,4,4,LIGHT,45); break;
            case 4: for (int x : {-8, 8}) for (int y : {-8, 8}) { at(x,y,4,4,LINE,45); at(x,y,1.5f,1.5f,LIGHT); } break;
            case 5: at(0,0,14,14,LINE,45); at(0,0,11,11,BODY,45); at(0,0,2,12,LIGHT); at(0,3,8,2,LIGHT); break;
            case 6: for (int x : {-7, 0, 7}) { at(x,0,3,18,LINE); at(x,0,1,14,LIGHT); } break;
            case 7: at(0,5,30,1,LINE); at(0,-5,30,1,LINE); at(-6,10,1,10,LINE); at(7,0,1,10,LINE); at(-3,-10,1,10,LINE); break;
            case 8: at(0,0,2,30,LINE,45); at(0,0,2,30,LINE,-45); at(0,0,7,7,BODY,45); at(0,0,3,3,LIGHT,45); break;
            default: at(0,0,15,15,LINE,45); at(0,0,11,11,LIGHT,45); at(0,0,6,6,BODY,45); break;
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
            // body from strips that get narrower to the tip
            for (int i = 0; i < 7; i++)
                top(0, -13 + i * 4, (26 - i * 4) * kx, 4.2f * ky, BODY, 1);
            float len = std::hypot(15 * kx, 30 * ky);
            float deg = std::atan2(30 * ky, 15 * kx) * 57.29578f;
            top(-7.5f, 0, len, 2, LINE, 4, -deg);
            top(7.5f, 0, len, 2, LINE, 4, deg);
            top(0, -14, 30 * kx, 2, LINE, 4);
            top(0, -5, 8 * kx, 8 * ky, LINE, 3, 45);
            top(0, -5, 4 * kx, 4 * ky, LIGHT, 5, 45);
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
                // portals: pillars, arches and crystals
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

    void onApply(CCObject*) {
        std::vector<GameObject*> blocks;
        std::set<Cell> picked, solid, used;
        auto consider = [&](GameObject* o) {
            // triggers are skipped
            if (!o || o->m_editorLayer == DECO_LAYER || (o->m_objectType == GameObjectType::Modifier && !isSpeed(o))) return;
            if (o->m_objectType == GameObjectType::Solid
                && (o->m_isNoTouch || !picked.insert(cellOf(o->getPosition())).second)) return;
            blocks.push_back(o);
        };
        if (m_selectedObject) consider(m_selectedObject);
        else if (m_selectedObjects) for (auto o : CCArrayExt<GameObject*>(m_selectedObjects)) consider(o);
        if (blocks.empty()) {
            FLAlertLayer::create("Free Deco", "Select some objects first.", "OK")->show();
            return;
        }
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o->m_editorLayer == DECO_LAYER) continue;
            used.insert(cellOf(o->getPosition()));
            if (o->m_objectType == GameObjectType::Solid) solid.insert(cellOf(o->getPosition()));
        }
        int s = m_fields->style;
        auto const& t = s == 20 ? ACHERON : s == 21 ? SLAUGHTER : THEMES[m_fields->color];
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
            auto open = [&](int dx, int dy) { return !solid.count({x + dx, y + dy}); };

            put(p, 30, 30, BODY, ZLayer::T1, 1);
            // 6 outline types, only on open sides
            int outline = STYLES[s].outline;
            for (auto [nx, ny] : {std::pair{0,1}, std::pair{0,-1}, std::pair{-1,0}, std::pair{1,0}})
                if (open(nx, ny)) edge(outline, p, nx, ny);

            if (h % 3 != 0) motif(STYLES[s].motif, p);

            // 4 kinds of top ornaments
            if (open(0,1) && h % (s < 20 ? 4 : 2) == 0) ornament(STYLES[s].top, p);
            // hanging chains
            if (open(0,-1) && h % 5 == 1) {
                int len = 2 + h % 3;
                for (int i = 0; i < len; i++)
                    put({p.x, p.y - 20 - i * 9}, 5, 5, FAR_CH, ZLayer::B2, 1, 45);
                put({p.x, p.y - 22 - len * 9}, 7, 7, LIGHT, ZLayer::B2, 2, 45);
            }
        }

        // fill empty space around the selection
        int x0 = lo.first - 3, x1 = hi.first + 3, y0 = std::max(0, lo.second - 3), y1 = hi.second + 3;
        if ((x1 - x0) * (y1 - y0) > 4000) {
            FLAlertLayer::create("Free Deco", "Area is too big for background. Select a smaller part.", "OK")->show();
            return;
        }
        for (int x = x0; x <= x1; x++) {
            float px = x * 30 + 15.f;
            if (x % 4 == 0) put({px, (y0 + y1) * 15 + 15.f}, 1.5f, (y1 - y0 + 1) * 30.f, FAR_CH, ZLayer::B4, 1);
            for (int y = y0; y <= y1; y++) {
                if (used.count({x, y})) continue;
                unsigned h = hashCell(x, y);
                CCPoint c = {px + (int)(h % 17) - 8, y * 30 + 15.f + (int)((h / 17) % 17) - 8};
                if (h % 11 == 0) {
                    put(c, 20, 20, FAR_CH, ZLayer::B3, 1, 45);
                    put(c, 16, 16, BG_CH, ZLayer::B3, 2, 45);
                    put(c, 5, 5, FAR_CH, ZLayer::B3, 3, 45);
                } else if (h % 7 == 0) {
                    put(c, 3, 3, LIGHT, ZLayer::B2, 1, 45);
                } else if (h % 13 == 0) {
                    put(c, 8, 45, FAR_CH, ZLayer::B3, 1);
                    put({c.x, c.y + 24}, 14, 4, FAR_CH, ZLayer::B3, 1);
                }
            }
        }
    }
};
