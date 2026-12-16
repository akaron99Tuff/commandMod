#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct Row { const char* label; const char* stat; };
static const Row ROWS[] = {
    {"Orbs", "14"},
    {"Diamonds", "13"},
};

class CommandsPopup : public Popup {
    TextInput* m_in[2] = {nullptr, nullptr};

public:
    static CommandsPopup* create() {
        auto ret = new CommandsPopup();
        if (ret->init(260.f, 200.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

protected:
    bool init(float w, float h) {
        if (!Popup::init(w, h)) return false;
        this->setTitle("commandsMod");
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);
        float y = h - 70.f;
        for (int i = 0; i < 2; i++) {
            auto label = CCLabelBMFont::create(ROWS[i].label, "bigFont.fnt");
            label->setScale(0.4f);
            label->setPosition({50.f, y});
            m_mainLayer->addChild(label);
            m_in[i] = TextInput::create(90.f, "0");
            m_in[i]->setFilter("0123456789");
            m_in[i]->setPosition({130.f, y});
            m_mainLayer->addChild(m_in[i]);
            auto btn = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("Set"), this, menu_selector(CommandsPopup::onSet));
            btn->setTag(i);
            btn->setPosition({215.f, y});
            menu->addChild(btn);
            y -= 50.f;
        }
        return true;
    }

    void onSet(CCObject* sender) {
        int i = static_cast<CCNode*>(sender)->getTag();
        auto text = m_in[i]->getString();
        if (text.empty()) return;
        int value = std::atoi(text.c_str());
        GameStatsManager::sharedState()->setStat(ROWS[i].stat, value);
        FLAlertLayer::create("Done", "Value set.", "OK")->show();
    }
};

class $modify(CommandsMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Cmds"), this, menu_selector(CommandsMenu::onOpen));
        auto menu = CCMenu::createWithItem(btn);
        menu->setPosition({60.f, 60.f});
        this->addChild(menu);
        return true;
    }

    void onOpen(CCObject*) {
        CommandsPopup::create()->show();
    }
};