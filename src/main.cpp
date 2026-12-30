#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <set>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace geode::prelude;

// --- CONFIGURATION & THEMES ---

struct Theme { 
    char const* name; 
    ccColor3B line, light, body, back, bg; 
};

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

// --- CONSTANTS ---
static constexpr int SQUARE_ID = 211; 
static constexpr int DECO_LAYER = 999; // Custom layer for our deco
static constexpr int LINE_CH = 900, LIGHT_CH = 901, BODY_CH = 902, FAR_CH = 903, BG_CH = 1000;

using Cell = std::pair<int,int>;

// Helper: Convert world pos to grid cell
static Cell cellOf(CCPoint p) { 
    return { (int)std::lround((p.x - 15) / 30), (int)std::lround((p.y - 15) / 30) }; 
}

// Helper: Deterministic hash for procedural generation
static unsigned hashCell(int x, int y) {
    unsigned h = (unsigned)x * 73856093u ^ (unsigned)y * 19349663u;
    return h ^ (h >> 13);
}

// --- MOD CLASS ---

class $modify(SmartDecoUI, EditorUI) {
    struct Fields { 
        int style = 0; 
        bool panelVisible = false; 
        CCNode* panel = nullptr; 
        CCNode* previewNode = nullptr; 
        CCLabelBMFont* label = nullptr; 
    };

    // --- INITIALIZATION ---

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        
        auto win = CCDirector::get()->getWinSize();
        float cx = win.width / 2, cy = win.height / 2;

        // 1. Create Toggle Button
        auto menuToggle = CCMenu::create();
        menuToggle->setPosition(0, 0);
        
        auto btnSprite = ButtonSprite::create("SD"); // Smart Deco
        btnSprite->setScale(0.5f);
        auto btn = CCMenuItemSpriteExtra::create(btnSprite, this, menu_selector(SmartDecoUI::onTogglePanel));
        btn->setPosition({95, cy - 10}); // Position near other editor buttons
        menuToggle->addChild(btn);
        this->addChild(menuToggle, 100);

        // 2. Create Main Panel
        auto panel = CCNode::create();
        auto bg = CCLayerColor::create(ccc4(20, 20, 30, 240), 340, 260);
        bg->setAnchorPoint({0.5f, 0.5f});
        bg->setPosition({cx, cy});
        panel->addChild(bg);

        // Preview Area
        auto preview = CCNode::create();
        preview->setPosition({cx, cy + 40});
        panel->addChild(preview, 1);
        m_fields->previewNode = preview;

        // Label
        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setScale(0.45f);
        label->setPosition({cx, cy + 95});
        panel->addChild(label, 2);
        m_fields->label = label;

        // Controls Menu
        auto controls = CCMenu::create();
        controls->setPosition({cx, cy - 40});
        
        auto createBtn = [&](const char* txt, float x, float y, SEL_MenuHandler sel) {
            auto s = ButtonSprite::create(txt);
            s->setScale(0.6f);
            auto b = CCMenuItemSpriteExtra::create(s, this, sel);
            b->setPosition({x, y});
            controls->addChild(b);
        };

        createBtn("<", -120, 50, menu_selector(SmartDecoUI::onPrev));
        createBtn(">", 120, 50, menu_selector(SmartDecoUI::onNext));
        createBtn("Apply", 0, -20, menu_selector(SmartDecoUI::onApply));
        createBtn("Clear", 0, -60, menu_selector(SmartDecoUI::onClear));
        createBtn("X", 150, -90, menu_selector(SmartDecoUI::onTogglePanel));
        createBtn("Rand", -100, -60, menu_selector(SmartDecoUI::onRandom));

        panel->addChild(controls, 3);
        panel->setVisible(false);
        this->addChild(panel, 200);
        
