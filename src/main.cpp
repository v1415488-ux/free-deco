#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/utils/cocos.hpp>
#include <set>
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace geode::prelude;

// ============================================================
// ФИКС: ZLayer в Geode — вложенный enum GameObject.
// Делаем алиас, чтобы код ниже не зависел от версии Geode.
// ============================================================
using ZLayer = GameObject::ZLayer;

// ============================================================
// ТЕМЫ
// ============================================================
struct Theme {
    char const* name;
    ccColor3B line, light, body, back, bg;
};

static Theme const THEMES[] = {
    {"Amethyst",    {215,180,255}, {255,255,255}, {75,45,105},  {85,60,115},   {35,22,48}},
    {"Cosmic",      {143,168,255}, {255,233,255}, {20,16,58},   {59,42,122},   {5,3,26}},
    {"Lava",        {255,106,0},   {255,224,102}, {42,10,5},    {107,26,8},    {28,5,2}},
    {"Ice",         {200,244,255}, {255,255,255}, {63,127,192}, {90,154,208},  {29,63,110}},
    {"Jungle",      {95,208,74},   {216,255,106}, {31,61,24},   {46,90,40},    {12,32,16}},
    {"Temple",      {224,184,96},  {255,240,176}, {107,74,34},  {122,90,48},   {42,28,10}},
    {"Circuit",     {0,224,138},   {176,255,216}, {6,42,34},    {13,74,58},    {2,21,18}},
    {"Castle",      {192,198,208}, {255,211,106}, {74,79,92},   {88,94,112},   {32,36,46}},
    {"Candy",       {255,122,192}, {184,255,240}, {208,80,143}, {185,104,156}, {106,42,88}},
    {"Ocean",       {63,208,255},  {192,255,240}, {10,58,106},  {18,89,138},   {4,32,60}},
    {"Industrial",  {255,196,0},   {255,255,255}, {58,58,58},   {85,85,85},    {30,30,30}},
    {"Sakura",      {255,176,208}, {255,255,255}, {106,48,80},  {138,74,106},  {46,20,36}},
    {"Desert",      {240,200,120}, {255,244,204}, {168,116,58}, {184,138,80},  {90,58,24}},
    {"Toxic",       {170,255,0},   {240,255,144}, {36,56,0},    {58,90,8},     {16,26,0}},
    {"Steampunk",   {201,138,75},  {255,224,160}, {61,38,20},   {92,60,32},    {28,16,8}},
    {"Void",        {106,76,255},  {224,216,255}, {5,2,12},     {28,16,56},    {0,0,0}},
    {"Neon",        {0,255,255},   {255,0,204},   {10,10,32},   {32,48,106},   {4,4,26}},
    {"Snow",        {255,255,255}, {191,232,255}, {143,180,216},{122,160,200}, {58,90,128}},
    {"Blood",       {255,32,56},   {255,154,154}, {58,0,8},     {96,10,24},    {22,0,4}},
    {"Forest",      {143,224,112}, {255,240,154}, {58,40,20},   {28,74,36},    {10,36,18}},
    {"Gothic",      {184,168,200}, {255,64,112},  {22,18,30},   {48,40,64},    {10,8,16}},
    {"Matrix",      {0,255,65},    {176,255,176}, {0,24,0},     {0,64,16},     {0,8,0}},
    {"Sunset",      {255,208,96},  {255,240,192}, {176,64,90},  {138,58,112},  {58,24,72}},
    {"Crypt",       {154,176,154}, {208,255,128}, {42,50,44},   {56,68,58},    {16,22,15}},
    {"Clouds",      {255,255,255}, {255,246,192}, {156,200,240},{192,224,255}, {90,144,208}},
    {"Honey",       {255,194,26},  {255,243,160}, {168,100,0},  {184,122,16},  {74,42,0}},
    {"Retro",       {255,79,216},  {255,230,0},   {42,16,96},   {64,32,138},   {18,8,48}},
    {"Marble",      {244,244,244}, {212,175,55},  {184,188,196},{138,142,152}, {58,60,68}},
    {"Thunder",     {255,240,0},   {255,255,255}, {26,32,56},   {48,58,96},    {10,14,28}},
    {"Royal",       {255,215,0},   {255,255,255}, {58,10,90},   {88,32,122},   {26,4,48}},
    {"Acheron-like",{232,220,220}, {255,255,255}, {62,48,52},   {24,17,20},    {82,58,60}},
    {"Snow Deluxe", {245,252,255}, {170,230,255}, {74,108,150}, {36,62,100},   {104,146,190}},
    {"Cyberpunk",   {255,0,170},   {0,255,255},   {28,8,56},    {48,16,96},    {8,4,24}},
    {"Autumn",      {255,140,40},  {255,220,120}, {96,40,8},    {128,64,16},   {42,20,6}},
    {"Emerald",     {40,255,140},  {180,255,220}, {8,64,40},    {16,96,60},    {4,28,18}},
    {"Obsidian",    {220,220,220}, {255,255,255}, {18,18,22},   {40,40,48},    {6,6,10}},
    {"Coral",       {255,120,110}, {255,220,210}, {120,40,40},  {150,60,56},   {50,18,18}},
    {"Mint",        {120,255,200}, {240,255,250}, {30,90,70},   {50,130,100},  {12,40,30}},
    {"Magma",       {255,80,40},   {255,200,120}, {48,12,8},    {90,24,12},    {20,6,4}},
    {"Cobalt",      {80,160,255},  {220,240,255}, {12,32,88},   {24,56,128},   {4,12,40}},
    {"Midnight",    {140,140,255}, {255,255,255}, {8,8,40},     {20,20,80},    {2,2,14}},
    {"Frost",       {200,240,255}, {255,255,255}, {60,100,140}, {90,140,180},  {20,50,80}},
};

