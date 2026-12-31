#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <random>
#include <vector>
#include <string>

using namespace geode::prelude;

static const std::vector<std::string> s_splashes = {
    "Remember to save!",
    "Is this rate worthy?",
    "Needs more glow.",
    "One more object won't hurt...",
    "Did you playtest that transition?",
    "Definitely not a blind jump.",
    "Where did my triggers go?",
    "Object count is just a number.",
    "Oops, all spikes.",
    "Ctrl+Z is your best friend.",
    "Certified level editor moment.",
    "Don't forget to verify it!",
    "But is it possible with accurate hitboxes?"
};

class $modify(SplashEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorPauseLayer::init(editorLayer)) {
            return false;
        }

        // Pick a random splash text
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<size_t> dist(0, s_splashes.size() - 1);
        const std::string& chosenSplash = s_splashes[dist(rng)];

        // Create the label using GD's gold/chat font
        auto label = CCLabelBMFont::create(chosenSplash.c_str(), "chatFont.fnt");
        if (!label) {
            return true;
        }

        label->setID("editor-splash-text"_spr);
        label->setColor({255, 255, 100}); // Yellow like Minecraft splash texts
        label->setScale(0.65f);

        // Try to place it right under the object-count label in the top-left corner
        if (auto infoMenu = this->getChildByID("info-menu")) {
            if (auto objLabel = infoMenu->getChildByID("object-count-label")) {
                auto pos = objLabel->getPosition();
                label->setAnchorPoint({0.0f, 1.0f});
                label->setPosition({pos.x, pos.y - 16.0f});
                infoMenu->addChild(label);
                return true;
            }
        }

        // Fallback position if node IDs aren't found
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        label->setAnchorPoint({0.0f, 1.0f});
        label->setPosition({10.0f, winSize.height - 62.0f});
        this->addChild(label);

        return true;
    }
};
