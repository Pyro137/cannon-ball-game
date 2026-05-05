#include "material.h"

// Her malzeme türünün dolgu rengi
Color MatColor(MatType m) {
    switch (m) {
        case MAT_WOOD:  return (Color){139, 90,  43,  255}; // kahverengi
        case MAT_STONE: return (Color){130, 130, 130, 255}; // gri
        case MAT_GLASS: return (Color){180, 220, 240, 140}; // yarı saydam açık mavi
        default:        return WHITE;
    }
}

// Her malzeme türünün kenar (outline) rengi
Color MatOutline(MatType m) {
    switch (m) {
        case MAT_WOOD:  return (Color){90,  55,  15,  255};
        case MAT_STONE: return (Color){80,  80,  80,  255};
        case MAT_GLASS: return (Color){100, 180, 220, 255};
        default:        return BLACK;
    }
}

// Her malzemenin kütlesi — taş en ağır, cam en hafif
float MatMass(MatType m) {
    switch (m) {
        case MAT_STONE: return 4.0f;
        case MAT_WOOD:  return 2.0f;
        case MAT_GLASS: return 0.8f;
        default:        return 2.0f;
    }
}

// Sekme katsayısı — 1'e yakın olunca daha çok seker
float MatRestitution(MatType m) {
    switch (m) {
        case MAT_STONE: return 0.20f;
        case MAT_WOOD:  return 0.38f;
        case MAT_GLASS: return 0.10f;
        default:        return 0.30f;
    }
}

// Sürtünme katsayısı — yüksekse nesne daha çabuk durur
float MatFriction(MatType m) {
    switch (m) {
        case MAT_STONE: return 0.55f;
        case MAT_WOOD:  return 0.45f;
        case MAT_GLASS: return 0.20f;
        default:        return 0.45f;
    }
}