static constexpr int SQUARE = 211;
static constexpr int DECO_LAYER = 100;

static constexpr int LINE   = 900;
static constexpr int LIGHT  = 901;
static constexpr int BODY   = 902;
static constexpr int FAR_CH = 903;
static constexpr int BG_CH  = 1000;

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

// HSV → RGB (h 0..360, s/v 0..1)
static ccColor3B hsv(float h, float s, float v) {
    h = std::fmod(h, 360.f);
    if (h < 0) h += 360.f;
    float c = v * s;
    float x = c * (1.f - std::fabs(std::fmod(h / 60.f, 2.f) - 1.f));
    float m = v - c;
    float r = 0, g = 0, b = 0;
    if (h < 60)       { r = c; g = x; }
    else if (h < 120) { r = x; g = c; }
    else if (h < 180) { g = c; b = x; }
    else if (h < 240) { g = x; b = c; }
    else if (h < 300) { r = x; b = c; }
    else              { r = c; b = x; }
    return ccc3(
        (GLubyte)((r + m) * 255),
        (GLubyte)((g + m) * 255),
        (GLubyte)((b + m) * 255)
    );
}

// ============================================================
// ХЕЛПЕР: проверка типа объекта без прямой ссылки на AnimatedHazard
// (в некоторых версиях Geode этого enum-значения может не быть)
// ============================================================
static bool isHazardType(GameObject* o) {
    if (!o) return false;
    auto t = o->m_objectType;
    if (t == GameObjectType::Hazard) return true;
#ifdef GEODE_HAS_ANIMATED_HAZARD
    if (t == GameObjectType::AnimatedHazard) return true;
#endif
    return false;
}

class $modify(DecoUI, EditorUI) {
    struct Fields {
        int style = 0;
        bool bg = false;
        bool customColor = false;
        float hue = 200.f, sat = .8f, val = .9f;
        CCNode* panel = nullptr;
        CCNode* art = nullptr;
        CCNode* drawing = nullptr;
        CCLabelBMFont* label = nullptr;
        CCLabelBMFont* colorLabel = nullptr;
        CCLayerColor* colorSwatch = nullptr;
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
        button(open, "Free Deco", {95, cy - 10}, .6f, menu_selector(DecoUI::onToggle));
        this->addChild(open, 100);

        auto panel = CCNode::create();
        auto back = CCLayerColor::create(ccc4(20, 14, 40, 235), 340, 240);
        back->setPosition({cx - 170, cy - 120});
        panel->addChild(back);

        auto art = CCNode::create();
        art->setPosition({cx - 45, cy + 30});
        panel->addChild(art, 1);

        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setScale(.4f);
        label->setPosition({cx, cy + 98});
        panel->addChild(label, 2);

        auto colorLabel = CCLabelBMFont::create("Color: OFF", "bigFont.fnt");
        colorLabel->setScale(.35f);
        colorLabel->setPosition({cx, cy + 78});
        panel->addChild(colorLabel, 2);

        auto swatch = CCLayerColor::create(ccc4(255, 255, 255, 255), 40, 12);
        swatch->setPosition({cx + 110, cy + 74});
        panel->addChild(swatch, 3);

        auto menu = CCMenu::create();
        menu->setPosition({cx, cy});
        button(menu, "<",      {-145, 20},  .7f, menu_selector(DecoUI::onPrev));
        button(menu, ">",      {145, 20},   .7f, menu_selector(DecoUI::onNext));
        button(menu, "-10",    {-110, -45}, .6f, menu_selector(DecoUI::onBack10));
        button(menu, "Random", {0, -45},    .6f, menu_selector(DecoUI::onRandom));
        button(menu, "+10",    {110, -45},  .6f, menu_selector(DecoUI::onNext10));
        button(menu, "Deco",   {-105, -82}, .7f, menu_selector(DecoUI::onApply));
        button(menu, "Clear",  {0, -82},    .7f, menu_selector(DecoUI::onClear));
        button(menu, "Color",  {105, -82},  .7f, menu_selector(DecoUI::onColorToggle));
        button(menu, "Pop",    {-105, -110},.7f, menu_selector(DecoUI::onPop));
        button(menu, "H-",     {-35, -110}, .6f, menu_selector(DecoUI::onHueMinus));
        button(menu, "H+",     {35, -110},  .6f, menu_selector(DecoUI::onHuePlus));
        button(menu, "S-",     {-105, -138},.6f, menu_selector(DecoUI::onSatMinus));
        button(menu, "S+",     {-35, -138}, .6f, menu_selector(DecoUI::onSatPlus));
        button(menu, "V-",     {35, -138},  .6f, menu_selector(DecoUI::onValMinus));
        button(menu, "V+",     {105, -138}, .6f, menu_selector(DecoUI::onValPlus));
        button(menu, "X",      {145, 20},   .7f, menu_selector(DecoUI::onToggle));
        panel->addChild(menu, 3);

        panel->setVisible(false);
        this->addChild(panel, 200);

        m_fields->panel = panel;
        m_fields->art = art;
        m_fields->label = label;
        m_fields->colorLabel = colorLabel;
        m_fields->colorSwatch = swatch;

        shift(0);
        return true;
    }

    void onToggle(CCObject*) {
        m_fields->panel->setVisible(!m_fields->panel->isVisible());
    }

    void onBackground(CCObject*) {
        FLAlertLayer::create("Free Deco", "Background disabled.", "OK")->show();
    }

