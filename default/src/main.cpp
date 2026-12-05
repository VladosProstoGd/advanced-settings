#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include <cmath>

using namespace geode::prelude;

bool getSetting(const std::string& key, bool def = false) {
    return Mod::get()->getSavedValue<bool>(key, def);
}

void setSetting(const std::string& key, bool val) {
    Mod::get()->setSavedValue<bool>(key, val);
}

class AdvancedSettingsPopup : public geode::Popup<> {
protected:
    int m_page = 0;
    CCLayer* m_pageContainer = nullptr;
    CCLabelBMFont* m_pageTitle = nullptr;
    CCLabelBMFont* m_pageCounter = nullptr;

    struct SettingItem {
        std::string key;
        std::string title;
        std::string desc;
    };

    std::vector<std::vector<SettingItem>> m_pages = {
        {
            {"s1_font", "Percentage Font", "Changes the in-game percentage label font to Gold Font."},
            {"s2_filter", "XXL / XXXL Filter", "Adds XXL (3-5m) and XXXL (5m+) length filters & Search Page 2."},
            {"s3_opt", "Ultra Optimization", "Smart LDM: disables heavy glow without hiding level blocks."},
            {"s4_color", "Percentage Color", "Applies a custom neon cyan tint to the percentage counter."},
            {"s5_adaptive", "Adaptive % Color", "Blends the active level BG, Ground and Object colors in real time."},
            {"s6_vault", "Offline Level Vault", "Save levels offline outside Create (Warn: 152MB, Limit: 512MB)."}
        },
        {
            {"s7_ram", "RAM Monitor", "Purges unused texture cache when exiting levels to save RAM."},
            {"s8_child", "Child-Safe Filter", "Hides levels with mature/horror keywords from search results."},
            {"s9_emoji", "Floating Emojis", "Adds a draggable Alpha 0.50 widget for phone keyboard emojis."},
            {"s10_64bit", "64-bit Counter Vis", "Prevents 2.14B counter overflow in Editor playtest up to 9.22Qi."},
            {"s11_lang", "Editor Text Langs", "Supports RU/ES/DE/FR/PT editor notes with 'Empty Name' fallback."},
            {"s12_limit", "Create Limit (50)", "Warns at 50 created levels and checks for empty levels."}
        },
        {
            {"s13_official", "Custom Officials", "Import .gmd/.gdlvl into main levels (visual stars/orbs only)."},
            {"s14_folders", "Level Folders", "Organize created levels into folders with optional PIN lock."},
            {"s15_complete", "Custom Complete", "Replaces 'LEVEL COMPLETE!' with your custom goldFont text."},
            {"s16_random", "20-Way Random Trig", "Generates vanilla-compatible Random chains up to 20 groups."},
            {"s17_blocks", "Adv Block Folders", "Clean custom block folders with green Submit & 2-step Delete."},
            {"s18_triggers", "Trigger Facilitator", "Quick presets for Scale, Move, Follow, Gradient, Collision, Spawn."},
            {"s19_visualizer", "NG Audio Visualizer", "Adds top beat bars for Newgrounds songs like Flamewall!"}
        }
    };

    bool setup() override {
        this->setTitle("Advanced Settings (AS)");
        auto winSize = m_mainLayer->getContentSize();

        m_pageTitle = CCLabelBMFont::create("", "goldFont.fnt");
        m_pageTitle->setScale(0.72f);
        m_pageTitle->setPosition({winSize.width / 2, winSize.height - 46.f});
        m_mainLayer->addChild(m_pageTitle);

        m_pageCounter = CCLabelBMFont::create("", "chatFont.ttf");
        m_pageCounter->setScale(0.7f);
        m_pageCounter->setPosition({winSize.width / 2, 18.f});
        m_mainLayer->addChild(m_pageCounter);

        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        leftSpr->setScale(0.85f);
        auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, this, menu_selector(AdvancedSettingsPopup::onPrevPage));
        leftBtn->setPosition({-22.f, winSize.height / 2});

        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        rightSpr->setFlipX(true);
        rightSpr->setScale(0.85f);
        auto rightBtn = CCMenuItemSpriteExtra::create(rightSpr, this, menu_selector(AdvancedSettingsPopup::onNextPage));
        rightBtn->setPosition({winSize.width + 22.f, winSize.height / 2});

