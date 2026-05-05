#include "physics.h"
#include <math.h>

// Sol fare tuşuna basılınca namlu ucundan mermi fırlatır
void FireBullet(Game *g, Vector3 dir, Vector3 barrel_tip) {
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) return;
    if (g->bullets_left <= 0) return;

    // Boş bir mermi slotu bul ve doldur
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) {
            g->bullets[i].position = barrel_tip;
            g->bullets[i].velocity = (Vector3){
                dir.x * BULLET_SPEED,
                dir.y * BULLET_SPEED,
                dir.z * BULLET_SPEED
            };
            g->bullets[i].active = true;
            g->bullets_left--;
            break; // bir tıkta bir mermi yeter
        }
    }
}

// Tüm aktif mermileri hareket ettirir ve nesne çarpışmalarını kontrol eder
void UpdateBullets(Game *g, float dt) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) continue;

        // Yerçekimi uygula: her kare y hızını aşağı çek
        g->bullets[i].velocity.y -= GRAVITY * dt;

        // Mevcut hıza göre konumu güncelle
        g->bullets[i].position.x += g->bullets[i].velocity.x * dt;
        g->bullets[i].position.y += g->bullets[i].velocity.y * dt;
        g->bullets[i].position.z += g->bullets[i].velocity.z * dt;

        // Mermi yere düştü veya sahne dışına çıktı → deaktive et
        if (g->bullets[i].position.y < 0.0f)   g->bullets[i].active = false;
        if (g->bullets[i].position.z < -50.0f) g->bullets[i].active = false;

        // Bu mermi her nesneyle çarpışıyor mu diye kontrol et
        for (int j = 0; j < g->obj_count; j++) {
            if (!g->objects[j].active)   continue;
            if (g->objects[j].on_ground) continue; // yerde yatan nesnelere çarpmaz

            // Mermi ile nesne arasındaki mesafeyi hesapla
            float dx   = g->bullets[i].position.x - g->objects[j].position.x;
            float dy   = g->bullets[i].position.y - g->objects[j].position.y;
            float dz   = g->bullets[i].position.z - g->objects[j].position.z;
            float dist = sqrtf(dx*dx + dy*dy + dz*dz);

            // Çarpışma yarıçapı: nesnenin boyutunun biraz fazlası
            float hit_radius = g->objects[j].size * 0.6f;

            // Çarpışma yoksa sonraki nesneye geç
            if (dist >= hit_radius + 0.15f) continue;

            // --- Çarpışma gerçekleşti ---
            g->bullets[i].active = false;

            if (g->objects[j].material == MAT_GLASS) {
                // Cam anında kırılır
                g->objects[j].active = false;
            } else {
                // Momentum transferi: mermi kütlesi küçük olduğu için
                // büyük nesneler az, küçük nesneler daha çok savrulur
                float bullet_mass = 1.0f;
                float obj_mass    = g->objects[j].mass;
                float ratio       = bullet_mass / (bullet_mass + obj_mass);

                g->objects[j].velocity.x = g->bullets[i].velocity.x * ratio * 1.6f;
                g->objects[j].velocity.y = 2.5f + fabsf(g->bullets[i].velocity.y) * ratio;
                g->objects[j].velocity.z = g->bullets[i].velocity.z * ratio * 1.6f;
                g->objects[j].on_ground  = false;
            }

            // Basınç dalgası: çarptığı nesnenin yanındaki nesneleri de etkile
            for (int k = 0; k < g->obj_count; k++) {
                if (k == j || !g->objects[k].active || g->objects[k].on_ground) continue;

                // Çarpma noktasından etkilenen nesneye uzaklık
                float ex   = g->objects[k].position.x - g->objects[j].position.x;
                float ey   = g->objects[k].position.y - g->objects[j].position.y;
                float ez   = g->objects[k].position.z - g->objects[j].position.z;
                float elen = sqrtf(ex*ex + ey*ey + ez*ez);

                // Sadece 1.6 birim yarıçap içindekiler etkilenir
                if (elen >= 1.6f || elen <= 0.01f) continue;

                if (g->objects[k].material == MAT_GLASS) {
                    // Yakındaki cam da kırılır
                    g->objects[k].active = false;
                } else {
                    // Uzaklaştıkça azalan güç uygula
                    float wave = 2.5f * (1.0f - elen / 1.6f);
                    g->objects[k].velocity.x += (ex / elen) * wave;
                    g->objects[k].velocity.y += 1.5f;
                    g->objects[k].velocity.z += (ez / elen) * wave;
                }
            }

            break; // bir mermi sadece bir nesneye çarpabilir
        }
    }
}

