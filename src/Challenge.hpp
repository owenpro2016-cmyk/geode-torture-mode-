#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace torture {

using ChallengeId = std::uint8_t;

enum class Difficulty : std::uint8_t {
    Easy,
    Hard,
    Extreme,
    Absurd
};

enum class ChallengeState : std::uint8_t {
    Registered,
    Active,
    Completed,
    Failed
};

struct ChallengeDefinition {
    ChallengeId id = 0;
    std::string key;
    std::string name;
    Difficulty difficulty = Difficulty::Easy;
};

struct ChallengeSnapshot {
    ChallengeId id = 0;
    ChallengeState state = ChallengeState::Registered;
};

constexpr std::size_t kMinActiveChallenges = 2;
constexpr std::size_t kMaxActiveChallenges = 5;
constexpr std::size_t kPlannedChallengeCount = 60;

} // namespace torture