    int themeIndex() {
        int st = m_fields->style;
        return st < 240 ? st / 6 : 40 + st - 240;
    }

    ccColor3B baseTint(ccColor3B c) {
        if (m_fields->customColor) {
            float bright = (c.r + c.g + c.b) / (3.f * 255.f);
            float v = std::clamp(m_fields->val * (0.55f + 0.45f * bright), 0.f, 1.f);
            float s = std::clamp(m_fields->sat * (0.6f + 0.4f * bright), 0.f, 1.f);
            return hsv(m_fields->hue, s, v);
        }
        int kind = m_fields->style < 240 ? m_fields->style % 6 : 0;
        if (kind == 4) return ccc3(c.r / 2, c.g / 2, c.b * 3 / 4);
        if (kind == 5) return ccc3(255 - c.r, 255 - c.g, 255 - c.b);
        return c;
    }

    void updateSwatch() {
        if (!m_fields->colorSwatch) return;
        auto col = hsv(m_fields->hue, m_fields->sat, m_fields->val);
        m_fields->colorSwatch->setColor(col);
        if (m_fields->colorLabel) {
            std::string text = m_fields->customColor
                ? fmt::format("Color: ON  H{} S{} V{}",
                              (int)m_fields->hue,
                              (int)(m_fields->sat * 100),
                              (int)(m_fields->val * 100))
                : std::string("Color: OFF");
            m_fields->colorLabel->setString(text.c_str());
        }
    }

