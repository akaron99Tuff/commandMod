
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct StatRow {
    const char* label;
    const char* stat;
};

static constexpr StatRow ROWS[] = {
    {"Stars", "6"},
    {"Moons", "28"},
    {"Gold Coins", "8"},
    {"Silver Coins", "12"},
    {"Orbs", "14"},
    {"Diamonds", "13"},
    {"Diamond Shards", "29"},
    {"Demon Keys", "21"},
};

constexpr int ROW_COUNT = 8;

class CommandsPopup : public Popup {
protected:
    TextInput* m_inputs[ROW_COUNT] = {};
    bool m_dragging = false;

    bool init(float width, float height) {
        if (!Popup::init(width, height))
            return false;

        setTitle("commandsMod");

        auto stats = GameStatsManager::sharedState();

        float y = height / 2.f - 60.f;

        for (int i = 0; i < ROW_COUNT; i++) {
            auto label = CCLabelBMFont::create(
                ROWS[i].label,
                "bigFont.fnt"
            );

            label->setScale(0.4f);
            label->setAnchorPoint({0.f, 0.5f});

            m_mainLayer->addChildAtPosition(
                label,
                Anchor::Center,
                {-130.f, y}
            );

            auto input = TextInput::create(110.f, "0");

            input->setScale(0.7f);
            input->setFilter("0123456789");

            input->setString(
                std::to_string(stats->getStat(ROWS[i].stat))
            );

            m_mainLayer->addChildAtPosition(
                input,
                Anchor::Center,
                {30.f, y}
            );

            m_inputs[i] = input;

            auto sprite = ButtonSprite::create("Set");
            sprite->setScale(0.6f);

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(CommandsPopup::onSet)
            );

            button->setTag(i);

            m_buttonMenu->addChildAtPosition(
                button,
                Anchor::Center,
                {115.f, y}
            );

            y -= 30.f;
        }

        return true;
    }

    void onSet(CCObject* sender) {
        int index = static_cast<CCNode*>(sender)->getTag();

        if (index < 0 || index >= ROW_COUNT)
            return;

        auto text = m_inputs[index]->getString();

        if (text.empty())
            return;

        int value = std::atoi(text.c_str());

        GameStatsManager::sharedState()->setStat(
            ROWS[index].stat,
            value
        );

        AppDelegate::get()->trySaveGame(false);

        Notification::create(
            "Saved",
            NotificationIcon::Success
        )->show();
    }

    bool ccTouchBegan(
        CCTouch* touch,
        CCEvent* event
    ) override {
        auto position = m_mainLayer->convertTouchToNodeSpace(touch);
        auto size = m_mainLayer->getContentSize();

        if (
            position.x >= 0 &&
            position.x <= size.width &&
            position.y >= size.height - 45.f &&
            position.y <= size.height
        ) {
            m_dragging = true;
            return true;
        }

        return Popup::ccTouchBegan(touch, event);
    }

    void ccTouchMoved(
        CCTouch* touch,
        CCEvent* event
    ) override {
        if (m_dragging) {
            m_mainLayer->setPosition(
                ccpAdd(
                    m_mainLayer->getPosition(),
                    touch->getDelta()
                )
            );
            return;
        }

        Popup::ccTouchMoved(touch, event);
    }

    void ccTouchEnded(
        CCTouch* touch,
        CCEvent* event
    ) override {
        m_dragging = false;
        Popup::ccTouchEnded(touch, event);
    }

public:
    static CommandsPopup* create() {
        auto popup = new CommandsPopup();

        if (popup->init(300.f, 300.f)) {
            popup->autorelease();
            return popup;
        }

        delete popup;
        return nullptr;
    }
};

class $modify(CommandsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto buttonSprite = ButtonSprite::create("commandsMod");

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(CommandsMenuLayer::onCommands)
        );

        button->setID("commandsmod-button");

        button->setScale(0.65f);

        m_buttonMenu->addChild(
            button,
            100
        );

        button->setPosition(
            ccp(
                CCDirector::sharedDirector()->getWinSize().width / 2.f,
                25.f
            )
        );

        return true;
    }

    void onCommands(CCObject*) {
        auto popup = CommandsPopup::create();

        if (popup)
            popup->show();
    }
};
