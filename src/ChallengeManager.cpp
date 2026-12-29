#include "ChallengeManager.hpp"

#include <algorithm>
#include <unordered_set>

namespace torture {

bool ChallengeManager::registerChallenge(const ChallengeDefinition& definition) {
    if (definition.key.empty() || m_definitions.find(definition.id) != m_definitions.end()) {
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
    if (m_levelActive) {
        return false;
    }

    resetLevelState();
    m_levelActive = true;
    return true;
}

void ChallengeManager::endLevel() {
    resetLevelState();
    m_levelActive = false;
}

bool ChallengeManager::setActiveChallenges(const std::vector<ChallengeId>& ids) {
    if (!m_levelActive ||
        ids.size() < kMinActiveChallenges ||
        ids.size() > kMaxActiveChallenges) {
        return false;
    }

    std::unordered_set<ChallengeId> uniqueIds;
    for (const auto id : ids) {
        if (m_definitions.find(id) == m_definitions.end() ||
            !uniqueIds.insert(id).second) {
            return false;
        }
    }

    for (const auto id : m_activeChallenges) {
        auto state = m_states.find(id);
        if (state != m_states.end() && state->second == ChallengeState::Active) {
            state->second = ChallengeState::Registered;
        }
    }

    m_activeChallenges = ids;
    for (const auto id : m_activeChallenges) {
        m_states[id] = ChallengeState::Active;
    }

    return true;
}

bool ChallengeManager::completeChallenge(ChallengeId id) {
    const auto state = m_states.find(id);
    if (!m_levelActive || state == m_states.end() ||
        state->second != ChallengeState::Active) {
        return false;
    }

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
        state->second != ChallengeState::Active) {
        return false;
    }

    state->second = ChallengeState::Failed;
    m_hasFailedChallenge = true;
    return true;
}

bool ChallengeManager::isLevelActive() const {
    return m_levelActive;
}

bool ChallengeManager::hasFailedChallenge() const {
    return m_hasFailedChallenge;
}

std::size_t ChallengeManager::definitionCount() const {
    return m_definitions.size();
}

const std::vector<ChallengeId>& ChallengeManager::activeChallenges() const {
    return m_activeChallenges;
}

std::optional<ChallengeDefinition> ChallengeManager::findDefinition(ChallengeId id) const {
    const auto it = m_definitions.find(id);
    if (it == m_definitions.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<ChallengeState> ChallengeManager::stateOf(ChallengeId id) const {
    const auto it = m_states.find(id);
    if (it == m_states.end()) {
        return std::nullopt;
    }
    return it->second;
}

void ChallengeManager::resetLevelState() {
    m_activeChallenges.clear();
    m_hasFailedChallenge = false;

    for (auto& [id, state] : m_states) {
        state = ChallengeState::Registered;
    }
}

} // namespace torture
