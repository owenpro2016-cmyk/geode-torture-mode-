#include <Geode/Geode.hpp>

#include "ChallengeManager.hpp"
#include "ChallengeRegistry.hpp"

using namespace geode::prelude;

namespace {
    torture::ChallengeManager g_challengeManager;
}

$on_mod(Loaded) {
    torture::registerAllChallenges(g_challengeManager);

    log::info(
        "Torture Mode loaded. Challenge engine ready; {} challenge definitions registered.",
        g_challengeManager.definitionCount()
    );
}