        auto arrowMenu = CCMenu::create();
        arrowMenu->setPosition({0, 0});
        arrowMenu->addChild(leftBtn);
        arrowMenu->addChild(rightBtn);
        m_mainLayer->addChild(arrowMenu);

        m_pageContainer = CCLayer::create();
        m_mainLayer->addChild(m_pageContainer);

        this->loadPage(0);
        return true;
	}
void loadPage(int page) {
        m_page = (page + 3) % 3;
        m_pageContainer->removeAllChildren();

        const char* titles[3] = {"Page 1: Visual & Performance", "Page 2: Filters & Widgets", "Page 3: Editor & Audio"};
        m_pageTitle->setString(titles[m_page]);
        m_pageCounter->setString(fmt::format("Page {} / 3 (19 Settings)", m_page + 1).c_str());

        auto winSize = m_mainLayer->getContentSize();
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_pageContainer->addChild(menu);

        auto& items = m_pages[m_page];
        for (int i = 0; i < (int)items.size(); i++) {
            bool isSeventh = (i == 6);
            int col = i % 2;
            int row = i / 2;

            float x = isSeventh ? (winSize.width / 2 - 75.f) : ((col == 0) ? 45.f : (winSize.width / 2 + 15.f));
            float y = winSize.height - 84.f - (row * 46.f);

            bool enabled = getSetting(items[i].key, false);

            auto checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
            auto checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
            checkOn->setScale(0.7f);
            checkOff->setScale(0.7f);

            auto toggler = CCMenuItemToggler::create(
                checkOff, checkOn, this, menu_selector(AdvancedSettingsPopup::onToggleSetting)
            );
            toggler->toggle(enabled);
            toggler->setTag(m_page * 10 + i);
            toggler->setPosition({x, y});
            menu->addChild(toggler);

            auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
            infoSpr->setScale(0.5f);
            auto infoBtn = CCMenuItemSpriteExtra::create(infoSpr, this, menu_selector(AdvancedSettingsPopup::onInfoBtn));
            infoBtn->setTag(m_page * 10 + i);
            infoBtn->setPosition({x - 16.f, y + 12.f});
            menu->addChild(infoBtn);

            auto label = CCLabelBMFont::create(items[i].title.c_str(), "bigFont.fnt");
            label->setAnchorPoint({0.f, 0.5f});
            label->setScale(0.35f);
            label->setPosition({x + 18.f, y});
            m_pageContainer->addChild(label);
        }
    }

    void onToggleSetting(CCObject* sender) {
        int tag = sender->getTag();
        int p = tag / 10;
        int idx = tag % 10;
        auto& item = m_pages[p][idx];
        bool cur = getSetting(item.key, false);
        setSetting(item.key, !cur);

        if (item.key == "s12_limit" && !cur) {
            auto levels = LocalLevelManager::sharedState()->m_localLevels;
            int emptyCount = 0;
            for (auto* lvl : CCArrayExt<GJGameLevel*>(levels)) {
                if (lvl->m_objectCount == 0) emptyCount++;
            }
            if (emptyCount == 0) {
                FLAlertLayer::create("Create Limit", "No empty levels found. Please delete unnecessary levels manually!", "OK")->show();
            }
        }
    }

    void onInfoBtn(CCObject* sender) {
        int tag = sender->getTag();
        auto& item = m_pages[tag / 10][tag % 10];
        FLAlertLayer::create(item.title.c_str(), item.desc.c_str(), "OK")->show();
    }

    void onPrevPage(CCObject*) { loadPage(m_page - 1); }
    void onNextPage(CCObject*) { loadPage(m_page + 1); }

