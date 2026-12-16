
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

        setTouchEnabled(true);

        constexpr float W = 310.f;
        constexpr float H = 310.f;

        setContentSize({W, H});

        auto win = CCDirector::sharedDirector()->getWinSize();

        setPosition({
            (win.width - W) / 2.f,
            (win.height - H) / 2.f
        });

        auto bg = CCLayerColor::create(
            ccc4(8, 7, 15, 245), W, H
        );
        addChild(bg);

        auto topLine = CCLayerColor::create(
            ccc4(150, 75, 230, 255), W, 3.f
        );
        topLine->setPosition({0, H - 3});
        addChild(topLine);

        auto title = CCLabelBMFont::create(
            "VOID // COMMANDS", "bigFont.fnt"
        );
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({15.f, 285.f});
        title->setScale(0.48f);
        title->setColor({190, 130, 255});
        addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "CONTROL PANEL // V1.0", "goldFont.fnt"
        );
        subtitle->setAnchorPoint({0.f, 0.5f});
        subtitle->setPosition({15.f, 263.f});
        subtitle->setScale(0.27f);
        addChild(subtitle);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        addChild(menu, 10);

        auto closeSprite = ButtonSprite::create("X");
        auto closeButton = CCMenuItemSpriteExtra::create(
            closeSprite,
            this,
            menu_selector(VoidGUI::onClose)
        );
        closeButton->setPosition({290.f, 285.f});
        menu->addChild(closeButton);

        auto stats = GameStatsManager::sharedState();
        float y = 225.f;

        for (int i = 0; i < ROW_COUNT; i++) {
            auto row = CCLayerColor::create(
                ccc4(25, 20, 38, 255),
                280.f,
                24.f
            );
            row->setPosition({15.f, y - 10.f});
            addChild(row);

            auto label = CCLabelBMFont::create(
                ROWS[i].label, "bigFont.fnt"
            );
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({22.f, y + 2.f});
            label->setScale(0.30f);
            label->setColor({200, 180, 225});
            addChild(label);

            auto input = TextInput::create(70.f, "0");
            input->setScale(0.55f);
            input->setFilter("0123456789");
            input->setString(
                std::to_string(stats->getStat(ROWS[i].stat))
            );
            input->setPosition({205.f, y + 2.f});
            addChild(input);

            m_inputs[i] = input;

            auto setSprite = ButtonSprite::create("SET");
            setSprite->setScale(0.6f);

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

        auto footer = CCLabelBMFont::create(
            "VOID SYSTEM", "bigFont.fnt"
        );
        footer->setScale(0.28f);
        footer->setPosition({155.f, 12.f});
        footer->setColor({150, 105, 200});
        addChild(footer);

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
        removeFromParentAndCleanup(true);
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto point = convertTouchToNodeSpace(touch);

        if (point.x >= 0 && point.x <= 310 &&
            point.y >= 250 && point.y <= 310) {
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
        if (!menu)
            return true;

        menu->setPosition({0, 0});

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
            size.width * 0.10f,
            size.height * 0.65f
        });

        menu->addChild(button);
        addChild(menu);

        return true;
    }

    void openVoid(CCObject*) {
        if (getChildByID("void-gui"))
            return;

        auto gui = VoidGUI::create();

        if (gui) {
            gui->setID("void-gui");
            addChild(gui, 100);
        }
    }
};
