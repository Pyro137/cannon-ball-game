#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include <stdbool.h>

// Tek bir mermiyi temsil eden yapı
typedef struct {
    Vector3 position; // Merminin 3D konumu
    Vector3 velocity; // Merminin hız vektörü (x, y, z yönleri)
    bool    active;   // false ise bu slot boştur, kullanılmıyor
} Bullet;

#endif
