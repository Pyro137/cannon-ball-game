#ifndef OBJECT_H
#define OBJECT_H

#include "raylib.h"
#include "material.h"
#include <stdbool.h>

// Nesnelerin çizilebileceği şekil türleri
typedef enum {
    SHAPE_BOX,    // Küp
    SHAPE_SPHERE, // Küre
    SHAPE_CONE    // Koni
} Shape;

// Sahnedeki bir fizik nesnesini temsil eden yapı
typedef struct {
    Vector3 position;  // 3D konum (x, y, z)
    Vector3 velocity;  // Hız vektörü (her eksen için ayrı hız)
    float   size;      // Nesnenin boyutu (kenar uzunluğu veya çap)
    float   mass;      // Kütle (malzemeden otomatik belirlenir)
    MatType material;  // Nesnenin malzemesi (tahta, taş, cam)
    Shape   shape;     // Nesnenin şekli (kutu, küre, koni)
    bool    active;    // false olunca nesne yok sayılır (cam kırıldığında)
    bool    on_ground; // Yere veya masaya tam oturmuş mu?
} Object;

// Verilen konum, boyut, malzeme ve şekille yeni bir nesne oluşturur
Object MakeObject(float x, float y, float z, float size, MatType mat, Shape shape);

#endif
