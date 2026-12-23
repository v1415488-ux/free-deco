#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

// ============================================================
//  СТИЛИ (120 штук)
// ============================================================
struct DecoStyle {
    std::string name;
    std::vector<cocos2d::ccColor3B> palette;
    int blockId;
    int spikeId;
    int decoId;
    bool isHazard;
    std::string description;
};

static std::vector<DecoStyle> buildStyles() {
    std::vector<DecoStyle> styles;

    std::vector<std::vector<cocos2d::ccColor3B>> palettes = {
        {{255,255,0},   {255,255,255}, {60,30,20}},   // Hazard yellow
        {{0,150,255},   {0,80,200},    {200,255,255}},// Ice
        {{255,60,60},   {120,0,0},     {255,200,0}},  // Lava
        {{100,255,100}, {0,100,50},    {220,255,220}},// Nature
        {{180,0,255},   {50,0,90},     {255,150,255}},// Purple
        {{255,140,0},   {80,40,0},     {255,230,180}},// Sunset
        {{0,255,220},   {0,100,100},   {200,255,255}},// Neon
        {{255,255,255}, {120,120,120}, {0,0,0}},      // Mono
        {{255,0,150},   {90,0,60},     {255,200,240}},// Pink
        {{80,80,255},   {20,20,90},    {200,200,255}} // Deep blue
    };

    std::vector<std::string> prefixes = {
        "SCUFFED","NEON","TEMPLE","DARK","ANCIENT","CYBER",
        "FROST","INFERNO","CRYSTAL","VOID","ROYAL","TOXIC",
        "SHADOW","GOLD","SILVER","ELECTRIC","AMBER","MOSS",
        "ASH","BLOOD"
    };
    std::vector<std::string> suffixes = {
        "AUTO","BLOCKS","STYLE","DECO","CORE","GRID","ART","MIX"
    };

    int id = 0;
    while (styles.size() < 120) {
        DecoStyle s;
        s.name = prefixes[id % prefixes.size()] + " " +
                 suffixes[(id / 7) % suffixes.size()];
        s.palette    = palettes[id % palettes.size()];
        s.isHazard   = (id % 3 == 0);
        s.blockId    = 1 + (id % 60);
        s.spikeId    = 8 + (id % 30);
        s.decoId     = 200 + (id % 100);
        s.description = "Style " + std::to_string(id + 1) +
            (s.isHazard ? " — hazard yellow and cream slapped onto blue default blocks."
                        : " — clean decorative accent style.");
        styles.push_back(s);
        ++id;
    }
    return styles;
}

// ============================================================
//  ОКНО МОДА
// ============================================================
class AutoDecoPopup : public geode::Popup<> {
public:
    static AutoDecoPopup* create(LevelEditorLayer* editor) {
        auto ret = new AutoDecoPopup();
        if (ret && ret->init(editor)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init(LevelEditorLayer* editor) {
        if (!Popup::init(460.f, 280.f)) return false;
        m_editor = editor;
        this->setTitle("BAZI AUTO DECO");

        m_styles = buildStyles();

        // Вкладки
        auto tabsMenu = CCMenu::create();
        auto tabThemes = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("THEMES"), this,
            menu_selector(AutoDecoPopup::onTabThemes));
        auto tabAI = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AI DECO"), this,
            menu_selector(AutoDecoPopup::onTabAI));
        tabThemes->setPosition(ccp(-80, 95));
        tabAI->setPosition(ccp(0, 95));
        tabsMenu->addChild(tabThemes);
        tabsMenu->addChild(tabAI);
        tabsMenu->setPosition(ccp(0, 0));
        m_mainLayer->addChild(tabsMenu);

        // Превью 3x2
        m_previewArea = CCLayerColor::create(ccc4(60, 30, 20, 255), 150, 100);
        m_previewArea->setPosition(ccp(-180, -30));
        m_mainLayer->addChild(m_previewArea);

        // Стрелки стиля
        auto arrowMenu = CCMenu::create();
        auto left = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"),
            this, menu_selector(AutoDecoPopup::onPrevStyle));
        auto right = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"),
            this, menu_selector(AutoDecoPopup::onNextStyle));
        right->setScaleX(-1);
        left->setPosition(ccp(-220, -30));
        right->setPosition(ccp(-140, -30));
        arrowMenu->addChild(left);
        arrowMenu->addChild(right);
        arrowMenu->setPosition(ccp(0, 0));
        m_mainLayer->addChild(arrowMenu);

        // Инфо
        m_styleLabel = CCLabelBMFont::create("STYLE", "bigFont.fnt");
        m_styleLabel->setPosition(ccp(80, 50));
        m_mainLayer->addChild(m_styleLabel);

        m_descLabel = CCLabelBMFont::create("", "chatFont.fnt");
        m_descLabel->setWidth(180.f);
        m_descLabel->setPosition(ccp(80, 0));
        m_mainLayer->addChild(m_descLabel);

        // Палитра
        m_paletteMenu = CCMenu::create();
        m_paletteMenu->setPosition(ccp(80, -45));
        m_mainLayer->addChild(m_paletteMenu);

        // Сид
        m_seedLabel = CCLabelBMFont::create("SEED 0", "chatFont.fnt");
        m_seedLabel->setPosition(ccp(-120, -110));
        m_mainLayer->addChild(m_seedLabel);

        // Кнопки
        auto btnMenu = CCMenu::create();
        auto minus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("-10"), this,
            menu_selector(AutoDecoPopup::onMinus10));
        auto rnd = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("RANDOM"), this,
            menu_selector(AutoDecoPopup::onRandom));
        auto plus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("+10"), this,
            menu_selector(AutoDecoPopup::onPlus10));
        minus->setPosition(ccp(-180, -120));
        rnd->setPosition(ccp(-100, -120));
        plus->setPosition(ccp(-20, -120));

        auto decorateBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("DECORATE"), this,
            menu_selector(AutoDecoPopup::onDecorate));
        decorateBtn->setPosition(ccp(100, -110));

        auto newSeedBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("NEW SEED"), this,
            menu_selector(AutoDecoPopup::onNewSeed));
        newSeedBtn->setPosition(ccp(100, -150));

        btnMenu->addChild(minus);
        btnMenu->addChild(rnd);
        btnMenu->addChild(plus);
        btnMenu->addChild(decorateBtn);
        btnMenu->addChild(newSeedBtn);
        btnMenu->setPosition(ccp(0, 0));
        m_mainLayer->addChild(btnMenu);

        refreshUI();
        return true;
    }

