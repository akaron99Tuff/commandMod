#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

struct Currency {
    const char* label;
    std::function<int()> get;
    std::function<void(int)> set;
};

static std::vector<Currency> currencies() {
    auto gm = GameManager::get();
    return {
        {"Orbs",     [gm]{ return gm->getPlayerOrbs(); },     [gm](int v){ gm->setPlayerOrbs(v); }},
        {"Diamonds", [gm]{ return gm->getPlayerDiamonds(); }, [gm](int v){ gm->setPlayerDiamonds(v); }},
    };
}

class CommandsPopup : public Popup<> {
    std::vector<TextInput*> m_inputs;

public:
    static CommandsPopup* create() {
        auto ret = new CommandsPopup();
        if (ret && ret->initAnchored(260.f, 220.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool setup() override {
        this->setTitle("commandsMod");
        auto list = currencies();
        float y = 100.f;

        for (auto& c : list) {
            auto label = CCLabelBMFont::create(c.label, "bigFont.fnt");
            label->setScale(0.4f);
            label->setPosition({-80.f, y});
            m_mainLayer->addChild(label);

            auto input = TextInput::create(100.f, "0");
            input->setPosition({0.f, y});
            input->setFilter("0123456789");
            m_mainLayer->addChild(input);
            m_inputs.push_back(input);

            auto applyBtn = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("Apply"), this, menu_selector(CommandsPopup::onApply));
            applyBtn->setTag(static_cast<int>(m_inputs.size() - 1));
            auto menu = CCMenu::createWithItem(applyBtn);
            menu->setPosition({90.f, y});
            m_mainLayer->addChild(menu);

            y -= 40.f;
        }
        return true;
    }

    void onApply(CCObject* sender) {
        int idx = static_cast<CCNode*>(sender)->getTag();
        if (idx < 0 || idx >= static_cast<int>(m_inputs.size())) return;

        std::string text = m_inputs[idx]->getString();
        if (text.empty()) return;

        try {
            int value = std::stoi(text);
            currencies()[idx].set(value);
            FLAlertLayer::create("Done", "Value set.", "OK")->show();
        } catch (...) {
            FLAlertLayer::create("Error", "Enter a number.", "OK")->show();
        }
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
