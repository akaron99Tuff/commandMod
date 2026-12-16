#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

struct Row { const char* label; const char* stat; };
static const Row ROWS[] = {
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
    TextInput* m_inputs[ROW_COUNT] = {};
    bool m_dragging = false;

public:
    static CommandsPopup* create() {
        auto ret = new CommandsPopup();
        if (ret->init(300.f, 300.f)) {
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
        auto stats = GameStatsManager::sharedState();
        float y = h / 2.f - 60.f;

        for (int i = 0; i < ROW_COUNT; i++) {
            auto label = CCLabelBMFont::create(ROWS[i].label, "bigFont.fnt");
            label->setScale(0.4f);
            label->setAnchorPoint({0.f, 0.5f});
            m_mainLayer->addChildAtPosition(label, Anchor::Center, {-130.f, y});

            auto input = TextInput::create(110.f, "0");
            input->setScale(0.7f);
            input->setFilter("0123456789");
            input->setString(std::to_string(stats->getStat(ROWS[i].stat)));
            m_mainLayer->addChildAtPosition(input, Anchor::Center, {30.f, y});
            m_inputs[i] = input;

            auto spr = ButtonSprite::create("Set");
            spr->setScale(0.6f);
            auto btn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(CommandsPopup::onSet));
            btn->setTag(i);
            m_buttonMenu->addChildAtPosition(btn, Anchor::Center, {115.f, y});

            y -= 30.f;
        }
        return true;
    }

    void onSet(CCObject* sender) {
        int i = static_cast<CCNode*>(sender)->getTag();
        auto text = m_inputs[i]->getString();
        if (text.empty()) return;
        int value = std::atoi(text.c_str());
        GameStatsManager::sharedState()->setStat(ROWS[i].stat, value);
        AppDelegate::get()->trySaveGame(false);
        Notification::create("Saved", NotificationIcon::Success)->show();
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto p = m_mainLayer->convertTouchToNodeSpace(touch);
        auto size = m_mainLayer->getContentSize();
        if (p.x >= 0 && p.x <= size.width &&
            p.y >= size.height - 45.f && p.y <= size.height) {
            m_dragging = true;
            return true;
        }
        return Popup::ccTouchBegan(touch, event);
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        if (m_dragging) {
            m_mainLayer->setPosition(
                ccpAdd(m_mainLayer->getPosition(), touch->getDelta()));
            return;
        }
        Popup::ccTouchMoved(touch, event);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (m_dragging) {
            m_dr
