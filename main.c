#include "raylib.h"
#include "raymath.h"
#include "game.h"
#include <math.h>

int main(void) {
    InitWindow(SCREEN_W, SCREEN_H, "Top Silahi 3D");
    SetTargetFPS(60);

    // Kamera: oyuncunun gözü, biraz yukarıdan ve önden bakıyor
    Camera3D camera   = {0};
    camera.position   = (Vector3){ 0.0f, 3.0f, 12.0f }; // kameranın konumu
    camera.target     = (Vector3){ 0.0f, 3.0f,  0.0f }; // bakılan nokta
    camera.up         = (Vector3){ 0.0f, 1.0f,  0.0f }; // yukarı yön
    camera.fovy       = 65.0f;                           // dikey görüş açısı (derece)
    camera.projection = CAMERA_PERSPECTIVE;

    Game game = {0};
    GameInit(&game, 0); // 0. bölümden başla

    while (!WindowShouldClose()) {
        float dt = GetFrameTime(); // bir önceki kare kaç saniye sürdü?

        // --- Fare pozisyonundan namlu yönünü hesapla ---

        Vector2 mouse = GetMousePosition();

        // Fareyi -1..+1 aralığına normalize et (ortası 0, kenarlar ±1)
        float mx = (mouse.x - SCREEN_W * 0.5f) / (SCREEN_W * 0.5f);
        float my = -(mouse.y - SCREEN_H * 0.5f) / (SCREEN_H * 0.5f); // y ekseni ters

        // Fareyi sınırlı açı aralığına dönüştür
        // Yatay: ±40 derece, dikey: ±25 derece
        float yaw   = mx * 40.0f * DEG2RAD; // sol-sağ dönüş açısı
        float pitch = my * 25.0f * DEG2RAD; // yukarı-aşağı açısı

        // Açıları 3D yön vektörüne çevir (birim vektör)
        Vector3 dir = {
            sinf(yaw)  * cosf(pitch), // x: sol-sağ bileşeni
            sinf(pitch),              // y: yukarı-aşağı bileşeni
           -cosf(yaw)  * cosf(pitch)  // z: ileri-geri bileşeni (negatif = ileri)
        };

        // Topun gövde merkezi ve namlu ucunun 3D konumu
        Vector3 gun_origin = {0.0f, 1.8f, 10.5f};
        float   barrel_len = 1.8f + 0.55f;
        Vector3 barrel_tip = {
            gun_origin.x + dir.x * barrel_len,
            gun_origin.y + dir.y * barrel_len,
            gun_origin.z + dir.z * barrel_len
        };

        // --- Bölüm geçiş tuşları ---
        if (game.state == STATE_WIN) {
            if (IsKeyPressed(KEY_SPACE)) {
                int next = game.level_index + 1;
                if (next >= TOTAL_LEVELS) next = 0; // son bölümden sonra başa dön
                GameInit(&game, next);
            }
            if (IsKeyPressed(KEY_R))
                GameInit(&game, game.level_index); // aynı bölümü yeniden başlat
        }

        if (game.state == STATE_LOSE) {
            if (IsKeyPressed(KEY_R))
                GameInit(&game, game.level_index);
        }

        // Her kare: önce güncelle, sonra çiz
        GameUpdate(&game, dir, barrel_tip, dt);
        GameDraw(&game, camera, dir, gun_origin);
    }

    CloseWindow();
    return 0;
}
