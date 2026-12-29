#pragma once

#include "Challenge.hpp"

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace torture {

/**
 * Owns challenge definitions and the state of the current level.
 *
 * Deliberately does not select random challenges, run timers, draw UI,
 * inspect player input, or kill the player. Those responsibilities belong
 * to later development phases.
 */
class ChallengeManager {
public:
    bool registerChallenge(const ChallengeDefinition& definition);
    void clearDefinitions();

    bool beginLevel();
    void endLevel();

    bool setActiveChallenges(const std::vector<ChallengeId>& ids);
    bool completeChallenge(ChallengeId id);
    bool failChallenge(ChallengeId id);

    bool isLevelActive() const;
    bool hasFailedChallenge() const;
    std::size_t definitionCount() const;
    const std::vector<ChallengeId>& activeChallenges() const;
    std::optional<ChallengeDefinition> findDefinition(ChallengeId id) const;
    std::optional<ChallengeState> stateOf(ChallengeId id) const;

private:
    std::unordered_map<ChallengeId, ChallengeDefinition> m_definitions;
    std::unordered_map<ChallengeId, ChallengeState> m_states;
    std::vector<ChallengeId> m_activeChallenges;
    bool m_levelActive = false;
    bool m_hasFailedChallenge = false;

    void resetLevelState();
};

} // namespace torture
