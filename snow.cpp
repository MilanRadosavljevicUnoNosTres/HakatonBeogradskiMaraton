#include <vector>
#include <cmath>
#include "raylib.h"
#include "snow.h"

struct Pahulja {
    float x, y, brzina, ljuljanje, faza;
    int velicina;
};

void DrawSnow(int broj) {
    static std::vector<Pahulja> sneg;
    static float vreme = 0.0f;
    float dt = GetFrameTime();
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float u = fmaxf(1.0f, floorf(h / 180.0f));
    vreme += dt;

    if (sneg.empty()) {
        sneg.reserve(broj);
        for (int i = 0; i < broj; i++) {
            Pahulja p;
            p.velicina = GetRandomValue(1, 3);
            p.x = (float)GetRandomValue(0, (int)w);
            p.y = (float)GetRandomValue(0, (int)h);
            p.brzina = 10.0f + p.velicina * 9.0f + (float)GetRandomValue(0, 60) / 10.0f;
            p.ljuljanje = 4.0f + (float)GetRandomValue(0, 60) / 10.0f;
            p.faza = (float)GetRandomValue(0, 628) / 100.0f;
            sneg.push_back(p);
        }
    }

    for (Pahulja &p : sneg) {
        float s = p.velicina * u;

        p.y += p.brzina * u * dt;
        p.x += (sinf(vreme * 1.3f + p.faza) * p.ljuljanje + 5.0f) * u * dt;

        if (p.y > h) {
            p.y = -s;
            p.x = (float)GetRandomValue(0, (int)w);
        }
        if (p.x > w) p.x = -s;
        if (p.x < -s) p.x = w;

        Color boja = Fade(WHITE, 0.55f + 0.15f * p.velicina);
        int px = (int)p.x;
        int py = (int)p.y;
        int iu = (int)u;

        if (p.velicina == 3) {
            DrawRectangle(px + iu, py, iu, 3 * iu, boja);
            DrawRectangle(px, py + iu, 3 * iu, iu, boja);
        } else {
            DrawRectangle(px, py, p.velicina * iu, p.velicina * iu, boja);
        }
    }
}//
// Created by Korisnik on 2.12.2026..
//