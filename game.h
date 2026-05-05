#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "raymath.h"
#include "constants.h"
#include "material.h"
#include "object.h"
#include "bullet.h"
#include <math.h>

// Oyunun mevcut durumu
typedef enum {
    STATE_PLAYING, // Oyuncu oynuyor
    STATE_WIN,     // Tüm nesneler devrildi, bölüm bitti
    STATE_LOSE     // Mermi bitti ama nesneler hâlâ ayakta
} GameState;

// Tüm oyun verisini tutan ana yapı
typedef struct {
    Bullet    bullets[MAX_BULLETS]; // Havadaki mermiler (sabit boyutlu dizi)
    int       bullets_left;         // Oyuncunun kalan mermi hakkı
    Object    objects[MAX_OBJECTS]; // Sahnedeki nesneler
    int       obj_count;            // Şu an kaç nesne var
    int       level_index;          // Hangi bölümdeyiz (0'dan başlar)
    GameState state;                // Şu anki oyun durumu
    float     lose_timer;           // Kaybetme ekranı için geri sayım (saniye)
} Game;

// Oyunu (veya yeni bölümü) başlatır, nesneleri sahneye yerleştirir
void GameInit(Game *g, int level_index);

// Her kare çağrılır: ateş, fizik ve kazan/kaybet mantığı
void GameUpdate(Game *g, Vector3 dir, Vector3 barrel_tip, float dt);

// Her kare çağrılır: sahneyi ve HUD'ı ekrana çizer
void GameDraw(Game *g, Camera3D cam, Vector3 dir, Vector3 gun_origin);

#endif