// Nesnelere yerçekimi, hava direnci ve yüzey çarpışması uygular
void UpdateObjectPhysics(Game *g, float dt) {
    for (int i = 0; i < g->obj_count; i++) {
        if (!g->objects[i].active)   continue;
        if (g->objects[i].on_ground) continue; // yerde oturan nesme zaten hareketsiz

        float restitution = MatRestitution(g->objects[i].material); // sekme katsayısı
        float friction    = MatFriction(g->objects[i].material);    // sürtünme katsayısı

        // Nesnenin tam olarak duracağı y konumu (boyutun yarısı kadar yukarıda)
        float ground_y   = g->objects[i].size * 0.5f;
        float table_surf = TABLE_TOP_Y + g->objects[i].size * 0.5f;

        // Nesne masanın yatay alanı içinde mi?
        bool over_table = (g->objects[i].position.x >= -4.5f &&
                           g->objects[i].position.x <=  4.5f &&
                           g->objects[i].position.z >= -7.6f &&
                           g->objects[i].position.z <= -4.0f);

        // Yerçekimi: y hızını her kare biraz aşağı çek
        g->objects[i].velocity.y -= GRAVITY * dt;

        // Hava direnci: yatay hızı hafifçe yavaşlat
        float drag = 1.0f - 0.28f * dt;
        g->objects[i].velocity.x *= drag;
        g->objects[i].velocity.z *= drag;

        // Konumu hıza göre güncelle
        g->objects[i].position.x += g->objects[i].velocity.x * dt;
        g->objects[i].position.y += g->objects[i].velocity.y * dt;
        g->objects[i].position.z += g->objects[i].velocity.z * dt;

        // --- Masa yüzeyi çarpışması ---
        if (over_table && g->objects[i].position.y <= table_surf) {
            g->objects[i].position.y = table_surf; // masanın içine girmesin

            if (g->objects[i].velocity.y < -0.3f) {
                // Hızlı çarptı → sek (y hızını ters çevir, azalt)
                g->objects[i].velocity.y = -g->objects[i].velocity.y * restitution;
            } else {
                // Yavaş geldi → masada dur, yatay sürtünme uygula
                g->objects[i].velocity.y = 0.0f;

                float hspd = sqrtf(g->objects[i].velocity.x * g->objects[i].velocity.x
                                 + g->objects[i].velocity.z * g->objects[i].velocity.z);
                if (hspd > 0.02f) {
                    // Sürtünme kuvveti hızı azaltır ama yönünü değiştirmez
                    float decel    = friction * GRAVITY * dt;
                    float new_hspd = fmaxf(0.0f, hspd - decel);
                    g->objects[i].velocity.x *= new_hspd / hspd;
                    g->objects[i].velocity.z *= new_hspd / hspd;
                } else {
                    g->objects[i].velocity = (Vector3){0, 0, 0};
                }
            }
            continue; // masa çarpışması olduysa zemin kontrolüne geçme
        }

        // --- Zemin çarpışması ---
        if (g->objects[i].position.y <= ground_y) {
            g->objects[i].position.y = ground_y; // zemine gömülmesin

            if (g->objects[i].velocity.y < -0.5f) {
                // Sert çarptı → sek
                g->objects[i].velocity.y = -g->objects[i].velocity.y * restitution;
            } else {
                // Artık zıplamaya değmez
                g->objects[i].velocity.y = 0.0f;
            }

            // Yatay sürtünme uygula
            float hspd = sqrtf(g->objects[i].velocity.x * g->objects[i].velocity.x
                             + g->objects[i].velocity.z * g->objects[i].velocity.z);
            if (hspd > 0.02f) {
                float decel    = friction * GRAVITY * dt;
                float new_hspd = fmaxf(0.0f, hspd - decel);
                g->objects[i].velocity.x *= new_hspd / hspd;
                g->objects[i].velocity.z *= new_hspd / hspd;
            } else {
                g->objects[i].velocity.x = 0.0f;
                g->objects[i].velocity.z = 0.0f;
            }

            // Toplam hız çok düşükse nesneyi "yere oturmuş" say ve durdur
            float total_spd2 = g->objects[i].velocity.x * g->objects[i].velocity.x
                             + g->objects[i].velocity.y * g->objects[i].velocity.y
                             + g->objects[i].velocity.z * g->objects[i].velocity.z;
            if (total_spd2 < 0.005f) {
                g->objects[i].velocity  = (Vector3){0, 0, 0};
                g->objects[i].on_ground = true;
            }
        }
    }
}

