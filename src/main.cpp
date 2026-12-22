#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
using namespace geode::prelude;

// 12 palettes x 10 patterns = 120 styles
struct Palette { char const* name; ccColor3B main, accent; };
static Palette const PALETTES[12] = {
    {"Neon",   {0,255,255},   {255,0,200}},
    {"Hell",   {255,40,0},    {255,170,0}},
    {"Ice",    {170,230,255}, {60,120,255}},
    {"Forest", {60,190,80},   {190,255,120}},
    {"Gold",   {255,200,40},  {255,245,180}},
    {"Purple", {150,60,255},  {230,160,255}},
    {"Candy",  {255,110,180}, {120,240,220}},
    {"Ocean",  {0,90,200},    {0,210,190}},
    {"Sunset", {255,100,80},  {130,50,160}},
    {"Mono",   {255,255,255}, {110,110,110}},
    {"Toxic",  {140,255,0},   {40,90,0}},
    {"Blood",  {170,0,30},    {255,90,90}},
};

// Pieces are squares: offset and scale relative to one block
struct Piece { float x, y, sx, sy; bool accent; };
static std::vector<Piece> const PATTERNS[10] = {
    {{0,13,1,.1f,false},{0,-13,1,.1f,false},{-13,0,.1f,1,false},{13,0,.1f,1,false}}, // frame
    {{0,13,1,.14f,false},{0,7,1,.05f,true}},                                        // top line
    {{0,0,.35f,.35f,true}},                                                         // dot
    {{0,7,.8f,.08f,false},{0,0,.8f,.08f,true},{0,-7,.8f,.08f,false}},               // stripes
    {{-7,0,.08f,.8f,false},{0,0,.08f,.8f,true},{7,0,.08f,.8f,false}},               // bars
    {{-9,9,.25f,.25f,false},{9,9,.25f,.25f,false},{-9,-9,.25f,.25f,false},{9,-9,.25f,.25f,false}},
    {{0,0,.7f,.7f,false},{0,0,.4f,.4f,true}},                                       // core
    {{0,0,.8f,.1f,false},{0,0,.1f,.8f,false},{0,0,.25f,.25f,true}},                 // cross
    {{-7,7,.45f,.45f,false},{7,-7,.45f,.45f,true}},                                 // checker
    {{-8,-8,.2f,.2f,true},{0,0,.2f,.2f,false},{8,8,.2f,.2f,true}},                  // diagonal
};
static char const* PATTERN_NAMES[10] = {"Frame","Topline","Dot","Stripes","Bars","Corners","Core","Cross","Checker","Diagonal"};

static constexpr int SQUARE_ID = 211, MAIN_CH = 900, ACCENT_CH = 901, DECO_LAYER = 100;

class $modify(DecoUI, EditorUI) {
    struct Fields { int style = 0; CCLabelBMFont* label = nullptr; };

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
        add("-10", -90, menu_selector(DecoUI::onBack10));
        add("<", -55, menu_selector(DecoUI::onPrev));
        add("Deco", 0, menu_selector(DecoUI::onApply));
        add(">", 55, menu_selector(DecoUI::onNext));
        add("+10", 90, menu_selector(DecoUI::onNext10));
        m_fields->label = CCLabelBMFont::create("", "bigFont.fnt");
        m_fields->label->setScale(.35f);
        m_fields->label->setPositionY(-20);
        menu->addChild(m_fields->label);
        this->addChild(menu, 100);
        shift(0);
        return true;
    }

    void shift(int d) {
        int s = (m_fields->style + d + 120) % 120;
        m_fields->style = s;
        auto text = fmt::format("{}/120 {} {}", s + 1, PALETTES[s / 10].name, PATTERN_NAMES[s % 10]);
        m_fields->label->setString(text.c_str());
    }
    void onPrev(CCObject*) { shift(-1); }
    void onNext(CCObject*) { shift(1); }
    void onBack10(CCObject*) { shift(-10); }
    void onNext10(CCObject*) { shift(10); }

    void setChannel(int id, ccColor3B color) {
        auto action = m_editorLayer->m_levelSettings->m_effectManager->getColorAction(id);
        action->m_color = color;
        action->m_fromColor = color;
    }

    void onApply(CCObject*) {
        std::vector<GameObject*> blocks;
        auto consider = [&](GameObject* o) {
            if (o && o->m_objectType == GameObjectType::Solid && !o->m_isNoTouch) blocks.push_back(o);
        };
        if (m_selectedObject) consider(m_selectedObject);
        else if (m_selectedObjects) for (auto o : CCArrayExt<GameObject*>(m_selectedObjects)) consider(o);

        if (blocks.empty()) {
            FLAlertLayer::create("Free Deco", "Select some blocks first.", "OK")->show();
            return;
        }
        int s = m_fields->style;
        setChannel(MAIN_CH, PALETTES[s / 10].main);
        setChannel(ACCENT_CH, PALETTES[s / 10].accent);

        for (auto block : blocks) {
            auto pos = block->getPosition();
            for (auto const& p : PATTERNS[s % 10]) {
                auto obj = m_editorLayer->createObject(SQUARE_ID, {pos.x + p.x, pos.y + p.y}, true);
                if (!obj) continue;
                obj->updateCustomScaleX(p.sx);
                obj->updateCustomScaleY(p.sy);
                obj->m_isNoTouch = true;
                obj->m_editorLayer = DECO_LAYER;
                obj->m_zLayer = ZLayer::T1;
                obj->m_zOrder = p.accent ? 2 : 1;
                int ch = p.accent ? ACCENT_CH : MAIN_CH;
                if (obj->m_baseColor) obj->m_baseColor->m_colorID = ch;
                if (obj->m_detailColor) obj->m_detailColor->m_colorID = ch;
            }
        }
    }
};
