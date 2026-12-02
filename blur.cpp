#include <cstddef>
#include <cmath>
#include "raylib.h"
#include "blur.h"

Panel panel;

void BlurInit() {
    const char *fs =
        "#version 330\n"
        "in vec2 fragTexCoord;\n"
        "in vec4 fragColor;\n"
        "uniform sampler2D texture0;\n"
        "uniform sampler2D mask;\n"
        "uniform vec4 colDiffuse;\n"
        "uniform vec2 texel;\n"
        "uniform float radius;\n"
        "uniform float amount;\n"
        "out vec4 finalColor;\n"
        "void main() {\n"
        "    vec4 sharp = texture(texture0, fragTexCoord);\n"
        "    float m = texture(mask, fragTexCoord).r * amount;\n"
        "    if (m < 0.01) { finalColor = sharp * colDiffuse * fragColor; return; }\n"
        "    vec4 sum = vec4(0.0);\n"
        "    float total = 0.0;\n"
        "    for (int x = -4; x <= 4; x++) {\n"
        "        for (int y = -4; y <= 4; y++) {\n"
        "            vec2 o = vec2(float(x), float(y));\n"
        "            float wgt = exp(-dot(o, o) / 8.0);\n"
        "            sum += texture(texture0, fragTexCoord + o * texel * radius) * wgt;\n"
        "            total += wgt;\n"
        "        }\n"
        "    }\n"
        "    vec4 blur = sum / total;\n"
        "    blur.rgb = mix(blur.rgb, vec3(0.85, 0.9, 1.0), 0.2);\n"
        "    finalColor = mix(sharp, blur, m) * colDiffuse * fragColor;\n"
        "}\n";

    int w = GetScreenWidth();
    int h = GetScreenHeight();
    panel.scena = LoadRenderTexture(w, h);
    panel.mask = LoadRenderTexture(w, h);
    SetTextureFilter(panel.scena.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(panel.mask.texture, TEXTURE_FILTER_BILINEAR);
    panel.shader = LoadShaderFromMemory(NULL, fs);
    panel.texelLoc = GetShaderLocation(panel.shader, "texel");
    panel.radiusLoc = GetShaderLocation(panel.shader, "radius");
    panel.amountLoc = GetShaderLocation(panel.shader, "amount");
    panel.maskLoc = GetShaderLocation(panel.shader, "mask");
    panel.radius = fmaxf(1.0f, h / 540.0f) * 2.0f;
    panel.area = {0, 0, 0, 0};
    panel.amount = 0.0f;
    panel.swept = 0.0f;
    panel.open = false;
}

//ako je otvoren zatvara ga, ako nije otvara na area
void ToggleBlur(Rectangle area) {
    if (panel.open) {
        panel.open = false;
        ShowCursor();
        return;
    }

    panel.area = area;
    panel.swept = 0.0f;
    panel.open = true;
    HideCursor();

    float cx = area.x + area.width / 2;
    float cy = area.y + area.height / 2;
    float rx = area.width / 2;
    float ry = area.height / 2;
    float mr = fminf(rx, ry);

    BeginTextureMode(panel.mask);
    ClearBackground(BLACK);
    BeginBlendMode(BLEND_ADDITIVE);

    //jezgro u sredini da nema rupa
    DrawCircle((int)cx, (int)cy, mr * 0.5f, WHITE);

    //random mrlje oko jezgra
    int broj = GetRandomValue(14, 22);
    for (int i = 0; i < broj; i++) {
        float ugao = GetRandomValue(0, 628) / 100.0f;
        float d = GetRandomValue(10, 80) / 100.0f;
        float r = mr * GetRandomValue(25, 60) / 100.0f;
        float px = cx + cosf(ugao) * rx * d;
        float py = cy + sinf(ugao) * ry * d;
        DrawCircle((int)px, (int)py, r * 0.55f, WHITE);
        DrawCircleGradient((int)px, (int)py, r, WHITE, BLACK);
    }

    EndBlendMode();
    EndTextureMode();
}

bool BlurJeOtvoren() {
    return panel.open || panel.amount > 0.0f;
}

//zovi pre BeginDrawing
void UpdateBlur(Texture2D cloth) {
    float dt = GetFrameTime();
    float h = (float)GetScreenHeight();
    float target = panel.open ? 1.0f : 0.0f;
    float korak = 1.5f * dt;

    if (panel.amount < target) panel.amount = fminf(panel.amount + korak, target);
    else if (panel.amount > target) panel.amount = fmaxf(panel.amount - korak * 2.0f, target);

    if (!panel.open || panel.amount < 0.6f) return;

    Vector2 m = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) panel.last = m;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        float cs = h * 0.18f / cloth.height;
        float cw = cloth.width * cs;
        float ch = cloth.height * cs;
        float dist = sqrtf((m.x - panel.last.x) * (m.x - panel.last.x) + (m.y - panel.last.y) * (m.y - panel.last.y));
        int steps = (int)(dist / (ch * 0.15f)) + 1;

        BeginTextureMode(panel.mask);
        for (int i = 1; i <= steps; i++) {
            float t = (float)i / steps;
            float px = panel.last.x + (m.x - panel.last.x) * t;
            float py = panel.last.y + (m.y - panel.last.y) * t;
            DrawTextureEx(cloth, {px - cw / 2, py - ch / 2}, 0.0f, cs, BLACK);
        }
        EndTextureMode();

        panel.swept += dist * ch * 0.8f;
        panel.last = m;

        //kad je skoro sve obrisano zatvaramo
        if (panel.swept >= panel.area.width * panel.area.height * 1.2f) ToggleBlur();
    }
}

//zovi unutar BeginDrawing
void DrawBlur(Texture2D cloth) {
    float w = (float)panel.scena.texture.width;
    float h = (float)panel.scena.texture.height;
    Rectangle src = {0, 0, w, -h};

    if (panel.amount <= 0.0f) {
        DrawTextureRec(panel.scena.texture, src, {0, 0}, WHITE);
        return;
    }

    float texel[2] = {1.0f / w, 1.0f / h};
    SetShaderValue(panel.shader, panel.texelLoc, texel, SHADER_UNIFORM_VEC2);
    SetShaderValue(panel.shader, panel.radiusLoc, &panel.radius, SHADER_UNIFORM_FLOAT);
    SetShaderValue(panel.shader, panel.amountLoc, &panel.amount, SHADER_UNIFORM_FLOAT);

    BeginShaderMode(panel.shader);
    SetShaderValueTexture(panel.shader, panel.maskLoc, panel.mask.texture);
    DrawTextureRec(panel.scena.texture, src, {0, 0}, WHITE);
    EndShaderMode();

    if (panel.open && panel.amount > 0.3f) {
        float cs = h * 0.18f / cloth.height;
        Vector2 m = GetMousePosition();
        DrawTextureEx(cloth, {m.x - cloth.width * cs / 2, m.y - cloth.height * cs / 2}, 0.0f, cs, WHITE);
    }
}

void BlurUnload() {
    UnloadShader(panel.shader);
    UnloadRenderTexture(panel.scena);
    UnloadRenderTexture(panel.mask);
}