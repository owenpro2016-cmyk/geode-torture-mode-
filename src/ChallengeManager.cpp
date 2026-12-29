#include "ChallengeManager.hpp"

#include <algorithm>
#include <unordered_set>

namespace torture {

bool ChallengeManager::registerChallenge(const ChallengeDefinition& definition) {
    if (definition.key.empty() || definition.name.empty() ||
        m_definitions.find(definition.id) != m_definitions.end()) {
        return false;
    }

    m_definitions.emplace(definition.id, definition);
    m_states.emplace(definition.id, ChallengeState::Registered);
    return true;
}

void ChallengeManager::clearDefinitions() {
    endLevel();
    m_definitions.clear();
    m_states.clear();
}

bool ChallengeManager::beginLevel() {
    if (m_levelActive) return false;
    resetLevelState();
    m_levelActive = true;
    return startRandomRound();
}

void ChallengeManager::endLevel() {
    resetLevelState();
    m_levelActive = false;
}

bool ChallengeManager::setActiveChallenges(const std::vector<ChallengeId>& ids) {
    if (!m_levelActive || ids.size() < kMinActiveChallenges ||
        ids.size() > kMaxActiveChallenges) return false;

    std::unordered_set<ChallengeId> uniqueIds;
    for (const auto id : ids) {
        if (m_definitions.find(id) == m_definitions.end() ||
            !uniqueIds.insert(id).second) return false;
    }

    for (const auto id : m_activeChallenges) {
        auto state = m_states.find(id);
        if (state != m_states.end() && state->second == ChallengeState::Active)
            state->second = ChallengeState::Registered;
    }

    m_activeChallenges = ids;
    for (const auto id : m_activeChallenges)
        m_states[id] = ChallengeState::Active;

    return true;
}

bool ChallengeManager::startRandomRound() {
    if (!m_levelActive || m_definitions.size() < kMinActiveChallenges) return false;

    ++m_roundNumber;
    std::vector<ChallengeId> eligible;
    std::vector<ChallengeId> extreme;

    for (const auto& [id, definition] : m_definitions) {
        if (definition.difficulty == Difficulty::Extreme) {
            if (m_roundNumber % 4 == 0) extreme.push_back(id);
        } else {
            // Absurd challenges remain eligible even in an extreme round.
            eligible.push_back(id);
        }
    }

    std::shuffle(eligible.begin(), eligible.end(), m_random);
    std::shuffle(extreme.begin(), extreme.end(), m_random);

    const std::size_t count = std::uniform_int_distribution<std::size_t>(
        kMinActiveChallenges, kMaxActiveChallenges
    )(m_random);

    std::vector<ChallengeId> selected;
    selected.reserve(count);

    if (m_roundNumber % 4 == 0 && !extreme.empty()) {
        selected.push_back(extreme.front());
    }

    for (const auto id : eligible) {
        if (selected.size() >= count) break;
        selected.push_back(id);
    }

    if (selected.size() < kMinActiveChallenges) return false;

    // Avoid repeating the exact same challenge when alternatives exist.
    if (selected.size() > 1 && selected == m_previousRound) {
        std::reverse(selected.begin(), selected.end());
    }

    if (!setActiveChallenges(selected)) return false;

    m_previousRound = selected;
    m_roundDuration = randomRoundDuration();
    m_secondsRemaining = m_roundDuration;
    return true;
}

bool ChallengeManager::updateRoundTimer(float deltaSeconds) {
    if (!m_levelActive || m_hasFailedChallenge || deltaSeconds <= 0.f) return false;

    m_secondsRemaining -= deltaSeconds;
    if (m_secondsRemaining > 0.f) return false;

    return startRandomRound();
}

bool ChallengeManager::completeChallenge(ChallengeId id) {
    const auto state = m_states.find(id);
    if (!m_levelActive || state == m_states.end() ||
        state->second != ChallengeState::Active) return false;

    state->second = ChallengeState::Completed;
    m_activeChallenges.erase(
        std::remove(m_activeChallenges.begin(), m_activeChallenges.end(), id),
        m_activeChallenges.end()
    );
    return true;
}

bool ChallengeManager::failChallenge(ChallengeId id) {
    const auto state = m_states.find(id);
    if (!m_levelActive || state == m_states.end() ||
        state->second != ChallengeState::Active) return false;

    state->second = ChallengeState::Failed;
    m_hasFailedChallenge = true;
    return true;
}

bool ChallengeManager::isLevelActive() const { return m_levelActive; }
bool ChallengeManager::hasFailedChallenge() const { return m_hasFailedChallenge; }
std::size_t ChallengeManager::definitionCount() const { return m_definitions.size(); }
const std::vector<ChallengeId>& ChallengeManager::activeChallenges() const { return m_activeChallenges; }

std::optional<ChallengeDefinition> ChallengeManager::findDefinition(ChallengeId id) const {
    const auto it = m_definitions.find(id);
    if (it == m_definitions.end()) return std::nullopt;
    return it->second;
}

std::optional<ChallengeState> ChallengeManager::stateOf(ChallengeId id) const {
    const auto it = m_states.find(id);
    if (it == m_states.end()) return std::nullopt;
    return it->second;
}

unsigned int ChallengeManager::roundNumber() const { return m_roundNumber; }
float ChallengeManager::secondsRemaining() const { return m_secondsRemaining; }
float ChallengeManager::roundDuration() const { return m_roundDuration; }

float ChallengeManager::randomRoundDuration() {
    return std::uniform_real_distribution<float>(8.f, 20.f)(m_random);
}

void ChallengeManager::resetLevelState() {
    m_activeChallenges.clear();
    m_previousRound.clear();
    m_hasFailedChallenge = false;
    m_roundNumber = 0;
    m_roundDuration = 0.f;
    m_secondsRemaining = 0.f;

    for (auto& [id, state] : m_states)
        state = ChallengeState::Registered;
}

} // namespace torture
