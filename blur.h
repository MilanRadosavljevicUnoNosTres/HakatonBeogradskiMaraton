#pragma once
#include "raylib.h"

struct Panel {
    RenderTexture2D scena;
    RenderTexture2D mask; //bela = magla, crna = obrisano
    Shader shader;
    int texelLoc, radiusLoc, amountLoc, maskLoc;
    Rectangle area;
    float amount;
    float radius;
    float swept; //koliko je obrisano, otprilike
    Vector2 last;
    bool open;
};

extern Panel panel;

void BlurInit();
void ToggleBlur(Rectangle area = {0, 0, 0, 0});
bool BlurJeOtvoren();
void UpdateBlur(Texture2D cloth);
void DrawBlur(Texture2D cloth);
void BlurUnload();