#pragma once

// Fator de inclinação isométrica
// 0.0 = top-down puro, 0.5 = 45 graus, 0.35 = estilo SWIV 3D
constexpr float ISO_FACTOR = 0.35f;

// Converte posição de mundo + altitude para posição de tela
inline float isoScreenY(float worldScreenY, float altitude) {
    return worldScreenY - altitude * ISO_FACTOR;
}

// Altitude base por tipo de terreno
constexpr float ALT_WATER    = 15.0f;
constexpr float ALT_LAND     = 35.0f;
constexpr float ALT_ROAD     = 30.0f;
constexpr float ALT_MARGIN   = 25.0f;  // helicóptero voa X acima do terreno