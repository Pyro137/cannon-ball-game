@echo off
gcc main.c game.c material.c object.c level.c physics.c render.c ^
    -o oyun.exe ^
    -IC:\raylib\prebuilt\raylib-5.5_win64_mingw-w64\include ^
    -LC:\raylib\prebuilt\raylib-5.5_win64_mingw-w64\lib ^
    -lraylib -lopengl32 -lgdi32 -lwinmm -lm

if %errorlevel% == 0 (
    echo Derleme basarili!
    oyun.exe
) else (
    echo Derleme hatasi!
)
