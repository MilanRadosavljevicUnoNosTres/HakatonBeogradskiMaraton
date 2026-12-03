//
// Created by Korisnik on 12/3/2026.
//

#ifndef UNTITLED2_NPC_H
#define UNTITLED2_NPC_H


class NPC {
    public:
    float speed, x, y, width, height;
    Texture2D character = LoadTexture("assets/NPC.png");
    int FrameWidth = character.width / 4;
    int FrameHeight = character.height / 2;
    bool Running = false;
    bool show = false;
    int Idle = 0;
    npc.RunningVersion = 0;
    // y = 0 trci ==>, y = FrameHeight ==> stoji
    // x = FrameWidth ==> trcanjeDrugo,  x = 0 ==> trcanjePrvo;

};


#endif //UNTITLED2_NPC_H
