#ifndef MATERIAL_H
#define MATERIAL_H

#include "raylib.h"

// Nesnelerin yapılabileceği malzeme türleri
typedef enum {
    MAT_WOOD,   // Ahşap — orta ağırlık, biraz seker
    MAT_STONE,  // Taş   — en ağır, az seker
    MAT_GLASS   // Cam   — hafif, çarptığında kırılır
} MatType;

// Malzemenin dolgu rengini döner
Color MatColor(MatType m);

// Malzemenin tel kafes (kenar) rengini döner
Color MatOutline(MatType m);

// Malzemenin kütlesini döner
float MatMass(MatType m);

// Sekme katsayısını döner: 0 = hiç sekmez, 1 = tam elastik
float MatRestitution(MatType m);

// Sürtünme katsayısını döner: yüksek = yüzey daha pürüzlü
float MatFriction(MatType m);

#endif
