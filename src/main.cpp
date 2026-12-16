
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct StatRow {
    const char* label;
    const char* stat;
};

static const StatRow ROWS[] = {
    {"Stars", "6"},
    {"Moons", "28"},
    {"Gold Coins", "8"},
    {"Silver Coins", "12"},
    {"Orbs", "14"},
    {"Diamonds", "13"},
    {"Diamond Shards", "29"},
    {"Demon Keys", "21"}
};

constexpr int ROW_COUNT = 8;

class CommandsPopup : public Popup {
protected:
    TextInput* m_inputs[ROW_COUNT] = {};

    bool init(float width, float height) {
        if (!Popup::init(width, height))
            return false;

        this->setTitle("commandsMod");

        auto stats = GameStatsManager::sharedState();

        float y = 105.f;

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
                {-115.f, y}
            );

            auto input = TextInput::create(100.f, "0");
            input->setScale(0.7f);
            input->setFilter("0123456789");
            input->setString(
                std::to_string(stats->getStat(ROWS[i].stat))
            );

            m_mainLayer->addChildAtPosition(
                input,
                Anchor::Center,
                {20.f, y}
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
                {110.f, y}
            );

            y -= 27.f;
        }

        return true;
    }

    void onSet(CCObject* sender) {
        int index = static_cast<CCNode*>(sender)->getTag();

        if (index < 0 || index >= ROW_COUNT)
            return;

        auto valueText = m_inputs[index]->getString();

        if (valueText.empty())
            return;

        int value = std::atoi(valueText.c_str());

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

public:
    static CommandsPopup* create() {
        auto popup = new CommandsPopup();

        if (popup->init(280.f, 290.f)) {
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

        auto menu = CCMenu::create();

        if (!menu)
            return true;

        menu->setID("commandsmod-menu");
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("Commands");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(CommandsMenuLayer::onCommands)
        );

        button->setID("commandsmod-button");

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        button->setPosition({
            winSize.width / 2.f - 45.f,
            winSize.height / 2.f + 90.f
        });

        menu->addChild(button);
        this->addChild(menu);

        return true;
    }

    void onCommands(CCObject*) {
        auto popup = CommandsPopup::create();

        if (popup)
            popup->show();
    }
};
