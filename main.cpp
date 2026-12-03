#include <iostream>
#include <cstddef>
#include <vector>
#include <cmath>
#include <format>
#include <fstream>
#include <cstdlib>
#include <thread>
#include <chrono>

#include "NPC.h"
#include "raylib.h"
#include "snow.h"
#include "blur.h"
#include <string>

using namespace std;
enum gamestate{Pocetni_ekran, Igra, Kraj_ekran};
enum MainScreenStates {Menu, Settings, Galleryandstats};
//UI rectangle
Rectangle UI_1 = {0 , 0, 400, 100};

//veliki dugmici i njhovi parovi za hover
Rectangle bigNormal[4] = {{55, 45, 450, 180}, {55, 270, 450, 180}, {55, 492, 450, 183}, {55, 715, 450, 185}};
Rectangle bigHover[4]  = {{560, 45, 455, 180}, {560, 270, 455, 180}, {560, 492, 455, 183}, {560, 715, 455, 185}};

//srednji i isto
Rectangle midNormal[4] = {{1097, 55, 155, 152}, {1097, 252, 155, 150}, {1097, 440, 155, 147}, {1097, 628, 155, 140}};
Rectangle midHover[4]  = {{1293, 55, 157, 152}, {1293, 252, 157, 150}, {1293, 440, 157, 147}, {1293, 628, 157, 140}};

//mali isto to
Rectangle small[8] = {
    {1068, 795, 80, 87}, {1177, 795, 72, 87}, {1280, 795, 83, 87}, {1393, 795, 88, 87},
    {1068, 900, 80, 87}, {1177, 900, 84, 87}, {1285, 900, 78, 87}, {1393, 900, 78, 87}
};

// sada za karaktera
Rectangle hats[6] =
{
    {  45, 120, 115, 135 },
    { 220, 120, 120, 135 },
    { 400, 120, 145, 140 },
    { 590, 120, 135, 140 },
    { 780, 115, 140, 145 },
    { 995, 120, 135, 135 }
};

Rectangle shirts[8] =
{
    {  20, 285, 160, 170 },
    { 195, 285, 170, 170 },
    { 370, 285, 170, 170 },
    { 545, 285, 165, 170 },
    { 705, 285, 150, 170 },
    { 845, 285, 165, 170 },
    { 995, 285, 165, 170 },
    { 1165, 285, 160, 170 }
};

Rectangle  pants[8] =
{
    {  15, 460, 150, 205 },
    { 200, 460, 150, 205 },
    { 375, 460, 155, 205 },
    { 550, 460, 150, 205 },
    { 705, 460, 150, 140 },
    { 855, 460, 150, 205 },
    { 1015, 460, 145, 205 },
    { 1170, 460, 150, 205 }
};

Rectangle shoes[8] =
{
    {  30, 675, 145, 105 },
    { 205, 675, 145, 105 },
    { 375, 675, 155, 105 },
    { 550, 675, 145, 105 },
    { 700, 675, 155, 105 },
    { 850, 675, 155, 105 },
    { 1015, 675, 150, 105 },
    { 1165, 675, 155, 105 }
};

Rectangle characternkd = {1345, 275, 165, 450};

bool GenerateWordlist = true; // sprecava da se wordlista ponovo randomiseuje u svakom frameu
vector<vector<string>> wordlist;
bool starting = true;   //Da sudija ne bi pucao 8u svakom frameu;
vector<NPC> npcs;
void RandomiseWordlist() {
    int n = rand()  % 3 + 1;
    string Filename = "Wordlists/Beograd" + to_string(n) + ".txt";
    ifstream file(Filename);
    string sentence;
    string word = "";
    vector<string> words;
    while (std::getline(file, sentence)) {
        for (int i = 0; i < sentence.length(); i++) {   //Verovatno moze  i lakse, al ajde ovako kad asm vec krenuo
            if (sentence[i] == ' ') {
                words.push_back(word);
                word.clear();
                continue;
            }
            word += sentence[i];
        }
        wordlist.push_back(words);
    }
    GenerateWordlist = false;

}

