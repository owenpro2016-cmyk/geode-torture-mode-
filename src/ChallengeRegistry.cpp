#include "ChallengeRegistry.hpp"

#include <array>

namespace torture {

void registerAllChallenges(ChallengeManager& manager) {
    static constexpr std::array<ChallengeDefinition, kPlannedChallengeCount> challenges{{
        {1, "no_music", "Sin música", Difficulty::Easy},
        {2, "short_holds", "Pulsaciones de máximo 1 segundo", Difficulty::Easy},
        {3, "circle_timing", "Salta solo con la señal circular", Difficulty::Easy},
        {4, "visual_flip", "Pantalla invertida", Difficulty::Easy},
        {5, "no_jump_window", "No saltar durante 2 segundos", Difficulty::Easy},
        {6, "volume_change", "Indicador de volumen cambiante", Difficulty::Easy},
        {7, "hide_percent", "Porcentaje oculto", Difficulty::Easy},
        {8, "no_triple_jump", "Prohibido hacer 3 saltos seguidos", Difficulty::Easy},
        {9, "background_shift", "Fondo cambiante", Difficulty::Easy},
        {10, "disable_effects", "Efectos visuales desactivados", Difficulty::Easy},
        {11, "long_hold_limit", "Pulsaciones de máximo 2 segundos", Difficulty::Easy},
        {12, "icon_scale", "Tamaño del icono cambiante", Difficulty::Easy},
        {13, "hide_progress", "Indicadores de progreso ocultos", Difficulty::Easy},
        {14, "ground_color", "Suelo de color cambiante", Difficulty::Easy},
        {15, "minimal_ui", "Interfaz minimalista", Difficulty::Easy},
        {16, "horizontal_flip", "Elementos invertidos", Difficulty::Easy},
        {17, "hide_particles", "Partículas ocultas", Difficulty::Easy},
        {18, "obstacle_color", "Obstáculos de color cambiante", Difficulty::Easy},
        {19, "distractor_message", "Mensaje distractor", Difficulty::Easy},
        {20, "cursor_style", "Cursor visual cambiante", Difficulty::Easy},

        {21, "gravity_visual", "Gravedad visual alterada", Difficulty::Hard},
        {22, "hide_icon", "Icono oculto temporalmente", Difficulty::Hard},
        {23, "animation_speed", "Animaciones aceleradas", Difficulty::Hard},
        {24, "color_scheme", "Esquema de colores alternante", Difficulty::Hard},
        {25, "hide_ground", "Suelo oculto", Difficulty::Hard},
        {26, "obstacle_blink", "Obstáculos parpadeantes", Difficulty::Hard},
        {27, "fake_indicators", "Indicadores falsos", Difficulty::Hard},
        {28, "portal_scale", "Portales de tamaño cambiante", Difficulty::Hard},
        {29, "hide_orbs", "Orbes ocultos", Difficulty::Hard},
        {30, "rotate_scene", "Escenario girado visualmente", Difficulty::Hard},
        {31, "blur", "Desenfoque visual", Difficulty::Hard},
        {32, "particle_fade", "Partículas intermitentes", Difficulty::Hard},
        {33, "icon_appearance", "Apariencia del icono cambiante", Difficulty::Hard},
        {34, "hide_coins", "Monedas ocultas", Difficulty::Hard},
        {35, "decoration_toggle", "Decoraciones intermitentes", Difficulty::Hard},
        {36, "screen_distortion", "Distorsión visual", Difficulty::Hard},
        {37, "hide_attempts", "Contador de intentos oculto", Difficulty::Hard},
        {38, "ui_color", "Color de interfaz cambiante", Difficulty::Hard},
        {39, "visual_shake", "Vibración visual", Difficulty::Hard},
        {40, "random_messages", "Mensajes distractores aleatorios", Difficulty::Hard},

        {41, "reverse_scroll", "Desplazamiento visual invertido", Difficulty::Extreme},
        {42, "hide_all_progress", "Todo el progreso oculto", Difficulty::Extreme},
        {43, "blur_distortion", "Desenfoque y distorsión", Difficulty::Extreme},
        {44, "scene_flash", "Escenario parpadeante", Difficulty::Extreme},
        {45, "hide_decorations", "Decoraciones ocultas", Difficulty::Extreme},
        {46, "rapid_colors", "Colores cambiantes constantemente", Difficulty::Extreme},
        {47, "effect_switch", "Efectos visuales alternantes", Difficulty::Extreme},
        {48, "icon_flicker", "Icono intermitente", Difficulty::Extreme},
        {49, "stacked_visuals", "Combinación de efectos visuales", Difficulty::Extreme},
        {50, "rising_distortion", "Distorsión progresiva", Difficulty::Extreme},

        {51, "five_messages", "Cinco mensajes distractores", Difficulty::Absurd},
        {52, "color_every_second", "Colores nuevos cada segundo", Difficulty::Absurd},
        {53, "five_effects", "Cinco efectos visuales simultáneos", Difficulty::Absurd},
        {54, "scene_toggle", "Escenario que aparece y desaparece", Difficulty::Absurd},
        {55, "chaotic_interface", "Interfaz completamente aleatoria", Difficulty::Absurd},
        {56, "visual_overload", "Distorsión, vibración y desenfoque", Difficulty::Absurd},
        {57, "moving_indicators", "Indicadores en movimiento", Difficulty::Absurd},
        {58, "extreme_effects", "Efectos extremos alternantes", Difficulty::Absurd},
        {59, "four_random_effects", "Cuatro efectos aleatorios", Difficulty::Absurd},
        {60, "absolute_chaos", "CAOS ABSOLUTO", Difficulty::Absurd}
    }};

    for (const auto& challenge : challenges) {
        manager.registerChallenge(challenge);
    }
}

} // namespace torture
