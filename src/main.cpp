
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

public:
    static VoidGUI* create() {
        auto ret = new VoidGUI();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init())
            return false;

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

        auto line = CCLayerColor::create(
            ccc4(150, 75, 230, 255), W, 3.f
        );
        line->setPosition({0, H - 3});
        addChild(line);

        auto title = CCLabelBMFont::create(
            "VOID // COMMANDS", "bigFont.fnt"
        );
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({15, 285});
        title->setScale(0.48f);
        title->setColor({190, 130, 255});
        addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "CONTROL PANEL // V1.0", "goldFont.fnt"
        );
        subtitle->setAnchorPoint({0.f, 0.5f});
        subtitle->setPosition({15, 263});
        subtitle->setScale(0.27f);
        addChild(subtitle);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        addChild(menu, 10);

        auto closeButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("X"),
            this,
            menu_selector(VoidGUI::onClose)
        );
        closeButton->setPosition({290, 285});
        menu->addChild(closeButton);

        auto stats = GameStatsManager::sharedState();
        float y = 225.f;

        for (int i = 0; i < ROW_COUNT; i++) {
            auto row = CCLayerColor::create(
                ccc4(25, 20, 38, 255), 280, 24
            );
            row->setPosition({15, y - 10});
            addChild(row);

            auto label = CCLabelBMFont::create(
                ROWS[i].label, "bigFont.fnt"
            );
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({22, y + 2});
            label->setScale(0.30f);
            label->setColor({200, 180, 225});
            addChild(label);

            auto input = TextInput::create(70, "0");
            input->setScale(0.55f);
            input->setFilter("0123456789");
            input->setString(
                std::to_string(stats->getStat(ROWS[i].stat))
            );
            input->setPosition({205, y + 2});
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
            setButton->setPosition({270, y + 2});
            menu->addChild(setButton);

            y -= 27.f;
        }

        auto footer = CCLabelBMFont::create(
            "VOID SYSTEM", "bigFont.fnt"
        );
        footer->setScale(0.28f);
        footer->setPosition({155, 12});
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
            ROWS[index].stat, number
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
};

// Floating launcher

class VoidLauncher : public CCLayer {
    bool m_dragging = false;
    CCPoint m_lastTouch;
    CCMenuItemSpriteExtra* m_button = nullptr;

public:
    static VoidLauncher* create() {
        auto ret = new VoidLauncher();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init())
            return false;

        setTouchEnabled(true);
        setContentSize({180, 55});

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        addChild(menu, 5);

        auto circle = CCSprite::create("GJ_button_04.png");

        if (!circle)
            circle = CCSprite::create("GJ_button_01.png");

        if (!circle)
            return false;

        circle->setScale(0.85f);

        auto circleText = CCLabelBMFont::create(
            "V", "bigFont.fnt"
        );
        circleText->setScale(0.55f);
        circleText->setColor({210, 170, 255});

        auto circleNode = CCNode::create();
        circleNode->setContentSize({48, 48});
        circleNode->addChild(circle);
        circleNode->addChild(circleText);

        circle->setPosition({24, 24});
        circleText->setPosition({24, 24});

        m_button = CCMenuItemSpriteExtra::create(
            circleNode,
            this,
            menu_selector(VoidLauncher::openVoid)
        );

        m_button->setPosition({27, 27});
        menu->addChild(m_button);

        auto name = CCLabelBMFont::create(
            "commandsMod", "bigFont.fnt"
        );
        name->setAnchorPoint({0.f, 0.5f});
        name->setPosition({60, 27});
        name->setScale(0.38f);
        name->setColor({220, 210, 240});
        addChild(name);

        auto win = CCDirector::sharedDirector()->getWinSize();
        setPosition({20, win.height * 0.5f});

        return true;
    }

    void openVoid(CCObject*) {
        auto parent = getParent();

        if (!parent)
            return;

        if (parent->getChildByID("void-gui"))
            return;

        auto gui = VoidGUI::create();

        if (gui) {
            gui->setID("void-gui");
            parent->addChild(gui, 100);
        }
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        auto point = convertTouchToNodeSpace(touch);

        if (point.x >= 0 && point.x <= 180 &&
            point.y >= 0 && point.y <= 55) {
            m_dragging = true;
            m_lastTouch = touch->getLocation();
            return true;
        }

        return false;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) override {
        if (!m_dragging)
            return;

        auto current = touch->getLocation();
        auto delta = ccpSub(current, m_lastTouch);

        setPosition(ccpAdd(getPosition(), delta));
        m_lastTouch = current;
    }

    void ccTouchEnded(CCTouch*, CCEvent*) override {
        m_dragging = false;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_dragging = false;
    }
};

class $modify(CommandsMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto launcher = VoidLauncher::create();

        if (launcher) {
            launcher->setID("commandsmod-launcher");
            addChild(launcher, 100);
        }

        return true;
    }
};