void Sudija() {
    Texture2D sudija = LoadTexture(assets/Sudija.png);
    int frameWidth = sudija.width / 3;
    ind frameHeight = sudija.height;
    Rectangle source = (0, 0, static_cast<float>(frameWidth), static_cast<float>(frameHeight)); //Samo stoji

    DrawTextureRec(sudija, source, {(float)GetScreenWidth() *0.75f, (float)GetScreenHeight() / 2.0f}, WHITE);

    source = (frameWidth, 0, static_cast<float>(frameWidth), static_cast<float>(frameHeight)); //Spreman
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); //OVO CE ZAUSTAVITI I ANIMACIJE, popraviti ako moze
    DrawTextureRec(sudija, source, {(float)GetScreenWidth() *0.75f, (float)GetScreenHeight() / 2.0f}, WHITE);

    source = (frameWidth * 2, 0, static_cast<float>(frameWidth), static_cast<float>(frameHeight)); //Puca
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    DrawTextureRec(sudija, source, {(float)GetScreenWidth() *0.75f, (float)GetScreenHeight() / 2.0f}, WHITE);
    starting = false;
    sudija.unload();
}


struct Podesavanja {
    float muzika = 0.7f;
    float sfx = 0.7f;
    bool mute = false;
    bool sneg = true;
    bool magla = true;
    int tezina = 1;
};
Podesavanja pod;


MainScreenStates mainst = Menu;

bool IkonaDugme(Texture2D atlas, Rectangle src, Vector2 centar, float visina, Color boja = WHITE) {
    float s = visina / src.height;
    Rectangle dst = {centar.x - src.width * s / 2, centar.y - visina / 2, src.width * s, visina};
    bool hov = CheckCollisionPointRec(GetMousePosition(), dst);
    if (hov) { dst.x -= 2; dst.y -= 2; dst.width += 4; dst.height += 4; }
    DrawTexturePro(atlas, src, dst, {0, 0}, 0.0f, boja);
    return hov && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Slider(Rectangle bar, float &val) {
    static float *aktivan = nullptr;
    Vector2 m = GetMousePosition();
    Rectangle hit = {bar.x - 10, bar.y - bar.height * 1.5f, bar.width + 20, bar.height * 4};

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(m, hit)) aktivan = &val;
    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) aktivan = nullptr;
    if (aktivan == &val) val = fminf(fmaxf((m.x - bar.x) / bar.width, 0.0f), 1.0f);

    DrawRectangleRec(bar, Color{30, 18, 12, 255});
    DrawRectangleRec({bar.x, bar.y, bar.width * val, bar.height}, Color{240, 160, 40, 255});
    DrawRectangleLinesEx(bar, 2, Color{15, 8, 6, 255});

    float kw = bar.height * 1.5f;
    DrawRectangle((int)(bar.x + bar.width * val - kw / 2), (int)(bar.y - bar.height * 0.6f), (int)kw, (int)(bar.height * 2.2f), Color{255, 235, 190, 255});
}