        m_fields->panel = panel;
        updateUI();
        return true;
    }

    // --- UI HANDLERS ---

    void onTogglePanel(CCObject*) {
        m_fields->panelVisible = !m_fields->panelVisible;
        m_fields->panel->setVisible(m_fields->panelVisible);
        if (m_fields->panelVisible) updatePreview();
    }

    void updateUI() {
        int themeIdx = m_fields->style / 6;
        int varIdx = m_fields->style % 6;
        static const char* VARS[] = {"Base", "Tech", "Detailed", "Glow", "Nature", "Chaos"};
        
        std::string text = fmt::format("{}: {} [{}]", m_fields->style + 1, THEMES[themeIdx].name, VARS[varIdx]);
        m_fields->label->setString(text.c_str());
        updatePreview();
    }

    void shiftStyle(int delta) {
        m_fields->style = (m_fields->style + delta + 252) % 252;
        updateUI();
    }

    void onPrev(CCObject*) { shiftStyle(-1); }
    void onNext(CCObject*) { shiftStyle(1); }
    void onRandom(CCObject*) { shiftStyle(std::rand() % 252); }

    // --- PREVIEW SYSTEM ---

    void updatePreview() {
        if (!m_fields->previewNode) return;
        m_fields->previewNode->removeAllChildren();

        int s = m_fields->style;
        int tIdx = s / 6;
        auto& theme = THEMES[tIdx];
        
        // Draw a mock block
        drawProceduralBlock(m_fields->previewNode, {0,0}, s, hashCell(0,0), true, true, true, true);
    }

    // --- CORE GENERATION LOGIC ---

    void onApply(CCObject*) {
        if (!m_editorLayer || !m_editorLayer->m_objects) return;

        // 1. Identify Selection
        std::vector<GameObject*> targets;
        if (m_selectedObject) {
            targets.push_back(m_selectedObject);
        } else if (m_selectedObjects && m_selectedObjects->count() > 0) {
            for (auto obj : CCArrayExt<GameObject*>(m_selectedObjects)) {
                if (obj) targets.push_back(obj);
            }
        }

        if (targets.empty()) {
            FLAlertLayer::create("Smart Deco", "Select blocks first!", "OK")->show();
            return;
        }

        // 2. Build Grid Map for Context Awareness
        std::set<Cell> solidCells;
        std::set<Cell> targetCells;
        
        // Add all existing solids to map so we know what is "empty"
        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (obj && obj->m_objectType == GameObjectType::Solid && obj->m_editorLayer != DECO_LAYER) {
                solidCells.insert(cellOf(obj->getPosition()));
            }
        }

        // Add targets
        for (auto t : targets) {
            if (t->m_objectType == GameObjectType::Solid) {
                targetCells.insert(cellOf(t->getPosition()));
            }
        }

        if (targetCells.empty()) {
             FLAlertLayer::create("Smart Deco", "Selected objects are not valid blocks.", "OK")->show();
             return;
        }

        // 3. Setup Colors
        setupColors(m_fields->style / 6);

        // 4. Generate Deco
        int variant = m_fields->style % 6;
        
        for (auto cell : targetCells) {
            CCPoint pos = { cell.first * 30.f + 15.f, cell.second * 30.f + 15.f };
            unsigned h = hashCell(cell.first, cell.second);

            // Check neighbors
            bool hasTop = solidCells.count({cell.first, cell.second + 1}) || targetCells.count({cell.first, cell.second + 1});
            bool hasBot = solidCells.count({cell.first, cell.second - 1}) || targetCells.count({cell.first, cell.second - 1});
            bool hasLeft = solidCells.count({cell.first - 1, cell.second}) || targetCells.count({cell.first - 1, cell.second});
            bool hasRight = solidCells.count({cell.first + 1, cell.second}) || targetCells.count({cell.first + 1, cell.second});

            // Open sides mean air/empty space
            bool openTop = !hasTop;
            bool openBot = !hasBot;
            bool openLeft = !hasLeft;
            bool openRight = !hasRight;

            // Base Block
            createBlockBase(pos, 30, 30, BODY_CH, ZLayer::T1, 1);

            // Procedural Details based on Variant and Context
            drawSmartVariant(pos, m_fields->style, h, openTop, openBot, openLeft, openRight, variant);
        }
    }

    void setupColors(int themeIdx) {
        if (!m_editorLayer || !m_editorLayer->m_levelSettings) return;
        auto em = m_editorLayer->m_levelSettings->m_effectManager;
        if (!em) return; // Safety check

        auto& t = THEMES[themeIdx];
        auto setCol = [&](int id, ccColor3B c) {
            auto action = em->getColorAction(id);
            if (action) {
                action->m_color = c;
                action->m_fromColor = c;
            }
        };
        setCol(LINE_CH, t.line);
        setCol(LIGHT_CH, t.light);
        setCol(BODY_CH, t.body);
        setCol(FAR_CH, t.back);
        setCol(BG_CH, t.bg);
    }

    // --- DRAWING HELPERS ---

    // Creates a simple colored rect (fast, no texture load)
    void createBlockBase(CCPoint pos, float w, float h, int colorID, ZLayer z, int order) {
        // In a real mod, we might use GameObjects with scale. 
        // For "Smart" look, we mix objects. Here we use a scaled square.
        auto obj = m_editorLayer->createObject(SQUARE_ID, pos, true);
        if (!obj) return;
        
        obj->updateCustomScaleX(w / 30.f);
        obj->updateCustomScaleY(h / 30.f);
        obj->m_editorLayer = DECO_LAYER;
        obj->m_zLayer = z;
        obj->m_zOrder = order;
        obj->m_isNoTouch = true;
        
        if (obj->m_baseColor) obj->m_baseColor->m_colorID = colorID;
        if (obj->m_detailColor) obj->m_detailColor->m_colorID = colorID;
    }

    // The "Brain" of the decoration
    void drawSmartVariant(CCPoint center, int styleIdx, unsigned hash, bool U, bool D, bool L, bool R, int variant) {
        int themeIdx = styleIdx / 6;
        
        // Helper to place small detail objects
        auto placeDetail = [&](float x, float y, float w, float h, int col, float rot = 0) {
            CCPoint p = { center.x + x, center.y + y };
            auto obj = m_editorLayer->createObject(SQUARE_ID, p, true);
            if (!obj) return;
            obj->updateCustomScaleX(w/30.f);
            obj->updateCustomScaleY(h/30.f);
            obj->setRotation(rot);
            obj->m_editorLayer = DECO_LAYER;
            obj->m_zLayer = ZLayer::T1;
            obj->m_zOrder = 2;
            obj->m_isNoTouch = true;
            if (obj->m_baseColor) obj->m_baseColor->m_colorID = col;
            if (obj->m_detailColor) obj->m_detailColor->m_colorID = col;
        };

        // Helper for preview mode (draws to node instead of level)
        auto placePreview = [&](CCNode* node, float x, float y, float w, float h, int col, float rot = 0) {
             // Simplified for preview logic reuse if needed, 
             // but here we stick to level objects for Apply and separate logic for preview.
        };

        // --- VARIANT LOGIC ---

        if (variant == 0) { // BASE: Clean, minimal borders
            if (U) placeDetail(0, 14, 28, 2, LINE_CH);
            if (D) placeDetail(0, -14, 28, 2, LINE_CH);
            if (L) placeDetail(-14, 0, 2, 28, LINE_CH);
            if (R) placeDetail(14, 0, 2, 28, LINE_CH);
            // Corner dots
            if (hash % 3 == 0) placeDetail(0, 0, 4, 4, LIGHT_CH, 45);
        }
        else if (variant == 1) { // TECH: Circuit lines
            if (U) placeDetail(0, 10, 20, 1, LIGHT_CH);
            if (R) placeDetail(10, 0, 1, 20, LIGHT_CH);
            // Random internal chip
            if (hash % 2 == 0) placeDetail(-5, -5, 10, 10, FAR_CH, 45);
        }
        else if (variant == 2) { // DETAILED: Spikes/Gears on edges
            if (U && hash % 2 == 0) {
                placeDetail(-8, 16, 4, 6, LINE_CH);
                placeDetail(8, 16, 4, 6, LINE_CH);
            }
            if (D && hash % 3 == 0) {
                placeDetail(0, -18, 6, 8, BODY_CH); // Hanging bit
            }
            placeDetail(0, 0, 8, 8, LIGHT_CH, 45); // Center gem
        }
        else if (variant == 3) { // GLOW: Soft edges
            if (U) placeDetail(0, 15, 30, 4, LIGHT_CH); // Overhang
            if (L) placeDetail(-15, 0, 4, 30, LIGHT_CH);
            // Inner glow
            placeDetail(0, 0, 14, 14, BG_CH, 45);
        }
        else if (variant == 4) { // NATURE: Organic bumps
            if (U) {
                placeDetail(-10, 14, 6, 6, BODY_CH, 45);
                placeDetail(10, 14, 6, 6, BODY_CH, 45);
            }
            if (hash % 4 == 0) placeDetail(0, 0, 6, 6, LIGHT_CH);
        }
        else { // CHAOS: Asymmetric random
            float offset = (hash % 10) - 5;
            placeDetail(offset, offset, 10, 10, LINE_CH, hash % 90);
            if (R) placeDetail(16, 0, 2, 10, LIGHT_CH);
            if (L) placeDetail(-16, 0, 2, 10, LIGHT_CH);
        }
    }

    // Specific function for the Preview Window (uses CCLayerColor instead of Game Objects)
    void drawProceduralBlock(CCNode* parent, CCPoint pos, int style, unsigned hash, bool U, bool D, bool L, bool R) {
        int tIdx = style / 6;
        auto& t = THEMES[tIdx];
        int var = style % 6;

        // Background
        auto bg = CCLayerColor::create(ccc4(t.body.r, t.body.g, t.body.b, 255), 30, 30);
        bg->setAnchorPoint({0.5, 0.5});
        bg->setPosition(pos);
        parent->addChild(bg);

        // Simple border logic for preview
        auto addRect = [&](float x, float y, float w, float h, ccColor3B c) {
            auto r = CCLayerColor::create(ccc4(c.r, c.g, c.b, 255), w, h);
            r->setAnchorPoint({0.5, 0.5});
            r->setPosition({pos.x + x, pos.y + y});
            parent->addChild(r);
        };

        if (U) addRect(0, 14, 28, 2, t.line);
        if (D) addRect(0, -14, 28, 2, t.line);
        if (L) addRect(-14, 0, 2, 28, t.line);
        if (R) addRect(14, 0, 2, 28, t.line);

        // Center detail
        if (var % 2 == 0) {
            auto gem = CCLayerColor::create(ccc4(t.light.r, t.light.g, t.light.b, 255), 6, 6);
            gem->setAnchorPoint({0.5, 0.5});
            gem->setPosition(pos);
            gem->setRotation(45);
            parent->addChild(gem);
        }
    }

    // --- CLEANUP ---

    void onClear(CCObject*) {
        if (!m_editorLayer || !m_editorLayer->m_objects) return;

        // Collect all deco objects
        std::vector<GameObject*> toRemove;
        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (obj && obj->m_editorLayer == DECO_LAYER) {
                toRemove.push_back(obj);
            }
        }

        if (toRemove.empty()) return;

        // Use EditorUI's built-in removal to support Undo/Redo
        // Note: Geode doesn't always expose deleteObjectList directly in older versions,
        // but removeObject usually triggers undo push if called from UI context.
        // For safety, we remove them one by one or in batch if API allows.
        
        for (auto obj : toRemove) {
            m_editorLayer->removeObject(obj, true); // 'true' usually means save to undo
        }
        
        FLAlertLayer::create("Smart Deco", fmt::format("Removed {} decorations.", toRemove.size()).c_str(), "OK")->show();
    }
};
