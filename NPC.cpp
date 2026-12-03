//
// Created by Korisnik on 12/3/2026.
//
#include <cstdlib>
#include "NPC.h"
#include <raylib.h>

// Neka trka pocinje sa playerom na sredini ekrana
void make(NPS& npc, float screenWidth, float screenHeight, Rectangle character) {

    int r;
    while (true) {
        r = rand() % 10;
        if (r != 2) {
            npc.y = screenHeight / static_cast<float>(r % 10);
        }
    }


    npc.x = screenWidth / 2.0f;
    npc.speed = static_cast<float>(rand() % 10 +1.0f);
    npc.width = character.width;
    npc.height = character.height;




}

void spawn(NPC npc) {   //Mislim da ni nije neophodno, jer sam promeni glavnu ideju nakon ovoga
    Rectangle source = {npc.FrameWidth, npc.FrameHeight, npc.FrameWidth, npc.FrameHeight};
    DrawTextureRec(npc.character, source, {npc.x, npc.y}, WHITE);
}

void update(NPC& npc) {
    if (!npc.show) {
        return;
    }
    if (!npc.running) {
        Rectangle source = {npc.FrameWidth * npc.Idle, npc.FrameHeight, npc.FrameWidth, npc.FrameHeight}; // Idle animacija
        DrawTextureRec(npc.character, source, {npc.x, npc.y}, WHITE);
        if (npc.Idle == 1) {
            npc.Idle = 0;
            return;
        }
        npc.Idle ++;
        return;
    }

    if (npc.RunningVersion == 1) {
        Rectangle source = {0, 0 , npc.FrameWidth, npc.FrameHeight};
        DrawTextureRec(npc.character, source, {npc.x, 0}, WHITE);
        npc.RunningVersion = 0;
        return;
    }
    Rectangle source = {npc.FrameWidth, 0 , npc.FrameWidth, npc.FrameHeight};
    npc.x += npc.speed;
    DrawTextureRec(npc.character, source, {npc.x, 0}, WHITE);
    npc.RunningVersion = 1;
}