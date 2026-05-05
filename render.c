#include "game.h"

// Masayı ve bacaklarını çizer
static void DrawTable(void) {
    // Masa yüzeyi
    DrawCube((Vector3){0, TABLE_Y, -5.8f},
             9.0f, 0.2f, 3.5f, (Color){120, 80, 40, 255});
    DrawCubeWires((Vector3){0, TABLE_Y, -5.8f},
                  9.0f, 0.2f, 3.5f, (Color){80, 50, 20, 255});

    // Dört bacak
    float leg_y = TABLE_Y / 2.0f;
    DrawCube((Vector3){-4.0f, leg_y, -4.5f}, 0.2f, TABLE_Y, 0.2f, (Color){100,65,30,255});
    DrawCube((Vector3){ 4.0f, leg_y, -4.5f}, 0.2f, TABLE_Y, 0.2f, (Color){100,65,30,255});
    DrawCube((Vector3){-4.0f, leg_y, -7.0f}, 0.2f, TABLE_Y, 0.2f, (Color){100,65,30,255});
    DrawCube((Vector3){ 4.0f, leg_y, -7.0f}, 0.2f, TABLE_Y, 0.2f, (Color){100,65,30,255});
}

// Çimlik zemini ve üstündeki ızgara çizgilerini çizer
static void DrawGround(void) {
    DrawPlane((Vector3){0, 0, 0}, (Vector2){60, 60}, (Color){34, 120, 34, 255});

    // Dekoratif ızgara çizgileri
    for (int i = -15; i <= 15; i++) {
        DrawLine3D((Vector3){(float)i*2, 0.01f, -30.0f},
                   (Vector3){(float)i*2, 0.01f,  12.0f},
                   (Color){0, 90, 0, 50});
        DrawLine3D((Vector3){-30.0f, 0.01f, (float)i*2},
                   (Vector3){ 12.0f, 0.01f, (float)i*2},
                   (Color){0, 90, 0, 50});
    }
}

// Sahnedeki tüm aktif nesneleri çizer
static void DrawObjects(Game *g) {
    for (int i = 0; i < g->obj_count; i++) {
        if (!g->objects[i].active) continue;

        Color fill = MatColor(g->objects[i].material);
        Color outl = MatOutline(g->objects[i].material);
        float s    = g->objects[i].size;
        Vector3 p  = g->objects[i].position;

        // Yerde yatan nesneleri yarı saydam göster
        if (g->objects[i].on_ground) { fill.a = 60; outl.a = 60; }

        switch (g->objects[i].shape) {
            case SHAPE_BOX:
                DrawCube(p, s, s, s, fill);
                DrawCubeWires(p, s, s, s, outl);
                break;
            case SHAPE_SPHERE:
                DrawSphere(p, s * 0.5f, fill);
                DrawSphereWires(p, s * 0.5f, 8, 8, outl);
                break;
            case SHAPE_CONE:
                DrawCylinder((Vector3){p.x, p.y - s*0.4f, p.z}, 0.0f, s*0.5f, s, 8, fill);
                DrawCylinderWires((Vector3){p.x, p.y - s*0.4f, p.z}, 0.0f, s*0.5f, s, 8, outl);
                break;
        }
    }
}

// Havadaki tüm mermileri çizer
static void DrawBullets(Game *g) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) continue;
        DrawSphere(g->bullets[i].position, 0.15f, (Color){200,180,50,255});
        DrawSphereWires(g->bullets[i].position, 0.16f, 4, 8, (Color){150,130,20,200});
    }
}

// Topu ve namluyü çizer
static void DrawGun(Vector3 gun_origin, Vector3 dir) {
    // Top gövdesi: büyük koyu küre
    DrawSphere(gun_origin, 0.55f, (Color){50,50,55,255});
    DrawSphereWires(gun_origin, 0.57f, 6, 12, (Color){35,35,40,180});
    DrawCylinder((Vector3){gun_origin.x, gun_origin.y - 0.3f, gun_origin.z},
                 0.58f, 0.58f, 0.15f, 16, (Color){40,40,42,255});

    // Namlu: gövdeden namlu ucuna kadar uzanan bölüm
    Vector3 bfrom = {
        gun_origin.x + dir.x * 0.55f,
        gun_origin.y + dir.y * 0.55f,
        gun_origin.z + dir.z * 0.55f
    };
    float   barrel_len = 1.8f + 0.55f;
    Vector3 btip = {
        gun_origin.x + dir.x * barrel_len,
        gun_origin.y + dir.y * barrel_len,
        gun_origin.z + dir.z * barrel_len
    };

    DrawLine3D(bfrom, btip, (Color){30,30,30,255});

    // Namlu boyunca halka halka dekoratif küreler
    float step = 1.8f / 12.0f;
    for (int i = 0; i <= 12; i++) {
        Vector3 dc = {
            bfrom.x + dir.x * (step * i),
            bfrom.y + dir.y * (step * i),
            bfrom.z + dir.z * (step * i)
        };
        DrawSphere(dc, 0.13f, (Color){45,45,48,255});
    }
    // Namlu ucu kapağı
    DrawCylinder(btip, 0.13f*1.5f, 0.13f*1.5f, 0.06f, 12, (Color){25,25,28,255});
}