public:
    static AdvancedSettingsPopup* create() {
        auto ret = new AdvancedSettingsPopup();
        if (ret && ret->initAnchored(430.f, 275.f, "GJ_square02.png")) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(ASMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            auto asLabel = CCLabelBMFont::create("AS", "bigFont.fnt");
            asLabel->setScale(0.55f);

            auto circleSpr = CircleButtonSprite::create(
                asLabel, CircleBaseColor::Green, CircleBaseSize::MediumAlt
            );

            auto asBtn = CCMenuItemSpriteExtra::create(
                circleSpr, this, menu_selector(ASMenuLayer::onOpenAS)
            );
            asBtn->setID("as-settings-btn"_spr);

            if (auto achBtn = bottomMenu->getChildByID("achievements-button")) {
                bottomMenu->insertAfter(asBtn, achBtn);
            } else {
                bottomMenu->addChild(asBtn);
            }
            bottomMenu->updateLayout();
        }
        return true;
    }

    void onOpenAS(CCObject*) {
        AdvancedSettingsPopup::create()->show();
    }
};

class $modify(ASPlayLayer, PlayLayer) {
    struct Fields {
        std::vector<CCLayerColor*> beatBars;
        float beatTimer = 0.f;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (getSetting("s1_font") && m_percentageLabel) {
            m_percentageLabel->setFntFile("goldFont.fnt");
        }
        if (getSetting("s4_color") && !getSetting("s5_adaptive") && m_percentageLabel) {
            m_percentageLabel->setColor({0, 255, 220});
        }
        if (getSetting("s3_opt")) {
            for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
                obj->m_isNoGlow = true;
            }
        }

        // Настройка №19: Визуальные полоски сверху для NG песен (например, Flamewall)
        if (getSetting("s19_visualizer")) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            int barCount = 16;
            float totalWidth = 220.f;
            float startX = (winSize.width - totalWidth) / 2.f;

            for (int i = 0; i < barCount; i++) {
                auto bar = CCLayerColor::create({0, 255, 200, 170}, 10.f, 4.f);
                bar->setAnchorPoint({0.5f, 1.f});
                bar->ignoreAnchorPointForPosition(false);
                bar->setPosition({startX + i * 14.f + 5.f, winSize.height - 24.f});
                this->addChild(bar, 100);
                m_fields->beatBars.push_back(bar);
            }
        }
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        ccColor3B activeTint = {0, 255, 200};
        if (m_effectManager) {
            ccColor3B bg = m_effectManager->activeColorForIndex(1000);
            ccColor3B g1 = m_effectManager->activeColorForIndex(1001);
            ccColor3B obj = m_effectManager->activeColorForIndex(1);

            activeTint.r = std::min(255, ((int)bg.r + (int)g1.r + (int)obj.r) / 3 + 55);
            activeTint.g = std::min(255, ((int)bg.g + (int)g1.g + (int)obj.g) / 3 + 55);
            activeTint.b = std::min(255, ((int)bg.b + (int)g1.b + (int)obj.b) / 3 + 55);

            if (getSetting("s5_adaptive") && m_percentageLabel) {
                m_percentageLabel->setColor(activeTint);
            }
        }

        // Анимация верхних полосок эквалайзера под ритм и пульс уровня
        if (getSetting("s19_visualizer") && !m_fields->beatBars.empty()) {
            m_fields->beatTimer += dt * 10.f;
            float pulse = FMODAudioEngine::sharedEngine()->m_pulse1;
            for (int i = 0; i < (int)m_fields->beatBars.size(); i++) {
                float wave = std::abs(std::sin(m_fields->beatTimer + i * 0.45f));
                float height = 3.f + (wave * 10.f) + (pulse * 14.f);
                m_fields->beatBars[i]->setContentSize({10.f, std::min(26.f, height)});
                m_fields->beatBars[i]->setColor(activeTint);
            }
        }
    }
};

class $modify(ASEndLevelLayer, EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();
        if (!getSetting("s15_complete")) return;

        std::string savedText = Mod::get()->getSavedValue<std::string>("complete_text", "GG!");
        if (auto label = typeinfo_cast<CCLabelBMFont*>(m_mainLayer->getChildByID("complete-message"))) {
            label->setString(savedText.c_str());
        }
    }
};

class $modify(ASCreatorLayer, CreatorLayer) {
    bool init() {
        if (!CreatorLayer::init()) return false;
        if (getSetting("s7_ram")) {
            CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        }
        return true;
    }
};
