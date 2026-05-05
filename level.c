#include "level.h"

// Seçilen bölümün nesnelerini sahneye yerleştirir
void LoadLevel(Game *g, int index) {
    g->obj_count = 0;

    // Masa yüzeyinden itibaren katman yükseklikleri
    float T  = TABLE_TOP_Y;     // masanın hemen üstü
    float L1 = T + 0.4f;       // 1. kat
    float L2 = T + 1.2f;       // 2. kat
    float L3 = T + 2.0f;       // 3. kat
    float L4 = T + 2.8f;       // 4. kat

    switch (index) {

        case 0:
            // Bölüm 1 — Domino: tahta ve taş kutuların sıralı dizisi
            g->bullets_left = 100;
            for (int i = 0; i < 7; i++) {
                float x   = -2.7f + i * 0.9f;
                MatType m = (i % 2 == 0) ? MAT_WOOD : MAT_STONE;
                g->objects[g->obj_count++] = MakeObject(x, L1, -5.5f, 0.8f, m, SHAPE_BOX);
            }
            // Sağ tarafta kırılgan cam küre
            g->objects[g->obj_count++] = MakeObject(3.3f, L1, -5.5f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            break;

        case 1:
            // Bölüm 2 — İkiz Kuleler: iki taş kule, tepede cam koni
            g->bullets_left = 100;
            // Sol kule
            g->objects[g->obj_count++] = MakeObject(-3.0f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-3.0f, L2, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-3.0f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            // Sağ kule
            g->objects[g->obj_count++] = MakeObject( 3.0f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 3.0f, L2, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 3.0f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            // Ortada üç küre
            g->objects[g->obj_count++] = MakeObject(-1.2f, L1, -5.5f, 0.8f, MAT_WOOD,  SHAPE_SPHERE);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L1, -5.5f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            g->objects[g->obj_count++] = MakeObject( 1.2f, L1, -5.5f, 0.8f, MAT_WOOD,  SHAPE_SPHERE);
            break;

        case 2:
            // Bölüm 3 — Piramit: alttan üste daralan yapı
            g->bullets_left = 100;
            // Alt kat: 4 taş kutu
            g->objects[g->obj_count++] = MakeObject(-2.4f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-0.8f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.8f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 2.4f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            // Orta kat: 3 tahta kutu
            g->objects[g->obj_count++] = MakeObject(-1.6f, L2, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L2, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 1.6f, L2, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            // Üst kat: 2 cam küre
            g->objects[g->obj_count++] = MakeObject(-0.8f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            g->objects[g->obj_count++] = MakeObject( 0.8f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            // Tepe: cam koni
            g->objects[g->obj_count++] = MakeObject( 0.0f, L4, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            break;

        case 3:
            // Bölüm 4 — Köprü: iki ayak, üstünde tahta köprü
            g->bullets_left = 100;
            // Sol ayak
            g->objects[g->obj_count++] = MakeObject(-2.4f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-2.4f, L2, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            // Sağ ayak
            g->objects[g->obj_count++] = MakeObject( 2.4f, L1, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 2.4f, L2, -5.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            // Köprü tabanı: 7 tahta kutu
            g->objects[g->obj_count++] = MakeObject(-2.4f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-1.6f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-0.8f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.8f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 1.6f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 2.4f, L3, -5.5f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            // Köprünün iki ucunda cam koni
            g->objects[g->obj_count++] = MakeObject(-2.4f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            g->objects[g->obj_count++] = MakeObject( 2.4f, L3, -5.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            // Ortada cam küre
            g->objects[g->obj_count++] = MakeObject( 0.0f, L4, -5.5f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            break;

        case 4:
            // Bölüm 5 — Son Kale: büyük ve karmaşık yapı
            g->bullets_left = 100;
            // Ön sıra: 5 taş kutu
            g->objects[g->obj_count++] = MakeObject(-3.2f, L1, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-1.6f, L1, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L1, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 1.6f, L1, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 3.2f, L1, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            // Sol kule (3 kat + cam tepe)
            g->objects[g->obj_count++] = MakeObject(-3.2f, L2, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-3.2f, L3, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-3.2f, L4, -4.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            // Sağ kule (3 kat + cam tepe)
            g->objects[g->obj_count++] = MakeObject( 3.2f, L2, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 3.2f, L3, -4.5f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 3.2f, L4, -4.5f, 0.8f, MAT_GLASS, SHAPE_CONE);
            // Arka sıra: tahta ve cam karışık
            g->objects[g->obj_count++] = MakeObject(-2.4f, L1, -7.0f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject(-0.8f, L1, -7.0f, 0.8f, MAT_WOOD,  SHAPE_SPHERE);
            g->objects[g->obj_count++] = MakeObject( 0.8f, L1, -7.0f, 0.8f, MAT_WOOD,  SHAPE_SPHERE);
            g->objects[g->obj_count++] = MakeObject( 2.4f, L1, -7.0f, 0.8f, MAT_WOOD,  SHAPE_BOX);
            // Ortada taş kulecik + tepede cam küre
            g->objects[g->obj_count++] = MakeObject( 0.0f, L1, -6.0f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L2, -6.0f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L3, -6.0f, 0.8f, MAT_STONE, SHAPE_BOX);
            g->objects[g->obj_count++] = MakeObject( 0.0f, L4, -6.0f, 0.8f, MAT_GLASS, SHAPE_SPHERE);
            break;
    }
}
