#ifndef PHYSICS_H
#define PHYSICS_H

#include "game.h"

// Sol tıkla mermi ateşler (mermi slotu bulup doldurur)
void FireBullet(Game *g, Vector3 dir, Vector3 barrel_tip);

// Tüm mermileri hareket ettirir, nesne çarpışmalarını kontrol eder
void UpdateBullets(Game *g, float dt);

// Nesnelere yerçekimi, hava direnci ve zemin/masa çarpışması uygular
void UpdateObjectPhysics(Game *g, float dt);

// Nesneler birbirine girmişse ittirip ayırır
void SolveObjectCollisions(Game *g);

#endif