private:
    LevelEditorLayer* m_editor = nullptr;
    int m_styleIndex = 0;
    int m_seed = 142594968;
    std::vector<DecoStyle> m_styles;

    cocos2d::CCLayerColor* m_previewArea = nullptr;
    cocos2d::CCLabelBMFont* m_styleLabel = nullptr;
    cocos2d::CCLabelBMFont* m_descLabel = nullptr;
    cocos2d::CCLabelBMFont* m_seedLabel = nullptr;
    cocos2d::CCMenu* m_paletteMenu = nullptr;

    std::mt19937 getRng() const { return std::mt19937(m_seed); }

    void refreshUI() {
        auto& s = m_styles[m_styleIndex];
        m_styleLabel->setString(s.name.c_str());
        m_descLabel->setString(s.description.c_str());
        m_seedLabel->setString(("SEED " + std::to_string(m_seed)).c_str());

        m_paletteMenu->removeAllChildren();
        float x = -60;
        for (auto& c : s.palette) {
            auto sw = CCLayerColor::create(ccc4(c.r, c.g, c.b, 255), 20, 20);
            sw->setPosition(ccp(x, 0));
            m_paletteMenu->addChild(sw);
            x += 25;
        }
        buildPreview();
    }

    void buildPreview() {
        m_previewArea->removeAllChildren();
        auto& s = m_styles[m_styleIndex];
        auto rng = getRng();

        for (int x = 0; x < 3; ++x) {
            for (int y = 0; y < 2; ++y) {
                auto cell = CCLayerColor::create(ccc4(0, 0, 0, 120), 45, 45);
                cell->setPosition(ccp(x * 48 + 5, y * 48 + 5));
                m_previewArea->addChild(cell);

                if (rng() % 2) {
                    auto dot = CCLayerColor::create(
                        ccc4(s.palette[0].r, s.palette[0].g, s.palette[0].b, 255),
                        20, 20);
                    dot->setPosition(ccp(x * 48 + 15, y * 48 + 15));
                    m_previewArea->addChild(dot);
                } else {
                    auto tri = CCLayerColor::create(
                        ccc4(s.palette[1].r, s.palette[1].g, s.palette[1].b, 255),
                        15, 30);
                    tri->setPosition(ccp(x * 48 + 18, y * 48 + 10));
                    m_previewArea->addChild(tri);
                }
            }
        }
    }

    void decorate() {
        if (!m_editor) return;
        auto& s = m_styles[m_styleIndex];
        auto rng = getRng();

        auto objs = m_editor->getAllObjects();
        if (!objs || objs->count() == 0) {
            // Аналог "NO BLOCKS FOUND" на скриншоте
            FLAlertLayer::create("BAZI AUTO DECO", "NO BLOCKS FOUND", "OK")
                ->show();
            return;
        }

        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            if (!obj) continue;
            if (rng() % 4 == 0) {
                auto pos = obj->getPosition();
                auto newObj = m_editor->createObject(s.decoId, pos, false);
                if (newObj) m_editor->addObject(newObj);
            }
        }
    }

    void randomizeSeed() {
        m_seed = rand() % 2000000000;
        refreshUI();
    }

    void onPrevStyle(CCObject*) {
        m_styleIndex = (m_styleIndex - 1 + (int)m_styles.size()) % m_styles.size();
        refreshUI();
    }
    void onNextStyle(CCObject*) {
        m_styleIndex = (m_styleIndex + 1) % m_styles.size();
        refreshUI();
    }
    void onMinus10(CCObject*) {
        m_styleIndex = (m_styleIndex - 10 + (int)m_styles.size()) % m_styles.size();
        refreshUI();
    }
    void onPlus10(CCObject*) {
        m_styleIndex = (m_styleIndex + 10) % m_styles.size();
        refreshUI();
    }
    void onRandom(CCObject*) {
        m_styleIndex = rand() % m_styles.size();
        refreshUI();
    }
    void onDecorate(CCObject*) { decorate(); }
    void onNewSeed(CCObject*)  { randomizeSeed(); }
    void onTabThemes(CCObject*) { /* переключение вкладок */ }
    void onTabAI(CCObject*)     { /* переключение вкладок */ }
};

// ============================================================
//  ХУК: кнопка в редакторе
// ============================================================
class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto btn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png"),
            this,
            menu_selector(MyEditorUI::onAutoDeco));
        btn->setScale(0.7f);

        auto menu = this->getChildByID("editor-buttons-menu");
        if (!menu) menu = this->getChildByID("editor-buttons-menu");
        if (menu) {
            menu->addChild(btn);
            btn->setPosition(ccp(0, -50));
        }
        return true;
    }

    void onAutoDeco(CCObject*) {
        auto popup = AutoDecoPopup::create(m_editorLayer);
        if (popup) popup->show();
    }
};
