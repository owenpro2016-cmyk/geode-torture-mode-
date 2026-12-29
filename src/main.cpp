#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include "ChallengeManager.hpp"
#include "ChallengeRegistry.hpp"

#include <string>

using namespace geode::prelude;

namespace {
    torture::ChallengeManager g_challengeManager;
    PlayLayer* g_activeLayer = nullptr;

    constexpr int kChallengeListTag = 0x544D;

    bool g_buttonHeld = false;
    float g_buttonHoldSeconds = 0.f;
    bool g_pendingFailure = false;
    bool g_deathTriggered = false;
    unsigned int g_lastRoundNumber = 0;

    bool hasActiveChallenge(const std::string& key) {
        for (const auto id : g_challengeManager.activeChallenges()) {
            const auto definition = g_challengeManager.findDefinition(id);
            if (definition && definition->key == key) return true;
        }
        return false;
    }

    void failChallenge(const std::string& key) {
        for (const auto id : g_challengeManager.activeChallenges()) {
            const auto definition = g_challengeManager.findDefinition(id);
            if (definition && definition->key == key) {
                if (g_challengeManager.failChallenge(id)) {
                    g_pendingFailure = true;
                }
                return;
            }
        }
    }

    void clearRuntimeInput() {
        g_buttonHeld = false;
        g_buttonHoldSeconds = 0.f;
        g_pendingFailure = false;
        g_deathTriggered = false;
        g_lastRoundNumber = 0;
    }

    std::string buildChallengeListText(bool practiceMode) {
        if (practiceMode) return "TORTURE MODE\nPractice Mode\nRetos desactivados";

        std::string text = "TORTURE MODE";
        const auto& active = g_challengeManager.activeChallenges();

        text += "\nRonda " + std::to_string(g_challengeManager.roundNumber());
        text += " | " + std::to_string(static_cast<int>(g_challengeManager.secondsRemaining())) + "s";

        if (active.empty()) {
            text += "\nPreparando retos...";
            return text;
        }

        for (const auto id : active) {
            const auto definition = g_challengeManager.findDefinition(id);
            text += "\n- ";
            text += definition ? definition->name : "Reto desconocido";
        }
        return text;
    }
}

class $modify(TortureModePlayLayer, PlayLayer) {
    struct Fields {
        Ref<cocos2d::CCLabelBMFont> challengeLabel;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        g_activeLayer = this;
        clearRuntimeInput();

        if (!m_isPracticeMode) {
            g_challengeManager.endLevel();
            g_challengeManager.beginLevel();
            g_lastRoundNumber = g_challengeManager.roundNumber();
        } else {
            g_challengeManager.endLevel();
        }

        // Create the HUD during init, matching the normal Geode PlayLayer pattern.
        // Keeping a Ref also avoids relying on a tag lookup every frame.
        auto label = cocos2d::CCLabelBMFont::create(
            buildChallengeListText(m_isPracticeMode).c_str(), "chatFont.fnt"
        );
        if (label) {
            auto size = cocos2d::CCDirector::sharedDirector()->getWinSize();
            label->setAnchorPoint({0.f, 1.f});
            label->setPosition({6.f, size.height - 16.f});
            label->setScale(0.5f);
            label->setOpacity(230);
            label->setZOrder(1000);
            label->setTag(kChallengeListTag);
            this->addChild(label);
            m_fields->challengeLabel = label;
        } else {
            log::error("Torture Mode: failed to create HUD label.");
        }

        log::info("Torture Mode: PlayLayer initialized; practice={}", m_isPracticeMode);
        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        // Practice Mode is always excluded. Switching back to normal mode
        // starts a fresh round rather than reusing stale challenge state.
        if (m_isPracticeMode) {
            if (g_challengeManager.isLevelActive()) g_challengeManager.endLevel();
            clearRuntimeInput();
        } else if (!g_challengeManager.isLevelActive()) {
            clearRuntimeInput();
            g_challengeManager.beginLevel();
            g_lastRoundNumber = g_challengeManager.roundNumber();
        }

        if (!m_isPracticeMode && g_challengeManager.isLevelActive() &&
            !g_challengeManager.hasFailedChallenge()) {
            g_challengeManager.updateRoundTimer(dt);

            if (g_lastRoundNumber != g_challengeManager.roundNumber()) {
                g_lastRoundNumber = g_challengeManager.roundNumber();
                g_buttonHoldSeconds = 0.f;
            }

            if (g_buttonHeld) {
                g_buttonHoldSeconds += dt;
                if (hasActiveChallenge("short_holds") && g_buttonHoldSeconds > 1.f) {
                    failChallenge("short_holds");
                }
                if (hasActiveChallenge("long_hold_limit") && g_buttonHoldSeconds > 2.f) {
                    failChallenge("long_hold_limit");
                }
            }
        }

        auto label = m_fields->challengeLabel.data();
        if (label) {
            label->setVisible(true);
            const auto text = buildChallengeListText(m_isPracticeMode);
            label->setString(text.c_str());
        }

        // Defer the forced death until PlayLayer::update has returned.
        if (g_pendingFailure && !g_deathTriggered && !m_isPracticeMode &&
            m_player1 && !m_player1->m_isDead) {
            g_deathTriggered = true;
            g_pendingFailure = false;
            PlayLayer::destroyPlayer(m_player1, nullptr);
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        clearRuntimeInput();

        if (m_isPracticeMode) {
            g_challengeManager.endLevel();
        } else {
            g_challengeManager.endLevel();
            g_challengeManager.beginLevel();
            g_lastRoundNumber = g_challengeManager.roundNumber();
        }
    }

    void onQuit() {
        g_challengeManager.endLevel();
        clearRuntimeInput();
        if (g_activeLayer == this) g_activeLayer = nullptr;
        PlayLayer::onQuit();
    }
};

class $modify(TortureModeBaseGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        // Button 1 is the jump input. Only inspect the active PlayLayer,
        // never editor/replay/other gameplay layers.
        if (g_activeLayer && static_cast<GJBaseGameLayer*>(g_activeLayer) == this &&
            isPlayer1 && button == 1 &&
            !g_activeLayer->m_isPracticeMode &&
            g_challengeManager.isLevelActive() &&
            !g_challengeManager.hasFailedChallenge()) {
            if (down) {
                const float elapsed =
                    g_challengeManager.roundDuration() -
                    g_challengeManager.secondsRemaining();

                if (hasActiveChallenge("no_jump_window") && elapsed < 2.f) {
                    failChallenge("no_jump_window");
                }

                g_buttonHeld = true;
                g_buttonHoldSeconds = 0.f;
            } else {
                g_buttonHeld = false;
                g_buttonHoldSeconds = 0.f;
            }
        }

        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

$on_mod(Loaded) {
    torture::registerAllChallenges(g_challengeManager);
    log::info(
        "Torture Mode loaded. {} challenge definitions registered.",
        g_challengeManager.definitionCount()
    );
}