void DrawSettings(Texture2D UIelem) {
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    Rectangle p = {w * 0.3f, h * 0.12f, w * 0.4f, h * 0.76f};
    int fs = (int)(h * 0.035f);
    float ikona = h * 0.07f;

    DrawRectangle(0, 0, (int)w, (int)h, Fade(BLACK, 0.5f));
    DrawRectangleRec(p, Color{70, 40, 28, 245});
    DrawRectangleLinesEx(p, 4, Color{20, 12, 10, 255});

    const char *naslov = "PODESAVANJA";
    int nfs = (int)(h * 0.05f);
    DrawText(naslov, (int)(p.x + p.width / 2 - MeasureText(naslov, nfs) / 2), (int)(p.y + h * 0.03f), nfs, Color{255, 235, 190, 255});

    if (IkonaDugme(UIelem, small[2], {p.x + p.width - ikona, p.y + ikona}, ikona)) mainst = Menu;

    float lx = p.x + p.width * 0.08f;
    float cx = p.x + p.width * 0.45f;
    float cw = p.width * 0.47f;
    float bh = h * 0.02f;

    const char *labele[6] = {"Muzika", "Efekti", "Zvuk", "Sneg", "Magla", "Tezina"};
    float red[6];
    for (int i = 0; i < 6; i++) {
        red[i] = p.y + p.height * (0.22f + 0.125f * i);
        DrawText(labele[i], (int)lx, (int)(red[i] - fs / 2), fs, WHITE);
    }

    Slider({cx, red[0] - bh / 2, cw, bh}, pod.muzika);
    Slider({cx, red[1] - bh / 2, cw, bh}, pod.sfx);

    if (IkonaDugme(UIelem, small[5], {cx + cw / 2, red[2]}, ikona, pod.mute ? GRAY : WHITE)) {
        pod.mute = !pod.mute;
        SetMasterVolume(pod.mute ? 0.0f : 1.0f);
    }

    if (IkonaDugme(UIelem, small[3], {cx + cw / 2, red[3]}, ikona, pod.sneg ? WHITE : GRAY)) pod.sneg = !pod.sneg;

    if (IkonaDugme(UIelem, small[3], {cx + cw / 2, red[4]}, ikona, pod.magla ? WHITE : GRAY)) pod.magla = !pod.magla;

    const char *imena[3] = {"EASY", "MEDIUM", "HARD"};
    if (IkonaDugme(UIelem, small[0], {cx + cw * 0.1f, red[5]}, ikona) && pod.tezina > 0) pod.tezina--;
    if (IkonaDugme(UIelem, small[1], {cx + cw * 0.9f, red[5]}, ikona) && pod.tezina < 2) pod.tezina++;
    DrawText(imena[pod.tezina], (int)(cx + cw * 0.5f - MeasureText(imena[pod.tezina], fs) / 2), (int)(red[5] - fs / 2), fs, Color{255, 235, 190, 255});
}

struct Dostignuce {
    const char *naziv;
    const char *opis;
    bool otkljucano;
};

Dostignuce ach[9] = {
    {"Hram Svetog Save", "Najveci pravoslavni hram na Balkanu,\nna Vracaru. Gradnja je poceta 1935.", false},
    {"Slavija", "Veliki kruzni tok u centru grada.\nFontana je srediste raskrsnice.", false},
    {"Beogradjanka", "Jedan od simbola grada.\nZavrsena je 1974. godine.", false},
    {"Spomenik Vuku", "Vuk Karadzic je reformisao srpski\njezik i azbuku.", false},
    {"Tasmajdan", "Veliki park u centru grada. Nekada je\nbio kamenolom, odatle i ime.", false},
    {"Narodna skupstina", "Zgrada parlamenta Srbije. Ispred ulaza\nstoje Mestrovicevi konji.", false},
    {"Pobednik", "Spomenik na Kalemegdanu, delo Ivana\nMestrovica iz 1928. godine.", false},
    {"Kalemegdan", "Tvrdjava na uscu Save u Dunav.\nDanas je park i omiljena setnja.", false},
    {"Skadarlija", "Boemska cetvrt poznata po kaldrmi,\nkafanama i muzici uzivo.", false}
};

int BrojLinija(const char *t) {
    int n = 1;
    for (; *t; t++) if (*t == '\n') n++;
    return n;
}

