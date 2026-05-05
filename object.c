#include "object.h"

// Nesneyi başlangıç değerleriyle oluşturup döner
Object MakeObject(float x, float y, float z, float size, MatType mat, Shape shape) {
    Object o    = {0};            // önce tüm alanları sıfırla
    o.position  = (Vector3){x, y, z};
    o.velocity  = (Vector3){0, 0, 0}; // başta hareketsiz
    o.size      = size;
    o.mass      = MatMass(mat);   // kütle malzemeye göre otomatik belirlenir
    o.material  = mat;
    o.shape     = shape;
    o.active    = true;
    o.on_ground = false;
    return o;
}
