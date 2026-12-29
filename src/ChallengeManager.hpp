#pragma once

#include "Challenge.hpp"

#include <optional>
#include <random>
#include <unordered_map>
#include <vector>

namespace torture {

class ChallengeManager {
public:
    bool registerChallenge(const ChallengeDefinition& definition);
    void clearDefinitions();

    bool beginLevel();
    void endLevel();

    bool setActiveChallenges(const std::vector<ChallengeId>& ids);
    bool startRandomRound();
    bool updateRoundTimer(float deltaSeconds);

    bool completeChallenge(ChallengeId id);
    bool failChallenge(ChallengeId id);

    bool isLevelActive() const;
    bool hasFailedChallenge() const;
    std::size_t definitionCount() const;
    const std::vector<ChallengeId>& activeChallenges() const;
    std::optional<ChallengeDefinition> findDefinition(ChallengeId id) const;
    std::optional<ChallengeState> stateOf(ChallengeId id) const;

    unsigned int roundNumber() const;
    float secondsRemaining() const;
    float roundDuration() const;

private:
    std::unordered_map<ChallengeId, ChallengeDefinition> m_definitions;
    std::unordered_map<ChallengeId, ChallengeState> m_states;
    std::vector<ChallengeId> m_activeChallenges;
    std::vector<ChallengeId> m_previousRound;
    bool m_levelActive = false;
    bool m_hasFailedChallenge = false;
    unsigned int m_roundNumber = 0;
    float m_roundDuration = 0.f;
    float m_secondsRemaining = 0.f;
    std::mt19937 m_random{std::random_device{}()};

    void resetLevelState();
    float randomRoundDuration();
};

} // namespace torture
