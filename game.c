#include "game.h"
#include "level.h"
#include "physics.h"

// Oyunu (veya bölümü) sıfırdan başlatır
void GameInit(Game *g, int level_index) {
    // Tüm mermi slotlarını temizle
    for (int i = 0; i < MAX_BULLETS; i++)
        g->bullets[i] = (Bullet){0};

    g->level_index = level_index;
    g->state       = STATE_PLAYING;
    g->lose_timer  = 3.0f;

    // Fare imlecini gizle, yerine kendi crosshair'imizi çizeceğiz
    HideCursor();

    // Seçilen bölümün nesnelerini sahneye yerleştir
    LoadLevel(g, level_index);
}

// Her kare çağrılır, oyun mantığını günceller
void GameUpdate(Game *g, Vector3 dir, Vector3 barrel_tip, float dt) {
    // Oyun bitmişse hiçbir şey yapma
    if (g->state != STATE_PLAYING) return;

    FireBullet(g, dir, barrel_tip);  // sol tık basıldıysa mermi fırlat
    UpdateBullets(g, dt);            // mermileri hareket ettir, çarpışmaları kontrol et
    UpdateObjectPhysics(g, dt);      // nesnelere yerçekimi ve sürtünme uygula
    SolveObjectCollisions(g);        // nesneler birbirine girdiyse ayır

    // Şu an havada kaç mermi var?
    int active_bullets = 0;
    for (int i = 0; i < MAX_BULLETS; i++)
        if (g->bullets[i].active) active_bullets++;

    // Hâlâ ayakta (yere düşmemiş) kaç nesne var?
    int standing = 0;
    for (int i = 0; i < g->obj_count; i++)
        if (g->objects[i].active && !g->objects[i].on_ground)
            standing++;

    // Hiç ayakta nesne kalmadıysa → kazandı
    if (standing == 0) {
        g->state = STATE_WIN;
        return;
    }

    // Mermi de kalmadı, havada da mermi yok → kaybetme sayacını işlet
    if (g->bullets_left == 0 && active_bullets == 0) {
        g->lose_timer -= dt;
        if (g->lose_timer <= 0.0f)
            g->state = STATE_LOSE;
    } else {
        g->lose_timer = 3.0f; // mermi varsa sayacı sıfırla
    }
}
