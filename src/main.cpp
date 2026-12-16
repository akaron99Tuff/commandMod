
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

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        this->setContentSize({310.f, 310.f});
        this->setPosition({
            (winSize.width - 310.f) / 2.f,
            (winSize.height - 310.f) / 2.f
        });

        auto background = CCLayerColor::create(
            ccc4(9, 8, 17, 245),
            310.f,
            310.f
        );
        this->addChild(background);

        auto border = CCLayerColor::create(
            ccc4(91, 55, 145, 255),
            310.f,
            2.f
        );
        border->setPosition({0.f, 308.f});
        this->addChild(border);

        auto title = CCLabelBMFont::create(
            "VOID // COMMANDS",
            "bigFont.fnt"
        );
        title->setScale(0.55f);
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({15.f, 285.f});
        this->addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "GEOMETRY DASH CONTROL PANEL",
            "goldFont.fnt"
        );
        subtitle->setScale(0.27f);
        subtitle->setAnchorPoint({0.f, 0.5f});
        subtitle->setPosition({15.f, 265.f});
        this->addChild(subtitle);

        auto closeSprite = ButtonSprite::create(
            "X",
            30,
            true,
            "goldFont.fnt",
            "GJ_button_04.png",
            30.f,
            0.7f
        );

        auto closeButton = CCMenuItemSpriteExtra::create(
            closeSprite,
            this,
            menu_selector(VoidGUI::onClose)
        );

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        closeButton->setPosition({290.f, 285.f});
        menu->addChild(closeButton);
        this->addChild(menu, 10);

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
            label->setScale(0.32f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({23.f, y + 2.f});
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

            auto setSprite = ButtonSprite::create(
                "SET",
                35,
                true,
                "goldFont.fnt",
                "GJ_button_04.png",
                30.f,
                0.65f
            );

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
            "VOID SYSTEM // V1.0",
            "bigFont.fnt"
        );
        footer->setScale(0.28f);
        footer->setPosition({155.f, 12.f});
        footer->setColor({160, 125, 210});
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

    bool ccTouchBegan(
        CCTouch* touch,
        CCEvent* event
    ) override {
        auto point = this->convertTouchToNodeSpace(touch);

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

    void ccTouchMoved(
        CCTouch* touch,
        CCEvent* event
    ) override {
        if (m_dragging) {
            auto current = touch->getLocation();
            auto delta = ccpSub(current, m_lastTouch);

            this->setPosition(
                ccpAdd(this->getPosition(), delta)
            );

            m_lastTouch = current;
            return;
        }

        CCLayer::ccTouchMoved(touch, event);
    }

    void ccTouchEnded(
        CCTouch* touch,
        CCEvent* event
    ) override {
        m_dragging = false;
        CCLayer::ccTouchEnded(touch, event);
    }

    void ccTouchCancelled(
        CCTouch* touch,
        CCEvent* event
    ) override {
        m_dragging = false;
        CCLayer::ccTouchCancelled(touch, event);
    }
};

class $modify(CommandsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto sprite = ButtonSprite::create("VOID");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(CommandsMenuLayer::openVoid)
        );

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto size = CCDirector::sharedDirector()->getWinSize();

        button->setPosition({
            size.width / 2.f - 45.f,
            size.height / 2.f + 90.f
        });

        menu->addChild(button);
        this->addChild(menu);

        return true;
    }

    void openVoid(CCObject*) {
        auto gui = VoidGUI::create();

        if (gui)
            this->addChild(gui, 100);
    }
};