// Nesneler birbirine girmişse ittirip ayırır (katı cisim çarpışması)
void SolveObjectCollisions(Game *g) {
    for (int i = 0; i < g->obj_count; i++) {
        if (!g->objects[i].active)   continue;
        if (g->objects[i].on_ground) continue;

        for (int j = 0; j < g->obj_count; j++) {
            if (i == j || !g->objects[j].active) continue;

            // İki nesne arasındaki fark vektörü ve mesafe
            float nx   = g->objects[j].position.x - g->objects[i].position.x;
            float ny   = g->objects[j].position.y - g->objects[i].position.y;
            float nz   = g->objects[j].position.z - g->objects[i].position.z;
            float dist = sqrtf(nx*nx + ny*ny + nz*nz);

            // İki nesnenin yüzeyleri bu mesafede birbirine değer
            float contact = (g->objects[i].size + g->objects[j].size) * 0.5f;

            // Çakışma yoksa veya tam üst üsteyse atla
            if (dist >= contact || dist < 0.001f) continue;

            // Fark vektörünü normalize et (birim vektör yap)
            // Bölüm sonrası n, i'den j'ye doğru birim yön gösterir
            nx /= dist; ny /= dist; nz /= dist;

            // i'nin j'ye göreli hızının çarpışma yönündeki bileşeni
            // pozitifse birbirine yaklaşıyorlar demektir
            float vrel_n = (g->objects[i].velocity.x - g->objects[j].velocity.x) * nx
                         + (g->objects[i].velocity.y - g->objects[j].velocity.y) * ny
                         + (g->objects[i].velocity.z - g->objects[j].velocity.z) * nz;

            // Zaten birbirinden uzaklaşıyorsa müdahale etme
            if (vrel_n <= 0.0f) continue;

            // Cam nesneye sert çarptıysa kır
            if (g->objects[j].material == MAT_GLASS && vrel_n > 0.4f) {
                g->objects[j].active = false;
                continue;
            }

            // Çarpışma dürtüsü (J) hesapla
            // Formül: J = (1 + e) * vrel_n / (1/m1 + 1/m2)
            // e = ortalama sekme katsayısı
            float e  = (MatRestitution(g->objects[i].material)
                      + MatRestitution(g->objects[j].material)) * 0.5f;
            float mi = g->objects[i].mass;
            // Yerde oturan nesne çok daha ağır davransın (daha az savrulsun)
            float mj = g->objects[j].on_ground ? g->objects[j].mass * 4.0f
                                               : g->objects[j].mass;
            float J  = (1.0f + e) * vrel_n / (1.0f / mi + 1.0f / mj);

            // i nesnesini yavaşlat (dürtüyü çıkar)
            g->objects[i].velocity.x -= (J / mi) * nx;
            g->objects[i].velocity.y -= (J / mi) * ny;
            g->objects[i].velocity.z -= (J / mi) * nz;

            // j nesnesini ittir (dürtüyü ekle)
            float push = J / g->objects[j].mass;
            g->objects[j].velocity.x += push * nx;
            g->objects[j].velocity.y += push * ny + 0.4f; // hafif yukarı fırlasın
            g->objects[j].velocity.z += push * nz;
            g->objects[j].on_ground   = false;

            // İki nesneyi çakışmadan çıkar: her birini yarı kadar geri it
            float overlap = contact - dist;
            g->objects[i].position.x -= nx * overlap * 0.5f;
            g->objects[i].position.y -= ny * overlap * 0.5f;
            g->objects[i].position.z -= nz * overlap * 0.5f;
            g->objects[j].position.x += nx * overlap * 0.5f;
            g->objects[j].position.y += ny * overlap * 0.5f;
            g->objects[j].position.z += nz * overlap * 0.5f;
        }
    }
}
