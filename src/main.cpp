#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// Names are the likely GD ones. Any that fail to build need checking.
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

class CommandsPopup : public Popup {
    std::vector<TextInput*> m_inputs;

public:
    static CommandsPopup* create() {
        auto ret = new CommandsPopup();
        if (ret && ret->init(260.f, 220.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

protected:
    bool init(float width, float height) {
        if (!Popup::init(width, height))
            return false;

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
            auto menu = CCMenu::createWithItem(a