void GalleryAndStats(Texture2D pics, Texture2D UIelem) {
    static float scroll = 0.0f;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    Vector2 m = GetMousePosition();

    Rectangle p = {w * 0.3f, h * 0.12f, w * 0.4f, h * 0.76f};
    float ikona = h * 0.07f;
    int fs = (int)(h * 0.035f);

    DrawRectangle(0, 0, (int)w, (int)h, Fade(BLACK, 0.5f));
    DrawRectangleRec(p, Color{70, 40, 28, 245});
    DrawRectangleLinesEx(p, 4, Color{20, 12, 10, 255});

    const char *naslov = "ACHIEVEMENTI";
    int nfs = (int)(h * 0.05f);
    DrawText(naslov, (int)(p.x + p.width / 2 - MeasureText(naslov, nfs) / 2), (int)(p.y + h * 0.03f), nfs, Color{255, 235, 190, 255});

    //lista
    Rectangle lista = {p.x + p.width * 0.05f, p.y + h * 0.12f, p.width * 0.9f, p.height - h * 0.15f};
    float vel = h * 0.135f;
    float red = h * 0.15f;
    float ukupno = red * 9 - (red - vel);
    float maxScroll = fmaxf(0.0f, ukupno - lista.height);

    scroll -= GetMouseWheelMove() * h * 0.05f;
    scroll = fminf(fmaxf(scroll, 0.0f), maxScroll);

    int hover = -1;
    float cell = pics.width / 3.0f;

    BeginScissorMode((int)lista.x, (int)lista.y, (int)lista.width, (int)lista.height);
    for (int i = 0; i < 9; i++) {
        Rectangle r = {lista.x, lista.y + i * red - scroll, lista.width - 20, vel};

        if (CheckCollisionPointRec(m, lista) && CheckCollisionPointRec(m, r)) hover = i;

        DrawRectangleRec(r, Color{50, 28, 20, 255});

        Rectangle src = {(i % 3) * cell, (i / 3) * cell, cell, cell};
        Rectangle dst = {r.x, r.y, vel, vel};
        Color tint = ach[i].otkljucano ? WHITE : Color{90, 90, 100, 255};
        DrawTexturePro(pics, src, dst, {0, 0}, 0.0f, tint);

        DrawText(ach[i].naziv, (int)(r.x + vel + 20), (int)(r.y + vel / 2 - fs / 2), fs, Color{255, 235, 190, 255});

        DrawRectangleLinesEx(r, 2, hover == i ? Color{240, 160, 40, 255} : Color{20, 12, 10, 255});
    }
    EndScissorMode();

    //za skrolovanje
    if (maxScroll > 0.0f) {
        Rectangle track = {lista.x + lista.width - 12, lista.y, 8, lista.height};
        float hh = lista.height * lista.height / ukupno;
        float hy = lista.y + (lista.height - hh) * (scroll / maxScroll);
        DrawRectangleRec(track, Color{30, 18, 12, 255});
        DrawRectangleRec({track.x, hy, track.width, hh}, Color{240, 160, 40, 255});
    }

    if (IkonaDugme(UIelem, small[2], {p.x + p.width - ikona, p.y + ikona}, ikona)) mainst = Menu;


    if (hover != -1) {
        int tfs = (int)(h * 0.025f);
        const char *opis = ach[hover].opis;
        float bw = (float)MeasureText(opis, tfs) + 24;
        float bh = BrojLinija(opis) * (tfs + 4) + 16;
        float bx = fminf(m.x + 20, w - bw);
        float by = fminf(m.y + 20, h - bh);

        DrawRectangle((int)bx, (int)by, (int)bw, (int)bh, Color{20, 12, 10, 240});
        DrawRectangleLines((int)bx, (int)by, (int)bw, (int)bh, Color{240, 160, 40, 255});
        DrawText(opis, (int)bx + 12, (int)by + 8, tfs, Color{255, 235, 190, 255});
    }
}

void DrawUI(Texture2D UIelem, Texture2D LoadingScreenBg, gamestate &Gamestate, Texture2D achievementi) {
    //BG
    float scale = (float)GetScreenWidth() / LoadingScreenBg.width;
    DrawTextureEx(LoadingScreenBg, {0, 0}, 0.0f, scale, WHITE);

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 3; i++) {
        Rectangle dest = {
            GetScreenWidth() / 2.0f - bigNormal[i].width * 0.7f / 2.0f,
            GetScreenHeight() / 3.0f + 200 * i,
            bigNormal[i].width * 0.7f,
            bigNormal[i].height * 0.7f
        };

        bool hovering = mainst == Menu && CheckCollisionPointRec(mouse, dest);
        Rectangle source = hovering ? bigHover[i] : bigNormal[i];
        DrawTexturePro(UIelem, source, dest, {0, 0}, 0.0f, WHITE);

        if (hovering && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            switch (i) {
                case 0: Gamestate = Igra; break;
                case 1: mainst = Settings; break;
                case 2: mainst = Galleryandstats;break;
            }
        }
    }

    if (mainst == Settings) DrawSettings(UIelem);

    if (mainst == Galleryandstats) {
        GalleryAndStats(achievementi, UIelem);
    }
}