// Ekrana 2D arayüz çizer: crosshair, mermi sayısı, bölüm bilgisi
static void DrawHUD(Game *g, Camera3D cam, Vector3 gun_origin, Vector3 dir) {
    // Namlu yönünde çok uzak bir noktayı ekrana izdüşür
    // Böylece crosshair tam olarak merminin gideceği yeri gösterir
    Vector3 aim_world = {
        gun_origin.x + dir.x * 80.0f,
        gun_origin.y + dir.y * 80.0f,
        gun_origin.z + dir.z * 80.0f
    };
    Vector2 aim = GetWorldToScreen(aim_world, cam);
    int cx = (int)aim.x;
    int cy = (int)aim.y;

    // Crosshair: yatay ve dikey çizgi + daire
    DrawLineEx((Vector2){cx-22, cy},   (Vector2){cx+22, cy},   2, (Color){255,255,255,200});
    DrawLineEx((Vector2){cx,    cy-22},(Vector2){cx,    cy+22}, 2, (Color){255,255,255,200});
    DrawCircleLines(cx, cy, 8, (Color){255,255,100,220});

    // Sol üst köşede oyun bilgileri
    DrawText(TextFormat("Mermiler: %d", g->bullets_left), 20, 20, 26, WHITE);
    DrawText(TextFormat("Bolum: %d / %d", g->level_index+1, TOTAL_LEVELS), 20, 55, 22, WHITE);

    // Hâlâ ayakta kaç nesne olduğunu say ve göster
    int standing = 0;
    for (int i = 0; i < g->obj_count; i++)
        if (g->objects[i].active && !g->objects[i].on_ground)
            standing++;
    DrawText(TextFormat("Kalan: %d", standing), 20, 85, 22, WHITE);
}

// Bölüm tamamlandı ekranı
static void DrawWinScreen(Game *g) {
    // Yarı saydam siyah arka plan
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0,0,0,150});

    if (g->level_index + 1 >= TOTAL_LEVELS) {
        const char *m = "OYUNU BITIRDIN!";
        DrawText(m, SCREEN_W/2 - MeasureText(m,60)/2, 260, 60, YELLOW);
    } else {
        const char *m = "BOLUM TAMAMLANDI!";
        DrawText(m, SCREEN_W/2 - MeasureText(m,55)/2, 260, 55, YELLOW);
    }
    const char *s = "Sonraki bolum: SPACE  |  Yeniden: R";
    DrawText(s, SCREEN_W/2 - MeasureText(s,26)/2, 340, 26, WHITE);
}

// Bölüm kaybedildi ekranı
static void DrawLoseScreen(void) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0,0,0,150});
    const char *m = "BASARISIZ!";
    DrawText(m, SCREEN_W/2 - MeasureText(m,60)/2, 260, 60, RED);
    const char *s = "Yeniden: R";
    DrawText(s, SCREEN_W/2 - MeasureText(s,26)/2, 340, 26, WHITE);
}

// Her kare çağrılır, tüm sahneyi ve arayüzü çizer
void GameDraw(Game *g, Camera3D cam, Vector3 dir, Vector3 gun_origin) {
    BeginDrawing();
    ClearBackground((Color){100, 170, 220, 255}); // açık mavi gökyüzü

    // --- 3D sahne ---
    BeginMode3D(cam);
        DrawGround();
        DrawTable();
        DrawObjects(g);
        DrawBullets(g);
        DrawGun(gun_origin, dir);
    EndMode3D();

    // --- 2D arayüz (3D'nin üstüne çizilir) ---
    DrawHUD(g, cam, gun_origin, dir);
    if (g->state == STATE_WIN)  DrawWinScreen(g);
    if (g->state == STATE_LOSE) DrawLoseScreen();
    DrawFPS(SCREEN_W - 100, 20);

    EndDrawing();
}
