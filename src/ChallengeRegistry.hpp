#pragma once

#include "ChallengeManager.hpp"

namespace torture {

/**
 * Registers the challenge catalogue.
 * Phase 1 intentionally leaves the catalogue empty; Phase 2 adds all 60
 * named challenge definitions.
 */
void registerAllChallenges(ChallengeManager& manager);

} // namespace torture