int main() {
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(GetScreenWidth(), GetScreenHeight(), "beogradski maraton");
    InitAudioDevice();
    SetTargetFPS(60);

    //ucitavamo assete;
    Texture2D LoadingScreenBg = LoadTexture("assets/LoadingScreenBg.png");
    Texture2D UIelem = LoadTexture("assets/UIelementi.png");
    Texture2D cloth = LoadTexture("assets/cloth.png");
    Texture2D achievements = LoadTexture("assets/achievements.png");
    Texture2D charcustom = LoadTexture("assets/charactercustomization.png");
    Texture2D cusomisframe = LoadTexture("assets/cusomizacijaokviri.png");
    Texture2D sobapresvlacenje = LoadTexture("assets/presvlacenjesoba.png");
    Music menuMuzika = LoadMusicStream("assets/audio/mainscreenmusic.mp3");
    menuMuzika.looping = true;
    PlayMusicStream(menuMuzika);

    BlurInit();
    float blurTimer = (float)GetRandomValue(5, 10);

    gamestate GlavniState = Pocetni_ekran;
    while (!WindowShouldClose()) {
        float w = (float)GetScreenWidth();
        float h = (float)GetScreenHeight();

        SetMusicVolume(menuMuzika, pod.muzika);
        UpdateMusicStream(menuMuzika);
        if (GlavniState == Igra) {
            BeginDrawing();
            //dodati fade in efekat
            DrawTextureEx(sobapresvlacenje, (Vector2){0, 0}, 0.0f, (float)GetScreenWidth()/(float)sobapresvlacenje.width, WHITE);
            DrawTexturePro(charcustom, characternkd, {(float)GetScreenWidth()/4.0f , (float)GetScreenHeight()/3.0f, (float)characternkd.width, (float)
                characternkd.height}, (Vector2){0,0},0.0f, WHITE);

            if (GenerateWordlist) {
                RandomiseWordlist();
            }
            //SUDIJA
            if (starting) {
                for (int i = 0; i<3; i++) {     //Neka bude 3 npca
                    NPC npc;
                    npc.make();
                    npc.spawn();
                    npc.update();
                    npcs.add(npc);
                }
                Sudija();
            }







            EndDrawing();


        }
        //Pocetni Ekran Logika
        if (GlavniState == Pocetni_ekran) {

            //magla ugasena u podesavanjima
            if (!pod.magla && panel.open) ToggleBlur();

            //random vreme kad se pojavi magla
            if (pod.magla && mainst == Menu && !BlurJeOtvoren()) {
                blurTimer -= GetFrameTime();
                if (blurTimer <= 0.0f) {
                    float x = w * GetRandomValue(10, 40) / 100.0f;
                    float y = h * GetRandomValue(10, 40) / 100.0f;
                    float bw = w * GetRandomValue(30, 50) / 100.0f;
                    float bh = h * GetRandomValue(30, 50) / 100.0f;
                    ToggleBlur({x, y, bw, bh});
                    blurTimer = (float)GetRandomValue(8, 15);
                }
            }



            UpdateBlur(cloth);

            BeginTextureMode(panel.scena);
            ClearBackground(RAYWHITE);
            DrawUI(UIelem, LoadingScreenBg, GlavniState, achievements);
            if (pod.sneg) DrawSnow();
            EndTextureMode();

            BeginDrawing();
            ClearBackground(BLACK);

            DrawBlur(cloth);
            EndDrawing();

            GenerateWordlist = true;    // resetuje mogucnost pravljenja nove worliste
            starting = true;    // resetuje sudiju
        }
    }

    BlurUnload();
    UnloadMusicStream(menuMuzika);
    UnloadTexture(LoadingScreenBg);
    UnloadTexture(UIelem);
    UnloadTexture(cloth);
    UnloadTexture(achievements);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}