    void preview() {
        m_fields->art->removeAllChildren();
        int s = themeIndex();
        auto bg = baseTint(THEMES[s].bg);
        auto back = CCLayerColor::create(ccc4(bg.r, bg.g, bg.b, 255), 150, 90);
        back->setPosition({-30, -38});
        m_fields->art->addChild(back);

        m_fields->drawing = m_fields->art;
        for (int x = 0; x < 3; x++) {
            CCPoint p = {x * 30 + 15.f, 0};
            put(p, 30, 30, BODY, ZLayer::T1, 1);
            if (s < 40) depth(p, true, x == 2);
            if (s >= 40) deluxe(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
            else drawStyle(s, p, hashCell(x + 2, 3), true, true, x == 0, x == 2);
        }
        m_fields->drawing = nullptr;
        updateSwatch();
    }

    void shift(int d) {
        static char const* KINDS[6] = {"Objects", "Modern", "Detailed", "Glow", "Dusk", "Invert"};
        int st = (m_fields->style + d % 242 + 242) % 242;
        m_fields->style = st;
        auto text = fmt::format("{}/242 {} {}",
                                st + 1,
                                THEMES[themeIndex()].name,
                                st < 240 ? KINDS[st % 6] : "Deluxe");
        m_fields->label->setString(text.c_str());
        preview();
    }

    void onPrev(CCObject*)   { shift(-1); }
    void onNext(CCObject*)   { shift(1); }
    void onBack10(CCObject*) { shift(-10); }
    void onNext10(CCObject*) { shift(10); }
    void onRandom(CCObject*) { shift(1 + std::rand() % 241); }
    void onPop(CCObject*)    { shift(1 + std::rand() % 241); }

    void onColorToggle(CCObject*) {
        m_fields->customColor = !m_fields->customColor;
        updateSwatch();
        preview();
    }

    void onHueMinus(CCObject*) {
        m_fields->hue -= 15.f;
        if (m_fields->hue < 0) m_fields->hue += 360.f;
        updateSwatch();
        preview();
    }
    void onHuePlus(CCObject*) {
        m_fields->hue += 15.f;
        if (m_fields->hue >= 360.f) m_fields->hue -= 360.f;
        updateSwatch();
        preview();
    }
    void onSatMinus(CCObject*) {
        m_fields->sat = std::max(0.f, m_fields->sat - .05f);
        updateSwatch();
        preview();
    }
    void onSatPlus(CCObject*) {
        m_fields->sat = std::min(1.f, m_fields->sat + .05f);
        updateSwatch();
        preview();
    }
    void onValMinus(CCObject*) {
        m_fields->val = std::max(.1f, m_fields->val - .05f);
        updateSwatch();
        preview();
    }
    void onValPlus(CCObject*) {
        m_fields->val = std::min(1.f, m_fields->val + .05f);
        updateSwatch();
        preview();
    }

    // ФИКС: защита от nullptr
    void setChannel(int id, ccColor3B color) {
        if (!m_editorLayer) return;
        if (!m_editorLayer->m_levelSettings) return;
        if (!m_editorLayer->m_levelSettings->m_effectManager) return;
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        if (!action) return;
        action->m_color     = baseTint(color);
        action->m_fromColor = baseTint(color);
    }

    void onClear(CCObject*) {
        this->deselectAll();
        std::vector<GameObject*> old;
        for (auto o : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (o->m_editorLayer == DECO_LAYER) old.push_back(o);
        }
        for (auto o : old) m_editorLayer->removeObject(o, true);
    }

    void put(CCPoint c, float w, float h, int ch, ZLayer z, int order, float rot = 0) {
        if (m_fields->drawing) {
            auto const& t = THEMES[themeIndex()];
            ccColor3B raw = ch == LINE  ? t.line
                          : ch == LIGHT ? t.light
                          : ch == BODY  ? t.body
                          : ch == FAR_CH? t.back
                          : t.bg;
            auto col = baseTint(raw);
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
        if (obj->m_baseColor)   obj->m_baseColor->m_colorID   = ch;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = ch;
    }

    template <class Fn>
    static void spikeArt(int theme, Fn R) {
        auto D = [&](float x, float y, float size, int ch) { R(x, y, size, size, ch, 45.f); };
        auto line = [&](float x, float y, float w, float h, int ch, float r = 0) { R(x, y, w, h, ch, r); };
        {
            auto R = line;
            switch (theme % 32) {
                case 0:  D(0,-7,6,LIGHT); D(-5,-10,3,LINE); D(5,-10,3,LINE); break;
                case 1:  D(0,-6,7,LINE); R(0,-6,15,1,LIGHT,-25); D(0,4,2,LIGHT); break;
                case 2:  R(-2,-9,1.5f,9,LINE,30); R(1,-3,1.5f,9,LIGHT,-30); R(-1,3,1.5f,7,LINE,30); break;
                case 3:  for(int i=0;i<3;i++) R(0,-6,1.2f,11,LIGHT,i*60); break;
                case 4:  R(0,-4,1.5f,18,LINE); R(-3,-6,7,1.5f,LINE,35); R(3,-2,6,1.5f,LINE,-35); break;
                case 5:  R(0,-10,16,2,LINE); R(0,-6,11,2,LINE); R(0,-2,7,2,LINE); D(0,4,3,LIGHT); break;
                case 6:  R(0,-6,1.2f,14,LINE); R(-3,-9,6,1.2f,LINE); D(-6,-9,3,LIGHT); D(0,2,3,LIGHT); break;
                case 7:  R(0,-10,18,1,LINE); R(0,-4,11,1,LINE); R(-3,-7,1,6,LINE); R(3,-12,1,4,LINE); R(0,-1,1,6,LINE); break;
                case 8:  R(0,-10,17,2.5f,LIGHT); R(0,-4,11,2.5f,LINE); R(0,2,6,2.5f,LIGHT); break;
                case 9:  for(int x:{-6,0,6}) R(x,-9,7,1.5f,LINE,x==0?-20:20); D(0,-1,3,LIGHT); break;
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
            CCPoint c = {
                p.x + x * std::cos(a) - y * std::sin(a),
                p.y + x * std::sin(a) + y * std::cos(a)
            };
            put(c, w, h, ch, ZLayer::B1, ch == LIGHT ? 3 : 2, o->getRotation() + r);
        };

        bool hazard = isHazardType(o);

        if (hazard && (o->m_objectRadius > 0 || type != GameObjectType::Hazard)) {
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
                CCPoint c = {
                    p.x + x * std::cos(a) - y * std::sin(a),
                    p.y + x * std::sin(a) + y * std::cos(a)
                };
                put(c, w, h, ch, ZLayer::T1, order, o->getRotation() + r * flip);
            };
            bool clean = m_fields->style < 240 && m_fields->style % 6 == 1;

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
                    case 0: {
                        in(-4.2f, -3, 1, 19, LIGHT, 26.6f);
                        in( 4.2f, -3, 1, 19, LIGHT, -26.6f);
                        in(0, -11.5f, 17, 1, LIGHT);
                        break;
                    }
                    case 1: {
                        for (int i = 0; i < 6; i++)
                            in(5.5f - i, -12 + i * 4, 11 - i * 2.f, 4, FAR_CH);
                        break;
                    }
                    case 2: {
                        for (int k = 0; k < 3; k++) {
                            float y = -10 + k * 6.f, w = 9 - k * 2.5f;
                            in(-w / 2, y, w, 1.4f, FAR_CH, 30);
                            in( w / 2, y, w, 1.4f, FAR_CH, -30);
                        }
                        break;
                    }
                    case 3: {
                        for (int k = 0; k < 4; k++)
                            in(0, -11 + k * 6.f, 21 - k * 6.f, 2.4f, FAR_CH);
                        break;
                    }
                    case 4: {
                        in(-9, -11, 3.5f, 3.5f, LIGHT, 45);
                        in( 9, -11, 3.5f, 3.5f, LIGHT, 45);
                        in(0, 7, 3, 3, LIGHT, 45);
                        break;
                    }
                    case 5: {
                        in(0, -3, 3.5f, 22, FAR_CH);
                        in(0, -3, 1, 22, LINE);
                        break;
                    }
                    case 6: {
                        in(0, -6, 13, 13, FAR_CH, 45);
                        in(0, -6, 10, 10, BODY, 45);
                        break;
                    }
                    default: {
                        for (int k = 0; k < 4; k++)
                            for (int side : {-1, 1})
                                in(side * (9 - k * 2.2f), -11 + k * 4.4f, 1.8f, 1.8f, LIGHT, 45);
                        break;
                    }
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
                    at(std::cos(ang) * radius, std::sin(ang) * radius, size2, size2,
                       i % 3 == 0 ? LIGHT : LINE, 45);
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
            CCPoint c = {
                p.x + nx * (15 - in) + (ny ? along : 0),
                p.y + ny * (15 - in) + (nx ? along : 0)
            };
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
            case 0: {
                for (int i : {-1, 0, 1}) {
                    float size = i ? 7.f : 11.f;
                    at(i * 8, 1, size, size, LINE, 45);
                    at(i * 8, 1, size * .45f, size * .45f, LIGHT, 45);
                }
                break;
            }
            case 1: {
                at(0, 10, 2, 20, LINE);
                at(0, 13, 12, 1.5f, LINE);
                at(0, 22, 6, 6, LIGHT, 45);
                break;
            }
            case 2: {
                for (int x : {-10, 10}) {
                    at(x, 5, 8, 10, BODY);
                    at(x, 11, 10, 2.5f, LINE);
                    at(x, 5, 2, 5, LIGHT);
                }
                break;
            }
            case 4: {
                for (int i : {-1, 1}) {
                    at(i * 7, 7, 4, 16, LINE, i * 20);
                    at(i * 12, 17, 2.5f, 10, LIGHT, i * 40);
                }
                at(0, 6, 9, 9, BODY, 45);
                at(0, 6, 4, 4, LIGHT, 45);
                break;
            }
            case 5: {
                at(0, 9, 3, 18, LINE);
                at(5, 18, 12, 3, LINE);
                at(10, 14, 3, 8, LIGHT);
                for (int x : {-9, 9})
                    at(x, 4, 2.5f, 10, LINE, x > 0 ? -30 : 30);
                break;
            }
            default: {
                at(-9, 5, 2, 10, LINE);
                at( 9, 5, 2, 10, LINE);
                at(-5, 12, 11, 2, LINE, -35);
                at( 5, 12, 11, 2, LINE,  35);
                at(0, 8, 5, 5, LIGHT, 45);
                break;
            }
        }
    }

    void drawStyle(int s, CCPoint p, unsigned h, bool U, bool D, bool Lf, bool Rt) {
        int order = 2;
        auto R = [&](float x, float y, float w, float hh, int ch, float rot = 0) {
            put({p.x + x, p.y + y}, w, hh, ch, ZLayer::T1, order++, rot);
        };
        auto G = [&](float x, float y, float size, int ch) {
            R(x, y, size, size, ch, 45);
        };
        auto F = [&](float in, float t, int ch) {
            if (U)  R(0, 15 - in, 30, t, ch);
            if (D)  R(0, in - 15, 30, t, ch);
            if (Lf) R(in - 15, 0, t, 30, ch);
            if (Rt) R(15 - in, 0, t, 30, ch);
        };
        switch (s % 32) {
            case 0: {
                F(1,2,LINE); G(-5,-3,9,LINE); G(5,3,7,LIGHT); G(4,-7,4,LINE);
                if(U){ R(-6,19,5,12,LINE,-20); R(1,21,6,16,LIGHT,0); R(8,18,4,10,LINE,25); }
                break;
            }
            case 1: {
                F(0,1,FAR_CH); R(0,0,12,12,LINE,0); R(0,0,12,12,LINE,45);
                R(0,0,7,7,BODY,20); R(0,0,23,1.5f,LIGHT,-25);
                G(-9,9,3,LIGHT); G(10,-10,2,LIGHT); G(8,9,1.5f,LINE);
                if(U){ G(-7,22,5,LIGHT); G(9,28,3,LINE); }
                break;
            }
            case 2: {
                R(-6,4,2,16,LINE,35); R(2,-3,2,14,LINE,-50); R(8,6,1.5f,11,LIGHT,20);
                if(U){ R(0,13,30,5,LINE); R(-7,17,8,3,LIGHT); }
                if(D){ R(-6,-18,3,9,LINE); R(5,-21,4,14,LINE); G(5,-30,4,LIGHT); }
                break;
            }
            case 3: {
                F(1,1,LIGHT);
                for(int i=0;i<3;i++) R(0,0,1.5f,20,LINE,i*60);
                G(0,0,5,LIGHT);
                if(D) for(int x:{-9,0,9}){ R(x,-18,5,6,LINE); R(x,-23,2.5f,6,LIGHT); }
                break;
            }
            case 4: {
                R(-6,0,3,30,FAR_CH,15); R(7,0,2,30,FAR_CH,-25);
                G(-7,6,8,LINE); G(-3,-7,7,LINE); G(8,3,6,LIGHT);
                if(U) for(int x:{-9,-2,7}) R(x,19,3,11,LINE,x*4);
                if(D){ R(4,-25,2,20,FAR_CH); G(4,-36,7,LINE); }
                break;
            }
            case 5: {
                F(0,3,LINE); R(0,-6,20,4,LINE); R(0,-1,14,4,LINE); R(0,4,8,4,LINE); G(0,10,5,LIGHT);
                if(U){ R(0,17,26,4,LINE); R(0,21,16,4,BODY); R(0,25,8,4,LINE); }
                break;
            }
            case 6: {
                F(1,1,FAR_CH); R(-7,5,16,1.5f,LINE); R(1,0,1.5f,11,LINE); R(8,-6,14,1.5f,LINE);
                R(-9,-8,8,8,LINE); R(-9,-8,5,5,BODY);
                R(-15,5,3,3,LIGHT); R(1,5,4,4,LIGHT,45); R(14,-6,3,3,LIGHT);
                break;
            }
            case 7: {
                for(int y:{-7,3}) R(0,y,30,1,FAR_CH);
                R(-6,8,1,10,FAR_CH); R(6,-2,1,10,FAR_CH);
                if(h%2){ R(0,-2,8,12,FAR_CH); R(0,4,6,6,FAR_CH,45); R(0,-2,4,10,LIGHT); }
                if(U) for(int x:{-10,10}){ R(x,19,9,9,BODY); R(x,23,11,2,LINE); }
                break;
            }
            case 8: {
                for(int x:{-9,0,9}) R(x,0,4,24,LINE,30);
                F(0,2,LIGHT);
                if(U){ R(0,12,30,6,LIGHT); for(int x:{-9,1,10}) R(x,8,5,5,LIGHT,45); G(0,19,7,LINE); }
                break;
            }
            case 9: {
                for(int y:{-6,4}) for(int x:{-10,0,10})
                    R(x,y+(x?0:3),11,2,LINE,x<0?-18:x>0?18:0);
                G(8,10,4,LIGHT); G(-6,-11,3,LIGHT);
                if(U){ G(-5,21,5,FAR_CH); G(4,29,3,LIGHT); }
                break;
            }
            case 10: {
                F(0,2,FAR_CH); R(0,0,30,11,LINE);
                for(int x:{-10,0,10}) R(x,0,4,14,BODY,45);
                for(int x:{-10,10}) for(int y:{-10,10}) R(x,y,3,3,LIGHT,45);
                break;
            }
            case 11: {
                R(-2,-4,2,28,FAR_CH,50);
                for(int i=0;i<5;i++)
                    R(3+6*std::cos(i*1.2566f),3+6*std::sin(i*1.2566f),5,5,LINE,i*72+45);
                G(3,3,4,LIGHT); G(-8,-8,6,LINE);
                if(U){ G(-8,22,4,LINE); G(7,19,3,LIGHT); }
                break;
            }
            case 12: {
                F(1,1,LINE); G(0,5,9,LIGHT);
                for(int i=0;i<4;i++) R(0,5,1,18,LINE,i*45+22);
                G(0,5,6,BODY);
                R(-7,-9,16,3,LINE,12); R(8,-9,15,3,LINE,-14);
                break;
            }
            case 13: {
                G(-6,-4,9,LINE); G(-6,-4,6,BODY); G(7,5,6,LIGHT); G(3,-9,3,LINE);
                if(U){ R(0,13,30,4,LINE); for(int x:{-8,6}) G(x,17,6,LINE); }
                if(D) for(int x:{-8,3,10}){ R(x,-18,3,6+(x&3)*2,LINE); R(x,-23,4,4,LIGHT,45); }
                break;
            }
            case 14: {
                R(0,10,30,4,LINE); R(0,-11,30,3,FAR_CH);
                for(int i=0;i<4;i++) R(0,-1,18,4,LINE,i*45);
                R(0,-1,11,11,LINE,22); R(0,-1,7,7,BODY,45); G(0,-1,3,LIGHT);
                R(-10,10,3,7,LIGHT); R(10,10,3,7,LIGHT);
                break;
            }
            case 15: {
                for(int i=0;i<4;i++) R(0,0,26-i*6,26-i*6,i%2?BODY:LINE,i*15);
                G(0,0,3,LIGHT);
                if(U){ R(-6,23,4,4,LINE,30); R(7,31,3,3,FAR_CH,10); }
                break;
            }
            case 16: {
                F(1,3,LINE); F(5,1,LIGHT);
                R(-3,0,2,14,LIGHT,35); R(4,0,2,14,LINE,35);
                break;
            }
            case 17: {
                F(1,1,LINE); G(-6,-3,3,LIGHT); G(6,3,2,LIGHT);
                if(U){
                    R(0,13,32,7,LINE);
                    for(int x:{-9,0,9}) R(x,16,8,8,LINE,45);
                    R(2,15,12,2,LIGHT);
                }
                break;
            }
            case 18: {
                F(0,2,FAR_CH);
                for(int x:{-7,0,7}){ R(x,0,2.5f,22,LINE,35); R(x,0,1,12,LIGHT,35); }
                if(U) for(int x:{-9,0,9}){ R(x,18,3,10,LINE,x*2); G(x+x*.2f,24,2,LIGHT); }
                break;
            }
            case 19: {
                for(int x:{-8,2,11}) R(x,0,1.5f,30,FAR_CH);
                R(-3,4,6,6,FAR_CH,45); G(6,-6,3,LIGHT);
                if(U){
                    R(0,13,30,6,LINE);
                    for(int x=-12;x<=12;x+=6) R(x,18,2,7,LINE,x*2);
                }
                break;
            }
            case 20: {
                R(-6,-5,2,18,LINE); R(6,-5,2,18,LINE);
                R(-3,7,10,2,LINE,-50); R(3,7,10,2,LINE,50);
                R(0,-3,1.5f,16,LIGHT); R(0,1,10,1.5f,LIGHT);
                if(U){ R(0,22,3,14,LINE); G(0,31,5,LIGHT); R(0,23,11,2,LINE); }
                break;
            }
            case 21: {
                for(int x=-10;x<=10;x+=5) for(int y=-11;y<=11;y+=5){
                    unsigned n = h*(x+31)*(y+57);
                    if(n%3) R(x,y,1.5f,3,n%7?LINE:LIGHT);
                }
                break;
            }
            case 22: {
                R(0,0,30,9,FAR_CH); G(0,2,15,LINE); G(0,2,9,LIGHT);
                for(int y:{-10,-6,-2}) R(0,y,30,2,BODY);
                F(0,1,LINE);
                break;
            }
            case 23: {
                R(0,-2,14,18,FAR_CH); R(0,7,10,10,FAR_CH,45);
                R(0,1,2,13,LINE); R(0,4,8,2,LINE);
                R(-8,-10,7,4,LIGHT,20); R(9,9,1,12,LINE,40);
                if(U) for(int x:{-8,9}) R(x,17,7,4,LIGHT,x*2);
                break;
            }
            case 24: {
                R(0,-3,20,9,LINE); R(-5,2,9,9,LINE,45); R(4,4,12,12,LINE,45); R(0,-4,16,5,LIGHT);
                if(U) for(int x:{-9,0,9}) R(x,14,10,10,LINE,45);
                break;
            }
            case 25: {
                for(int i=0;i<3;i++){
                    float x = i==2 ? 6 : -6, y = i==0 ? 7 : i==1 ? -7 : 0;
                    for(int k=0;k<3;k++) R(x,y,13,7.5f,LINE,k*60);
                    for(int k=0;k<3;k++) R(x,y,10,5.8f,i==2?LIGHT:BODY,k*60);
                }
                if(D){ R(3,-19,3,10,LINE); G(3,-25,5,LIGHT); }
                break;
            }
            case 26: {
                F(0,3,LINE);
                for(int x=-6;x<=6;x+=6) for(int y=-6;y<=6;y+=6)
                    if((x+y)%12==0) R(x,y,6,6,LIGHT);
                    else            R(x,y,6,6,FAR_CH);
                break;
            }
            case 27: {
                R(0,0,30,30,LINE);
                R(-4,3,1,32,FAR_CH,40);
                R(5,-4,.8f,20,BODY,-30);
                R(8,7,.8f,13,FAR_CH,65);
                F(1,2,LIGHT); F(5,.8f,LIGHT);
                if(U){ R(0,17,32,3,LIGHT); R(0,20,26,3,LINE); }
                break;
            }
            case 28: {
                F(1,1,FAR_CH);
                R(2,7,5,14,LINE,35); R(0,0,13,4,LINE,10); R(-2,-7,4,14,LINE,35);
                R(1,6,1.5f,11,LIGHT,35);
                if(U){ R(-6,19,2,10,LINE,40); R(6,21,2,13,LIGHT,-35); }
                break;
            }
            case 29: {
                F(1,2,LINE); F(5,.8f,LIGHT);
                R(0,-5,16,4,LINE);
                for(int x:{-6,0,6}){ R(x,0,3,8,LINE); G(x,x?5:7,4,LIGHT); }
                if(U){ G(0,20,9,LINE); G(0,20,5,LIGHT); R(0,16,24,2,LINE); }
                break;
            }
            case 30: {
                F(0,2,FAR_CH);
                for(int i=0;i<5;i++) G((i-2)*5.f, -6 + (i%2)*3.f, 3, i%2?LINE:LIGHT);
                if(U){ R(0,17,26,3,LINE); G(0,22,4,LIGHT); }
                break;
            }
            case 31: {
                F(1,1,LIGHT);
                R(-7,0,1.5f,26,LINE,15);
                R( 7,0,1.5f,26,LINE,-15);
                G(0,0,5,LIGHT); G(0,0,2.5f,BODY);
                break;
            }
        }
        F(.75f, 1.5f, LINE);
    }

    struct Set { int face, top, hang; };
    static constexpr Set SETS[32] = {
        {3086,3088,3086}, {997,3625,1764},  {1869,2865,1853}, {3624,3088,179},  {1919,407,3135},
        {1865,2364,498},  {412,1697,1753},  {116,3381,41},    {1058,52,60},     {1856,419,3080},
        {817,137,106},    {939,3478,3476},  {1861,1496,1473}, {1936,1856,1855}, {85,181,498},
        {396,1832,378},   {1170,236,1754},  {658,131,179},    {1596,123,110},   {1873,908,406},
        {2619,152,41},    {1608,1767,1757}, {1835,936,938},   {2207,2208,2620}, {223,222,224},
        {229,405,1853},   {2416,3482,3423}, {867,2360,2362},  {1698,1857,1699}, {3624,190,134},
        {116,3381,41},    {1058,52,60},
    };

    GameObject* item(int id, CCPoint p, float target, int side) {
        if (m_fields->drawing) return nullptr;
        auto obj = m_editorLayer->createObject(id, p, true);
        if (!obj) return nullptr;
        auto size = obj->getContentSize();
        float k = std::min(1.f, target / std::max(1.f, std::max(size.width, size.height)));
        obj->updateCustomScaleX(k);
        obj->updateCustomScaleY(k);
        if (side) obj->setPosition({p.x, p.y + side * (15 + size.height * k / 2)});
        if (side < 0 && (id == 179 || id == 123)) obj->setRotation(180);
        obj->m_isNoTouch = true;
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = side ? ZLayer::B1 : ZLayer::T1;
        obj->m_zOrder = 5;
        if (obj->m_baseColor)   obj->m_baseColor->m_colorID   = LINE;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = LIGHT;
        return obj;
    }

    void fillBlock(CCPoint p) {
        put(p, 30, 30, BODY,   ZLayer::T1, 0);
        put(p, 26, 26, BODY,   ZLayer::T1, 1);
        put(p, 22, 22, FAR_CH, ZLayer::T1, 2);
        put(p, 18, 18, BODY,   ZLayer::T1, 3);
        put({p.x, p.y}, 26, 2, LINE, ZLayer::T1, 4);
        put({p.x, p.y}, 2, 26, LINE, ZLayer::T1, 4);
        put({p.x, p.y}, 14, 14, LINE,  ZLayer::T1, 5, 45);
        put({p.x, p.y}, 8,  8,  LIGHT, ZLayer::T1, 6, 45);
        for (int dx : {-10, 10}) for (int dy : {-10, 10})
            put({p.x + dx, p.y + dy}, 6, 6, LINE, ZLayer::T1, 7, 45);
    }

    void drawClassic(int s, CCPoint p, unsigned h, bool U, bool D) {
        fillBlock(p);
        auto const& set = SETS[s % 32];
        item(set.face, p, h % 3 ? 28.f : 20.f, 0);
        if (U && h % 2 == 0) item(set.top, p, 30, 1);
        if (D && h % 3 == 0) item(set.hang, p, 30, -1);
    }

    void deluxe(int s, CCPoint p, unsigned h, bool U, bool D, bool Lf, bool Rt) {
        bool snow = s == 41;
        auto R = [&](float x, float y, float w, float hh, int ch, int order, float rot = 0, ZLayer z = ZLayer::T1) {
            put({p.x + x, p.y + y}, w, hh, ch, z, order, rot);
        };

        R(0, 0, 30, 30, BODY, 1);
        for (int k : {-5, 5}) {
            R(k, 0, .6f, 30, FAR_CH, 2);
            R(0, k, 30, .6f, FAR_CH, 2);
        }

        if (h % 4 == 0) {
            R(0, 0, 18, 18, FAR_CH, 3);
            R(0, 0, 13, 13, LINE, 4);
            R(0, 0, 10, 10, FAR_CH, 5);
            R(0, 0, 4, 4, LIGHT, 6, 45);
        } else if (h % 4 == 1) {
            for (int i = 0; i < 6; i++)
                R(-12 + i * 2.2f, 12 - i * 2.2f, 30 - i * 5.f, 2.2f,
                  i % 2 ? LINE : FAR_CH, 3, 45);
        } else if (h % 4 == 2) {
            R(0, -2, 10, 24, FAR_CH, 3);
            R(0, -2, 6, 20, LINE, 4);
            R(0, -2, 3, 20, FAR_CH, 5);
            R(0, 10, 4, 4, LIGHT, 6, 45);
        } else {
            for (int x : {-8, 8}) for (int y : {-8, 8}) {
                R(x, y, 5, 5, FAR_CH, 3);
                R(x, y, 2, 2, LIGHT, 4);
            }
        }

        auto edge = [&](float x, float y, bool flat) {
            R(x, y, flat ? 30 : 3, flat ? 3 : 30, FAR_CH, 8);
            R(x * .82f, y * .82f, flat ? 30 : .9f, flat ? .9f : 30, LINE, 8);
        };
        if (U)  edge(0, 13.5f, true);
        if (D)  edge(0, -13.5f, true);
        if (Lf) edge(-13.5f, 0, false);
        if (Rt) edge(13.5f, 0, false);

        if (U) {
            if (h % 3 == 0) item(snow ? 131 : 125, p, 30, 1);
            if (h % 5 == 1) item(snow ? 3086 : 3088, p, 26, 1);
        }
        if (D) {
            if (h % 3 == 1) item(snow ? 179 : 41, p, snow ? 24.f : 60.f, -1);
            if (h % 7 == 2) item(123, p, 30, -1);
        }
    }

    void depth(CCPoint p, bool D, bool Rt) {
        for (int i = 1; i <= 2; i++) {
            int ch = i == 1 ? BODY : FAR_CH;
            if (D)  put({p.x + i * 2.5f, p.y - 15 - i * 2.5f + 1.2f}, 30, 2.6f, ch, ZLayer::B1, 3 - i);
            if (Rt) put({p.x + 15 + i * 2.5f - 1.2f, p.y - i * 2.5f}, 2.6f, 30, ch, ZLayer::B1, 3 - i);
        }
        if (D && Rt) put({p.x + 17.5f, p.y - 17.5f}, 7.5f, .8f, LINE, ZLayer::B1, 4, 45);
    }

    void onApply(CCObject*) {
        std::vector<GameObject*> blocks;
        std::set<Cell> picked, solid, used;

        auto consider = [&](GameObject* o) {
            if (!o) return;
            if (o->m_editorLayer == DECO_LAYER) return;
            if (o->m_objectType == GameObjectType::Modifier && !isSpeed(o)) return;
            if (o->m_objectType == GameObjectType::Solid
                && (o->m_isNoTouch || !picked.insert(cellOf(o->getPosition())).second))
                return;
            blocks.push_back(o);
        };

        if (m_selectedObject) {
            consider(m_selectedObject);
        } else if (m_selectedObjects) {
            for (auto o : CCArrayExt<GameObject*>(m_selectedObjects)) consider(o);
        }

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
        int kind = s < 40 ? std::min(m_fields->style % 6, 3) : 0;
        bool modern = kind > 0;
        auto const& t = THEMES[s];
        setChannel(LINE, t.line);
        setChannel(LIGHT, t.light);
        setChannel(BODY, t.body);
        setChannel(FAR_CH, t.back);

        for (auto block : blocks) {
            auto p = block->getPosition();
            auto [x, y] = cellOf(p);

            if (block->m_objectType != GameObjectType::Solid) {
                other(block);
                continue;
            }

            unsigned h = hashCell(x, y);
            auto open = [&](int dx, int dy) { return !solid.count({x + dx, y + dy}); };

            if (s < 40) depth(p, open(0,-1), open(1,0));
            if (s >= 40) deluxe(s, p, h, open(0,1), open(0,-1), open(-1,0), open(1,0));
            else if (modern) {
                put(p, 30, 30, BODY, ZLayer::T1, 1);
                drawStyle(s, p, h, open(0,1), open(0,-1), open(-1,0), open(1,0));
            } else {
                drawClassic(s, p, h, open(0,1), open(0,-1));
            }

            if (kind >= 2) {
                if (h % 3 == 0) item(SETS[s % 32].face, p, 16, 0);
                if (open(0,1) && h % 2 == 0) item(SETS[s % 32].top, p, 30, 1);
                if (open(0,-1) && h % 3 == 1) item(SETS[s % 32].hang, p, 30, -1);
            }

            if (modern && (s == 7 || s == 20 || s == 23) && open(0,-1) && h % 4 == 1) {
                int len = 2 + h % 3;
                for (int i = 0; i < len; i++)
                    put({p.x, p.y - 20 - i * 9}, 5, 5, FAR_CH, ZLayer::B2, 1, 45);
                put({p.x, p.y - 22 - len * 9}, 7, 7, LIGHT, ZLayer::B2, 2, 45);
            }
        }
    }
};
