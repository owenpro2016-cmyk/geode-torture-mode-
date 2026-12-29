#include <Geode/Geode.hpp>

#include "ChallengeManager.hpp"
#include "ChallengeRegistry.hpp"

#include <string>

using namespace geode::prelude;

namespace {
    torture::ChallengeManager g_challengeManager;
    constexpr int kChallengeListTag = 0x544D;

    std::string buildChallengeListText() {
        std::string text = "TORTURE MODE";
        const auto& active = g_challengeManager.activeChallenges();

        if (active.empty()) {
            text += "\\nEsperando retos...";
            return text;
        }

        for (const auto id : active) {
            const auto definition = g_challengeManager.findDefinition(id);
            const auto state = g_challengeManager.stateOf(id);

            text += "\\n";
            if (state == torture::ChallengeState::Failed) {
                text += "[FALLO] ";
            } else if (state == torture::ChallengeState::Completed) {
                text += "[OK] ";
            } else {
                text += "- ";
            }

            text += definition ? definition->name : "Reto desconocido";
        }

        return text;
    }
}

class $modify(TortureModePlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();

        auto label = cocos2d::CCLabelBMFont::create(
            buildChallengeListText().c_str(),
            "bigFont.fnt"
        );

        if (!label) {
            log::warn("Torture Mode: could not create the challenge list label.");
            return;
        }

        auto size = cocos2d::CCDirector::sharedDirector()->getWinSize();
        label->setAnchorPoint({0.f, 1.f});
        label->setPosition({12.f, size.height - 12.f});
        label->setScale(0.42f);
        label->setZOrder(999);
        label->setTag(kChallengeListTag);
        this->addChild(label);
    }

    void update(float dt) {
        PlayLayer::update(dt);

        auto label = typeinfo_cast<cocos2d::CCLabelBMFont*>(this->getChildByTag(kChallengeListTag));
        if (label) {
            const auto text = buildChallengeListText();
            label->setString(text.c_str());
        }
    }
};

$on_mod(Loaded) {
    torture::registerAllChallenges(g_challengeManager);

    log::info(
        "Torture Mode loaded. {} challenge definitions registered.",
        g_challengeManager.definitionCount()
    );
}
