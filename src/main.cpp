
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct StatRow {
    const char* label;
    const char* stat;
};

static const StatRow ROWS[] = {
    {"STARS", "6"},
    {"MOONS", "28"},
    {"GOLD COINS", "8"},
    {"SILVER COINS", "12"},
    {"ORBS", "14"},
    {"DIAMONDS", "13"},
    {"SHARDS", "29"},
    {"DEMON KEYS", "21"}
};

constexpr int ROW_COUNT = 8;

class VoidGUI : public CCLayer {
    TextInput* m_inputs[ROW_COUNT] = {};
    bool m_dragging = false;
    CCPoint m_lastTouch;

public:
    static VoidGUI* create() {
        auto ret = new VoidGUI();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init())
            return false;

        this->setTouchEnabled(true);
        this->setTouchPriority(-500);

        this->setContentSize({310.f, 310.f});

        auto win = CCDirector::sharedDirector()->getWinSize();

        this->setPosition({
            (win.width - 310.f) / 2.f,
            (win.height - 310.f) / 2.f
        });

        // Main background
        auto bg = CCLayerColor::create(
            ccc4(8, 7, 15, 245),
            310.f,
            310.f
        );
        this->addChild(bg);

        // Purple top border
        auto border = CCLayerColor::create(
            ccc4(130, 65, 210, 255),
            310.f,
            3.f
        );
        border->setPosition({0.f, 307.f});
        this->addChild(border);

        // Header
        auto title = CCLabelBMFont::create(
            "VOID",
            "bigFont.fnt"
        );
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({15.f, 285.f});
        title->setScale(0.65f);
        title->setColor({190, 130, 255});
        this->addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "COMMANDS // CONTROL PANEL",
            "goldFont.fnt"
        );
        subtitle->setAnchorPoint({0.f, 0.5f});
        subtitle->setPosition({15.f, 263.f});
        subtitle->setScale(0.3f);
        this->addChild(subtitle);

        // Close button
        auto closeSprite = ButtonSprite::create("X");

        auto closeButton = CCMenuItemSpriteExtra::create(
            closeSprite,
            this,
            menu_selector(VoidGUI::onClose)
        );

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        closeButton->setPosition({290.f, 285.f});
        menu->addChild(closeButton);
        this->addChild(menu, 5);

        // Stat rows
        auto stats = GameStatsManager::sharedState();
        float y = 225.f;

        for (int i = 0; i < ROW_COUNT; i++) {
            auto row = CCLayerColor::create(
                ccc4(24, 20, 36, 255),
                280.f,
                24.f
            );

            row->setPosition({15.f, y - 10.f});
            this->addChild(row);

            auto label = CCLabelBMFont::create(
                ROWS[i].label,
                "bigFont.fnt"
            );

            label->setAnchorPoint({0.f, 0.5f});
            label->setScale(0.32f);
            label->setPosition({22.f, y + 2.f});
            label->setColor({190, 170, 220});
            this->addChild(label);

            auto input = TextInput::create(75.f, "0");
            input->setScale(0.55f);
            input->setFilter("0123456789");
            input->setString(
                std::to_string(stats->getStat(ROWS[i].stat))
            );

            input->setPosition({205.f, y + 2.f});
            this->addChild(input);
            m_inputs[i] = input;

            auto setSprite = ButtonSprite::create("SET");
            setSprite->setScale(0.65f);

            auto setButton = CCMenuItemSpriteExtra::create(
                setSprite,
                this,
                menu_selector(VoidGUI::onSet)
            );

            setButton->setTag(i);
            setButton->setPosition({270.f, y + 2.f});
            menu->addChild(setButton);

            y -= 27.f;
        }

        // Footer
        auto footer = CCLabelBMFont::create(
            "VOID SYSTEM // V1.0",
            "bigFont.fnt"
        );

        footer->setScale(0.28f);
        footer->setPosition({155.f, 12.f});
        footer->setColor({150, 105, 200});
        this->addChild(footer);

        return true;
    }

    void onSet(CCObject* sender) {
        int index = static_cast<CCNode*>(sender)->getTag();

        if (index < 0 || index >= ROW_COUNT)
            return;

        auto value = m_inputs[index]->getString();

        if (value.empty())
            return;

        int number = std::atoi(value.c_str());

        GameStatsManager::sharedState()->setStat(
            ROWS[index].stat,
            number
        );

        AppDelegate::get()->trySaveGame(false);

        Notification::create(
            "VOID: SAVED",
            NotificationIcon::Success
        )->show();
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto point = convertTouchToNodeSpace(touch);

        // Drag from header only
        if (point.x >= 0.f &&
            point.x <= 310.f &&
            point.y >= 250.f &&
            point.y <= 310.f) {

            m_dragging = true;
            m_lastTouch = touch->getLocation();
            return true;
        }

        return CCLayer::ccTouchBegan(touch, event);
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        if (m_dragging) {
            auto current = touch->getLocation();
            auto delta = ccpSub(current, m_lastTouch);

            setPosition(ccpAdd(getPosition(), delta));
            m_lastTouch = current;
            return;
        }

        CCLayer::ccTouchMoved(touch, event);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        m_dragging = false;
        CCLayer::ccTouchEnded(touch, event);
    }

    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override {
        m_dragging = false;
        CCLayer::ccTouchCancelled(touch, event);
    }
};

class $modify(CommandsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("VOID");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(CommandsMenuLayer::openVoid)
        );

        button->setID("commandsmod-button");

        auto size = CCDirector::sharedDirector()->getWinSize();

        // Above the player profile
        button->setPosition({
            100.f,
            size.height / 2.f + 105.f
        });

        menu->addChild(button);
        this->addChild(menu);

        return true;
    }

    void openVoid(CCObject*) {
        if (this->getChildByID("void-gui"))
            return;

        auto gui = VoidGUI::create();

        if (gui) {
            gui->setID("void-gui");
            this->addChild(gui, 100);
        }
    }
};
