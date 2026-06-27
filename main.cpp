/*#include <iostream>
#include <string>*/
#include "raylib.h"
#include <cmath>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

struct skinBlocco{
    Vector2 pos;
    int tipo;
    float durezza;
    float luce;
    bool placeable = true;
};

struct dropBlocco{
    Vector2 pos;
    int tipo;
};



struct slotInventory{
    int quantity;
    int tipo;
};

struct mouseInventory{
    int quantity = 0;
    int tipo = -1;
};

Vector2 generazioneMondo(int noiseMult, float gridSize, float seed){
    float controllo = (sinf(noiseMult * 0.05f) + 1.0f) / 2.0f;
    
    float pianure = sinf(noiseMult * 0.1f + seed*0.001f) * gridSize * 1.5f;
    float colline  = sinf(noiseMult * 0.3f + seed*0.002f) * gridSize * 3.0f * controllo;
    float montagne = sinf(noiseMult * 0.05f + seed*0.0015f) * gridSize * 6.0f * controllo * controllo;
    float dettagli = sinf(noiseMult * 0.8f + seed*0.003f) * gridSize * 0.3f;
    
    
    float noise = pianure + colline + montagne + dettagli; 
    float y = round((500 + noise * 2) / gridSize) * gridSize;
    return {gridSize * noiseMult, y};
    
}

bool monoCrafting(int size, slotInventory craftType[2][2], int type){

    bool monoCraft = false;
    int count = 0;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            int tipoSlot = craftType[j][i].tipo;
            if(tipoSlot == -1) continue;
            if(tipoSlot != type) return false;
            count++;
        
        }
    }

    return count == 1;
    
}


void generaColonna(float x, float y, float gridSize, int altezzaMondo, vector<skinBlocco>&posBlocks){
    posBlocks.push_back({{x, y}, 0, 60});
    for(float i = y + gridSize; i < altezzaMondo; i+= gridSize){
        int tipo;
        float durezza;
        float profondo = (i-y) / gridSize;
        
        
        if(profondo < 4){
            int rndTree = GetRandomValue(0, 100); 
            tipo = 1;
            durezza = 60;
            if(rndTree <= 4){
                int altezzaAlbero = GetRandomValue(3, 6);
                for(int j = 1; j < altezzaAlbero; j++){
                    posBlocks.push_back({{x, y-gridSize*j}, 10, 120});
                }
                for(int base = 1; base < 4; base++){
                    for(int altezza = 1; altezza < 5; altezza++){
                        posBlocks.push_back({{(x-base*gridSize)+2*gridSize, (y-altezza*gridSize)-(altezzaAlbero-1)*gridSize}, 9, 30});
                    }
                }
                
            }
        }else{
            int rnd = GetRandomValue(0, 100); 
            if(profondo > 160 && rnd < 1){
                tipo = 7;
                durezza = 450;
            }
            else if(profondo > 140 && rnd < 2){
                tipo = 4;
                durezza = 450;
            }
            else if(profondo > 100 && rnd < 2){
                tipo = 6;
                durezza = 450;
            }else if(profondo > 50 && rnd < 1){
                tipo = 5;
                durezza = 450;
            }else if(profondo > 5 && rnd < 1){
                tipo = 8;
                durezza = 450;
            }
            else{
                tipo = 2;
                durezza = 450;
            }
           
        }
        
        posBlocks.push_back({{x, i}, tipo, durezza});
    }
}


int getDurezzaBlocco(int tipo){
    switch(tipo){
        case 0:
            return 60;
            break;
        case 1:
            return 60;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            return 450;
            break;
        case 9:
            return 20;
            break;
        case 10:
            return 120;
            break;
        case 11:
            return 100;
            break;
        case 13:
            return 100;
            break;
        default:
            return 60;
            break;
    }
}

bool getPlaceable(int tipo){
    switch(tipo){
        case 12:
            return false;
        default:
            return true;
    }
        
}

Texture2D getTexture(int tipo, Texture2D textures[]){
    switch(tipo){
        //Texture2D textures[] = {grass, dirt, stone, diamond, iron, gold, emerald, coal, none, error, oakLeaves, oakLog};
    case -1:
        return textures[8];
        break;
    case 0:
        return textures[0];
        break;
    case 1:
        return textures[1];
        break;
    case 2:
        return textures[2];
        break;
    case 4:
        return textures[3];
        break;
    case 5:
        return textures[4];
        break;
    case 6:
        return textures[5];
        break;
    case 7:
        return textures[6];
        break;
    case 8:
        return textures[7];
        break;
    case 9:
        return textures[10];
        break;
    case 10:
        return textures[11];
        break;
    case 11:
        return textures[12];
        break;
    case 12:
        return textures[13];
        break;
    case 13:
        return textures[14];
        break;
    default:
        return textures[9];
        break;
    }    
}

int main(){
    const int screenHeight = 720;
    const int screenWidth = 1280;
    
    float posX = screenWidth/2, posY = screenHeight/2;
    float scaleBlocks = 4.0f;
    int scaleHUD = scaleBlocks-1;
    float dropScale = 1.5f;
    
    
    int sizeBlocks = 16;
    float gridSize = sizeBlocks * scaleBlocks;
    int mirror = 1;
    int spd = 4;
    int slotSelected = 0;
    int tipoDistrutto = -1;
    float jumpForce = 0;
    float acc = 0;
    float gravity = -0.1;
    
    float tempoScavo = 0;
    float tempoFisso;
    bool findScavo;
    bool death = false;
    
    float vita = 10;
    float danno = 0;
    float fallYtop = 0;
    
    float angleAnim = 0;
    float angleScavo = 0;
    float tempoAnim = 0;
    int nAnim = 1;
    int altezzaMondo = 200*gridSize;
    
    bool mouseDrag = false;
    bool showDrop = false;
    int minCol = 0;
    int maxCol = 29;
    
    int xInv = 0, yInv = 0, xCraft = 0, yCraft = 0;
    
    int direction = 0;
    
    int altezzaInv = 4, larghezzaInv = 9;
    
    bool isJumping = false;
    bool falling = false;
    
    bool openInv = false;
    
    
    
    InitWindow(screenWidth, screenHeight, "Minecraft");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    float seed = GetRandomValue(10000, 99999);
    
    
    
    Texture2D head = LoadTexture("textures/entity/steve/head.png");
    Texture2D body = LoadTexture("textures/entity/steve/body.png");
    
    Texture2D armL = LoadTexture("textures/entity/steve/armL.png");
    Texture2D armR = LoadTexture("textures/entity/steve/armR.png");
    
    Texture2D legL = LoadTexture("textures/entity/steve/legL.png");
    Texture2D legR = LoadTexture("textures/entity/steve/legR.png");
    
    Texture2D grass = LoadTexture("textures/blocks/grass.png");
    Texture2D dirt = LoadTexture("textures/blocks/dirt.png");
    Texture2D stone = LoadTexture("textures/blocks/stone.png");
    Texture2D gold = LoadTexture("textures/blocks/gold_ore.png");
    Texture2D iron = LoadTexture("textures/blocks/iron_ore.png");
    Texture2D diamond = LoadTexture("textures/blocks/diamond_ore.png");
    Texture2D coal = LoadTexture("textures/blocks/coal_ore.png");
    Texture2D emerald = LoadTexture("textures/blocks/emerald_ore.png");
    Texture2D error = LoadTexture("textures/blocks/error.png");
    Texture2D none = LoadTexture("textures/blocks/none.png");
    Texture2D oakLeaves = LoadTexture("textures/blocks/oak_leaves.png");
    Texture2D oakLog = LoadTexture("textures/blocks/oak_log.png");
    Texture2D oakPlanks = LoadTexture("textures/blocks/oak_planks.png");
    Texture2D craftingTable = LoadTexture("textures/blocks/crafting_table.png");
    
    Texture2D stick = LoadTexture("textures/items/stick.png");
    
    Texture2D textures[] = {grass, dirt, stone, diamond, iron, gold, emerald, coal, none, error, oakLeaves, oakLog, oakPlanks, stick, craftingTable};
    
    Texture2D containerHeart = LoadTexture("textures/hud/heart/container.png");
    Texture2D fullHeart = LoadTexture("textures/hud/heart/full.png");
    //Texture2D halfHeart = LoadTexture("textures/hud/heart/half.png");
    
    Texture2D containerFood = LoadTexture("textures/hud/food/food_empty.png");
    Texture2D fullFood = LoadTexture("textures/hud/food/food_full.png");
    //Texture2D halfFood = LoadTexture("textures/hud/food/food_half.png");
    
    Texture2D hotbar = LoadTexture("textures/hud/hotbar.png");
    Texture2D inventoryTexture = LoadTexture("textures/hud/container/inventory.png");
    Texture2D hotbarSelection = LoadTexture("textures/hud/hotbar_selection.png");
    
    Texture2D destroyTexture = LoadTexture("textures/animations/destroy_stages.png");
    
    Texture2D button = LoadTexture("textures/hud/buttons.png");
    
    Font classicFont = LoadFont("textures/font/Minecraftia-Regular.ttf");
    
    Rectangle playerSource = {
        0, 0, 8, 8
    };
    
    Rectangle playerDest = {
        posX+(8*scaleBlocks)/2, posY+8*scaleBlocks, 8*scaleBlocks, 8*scaleBlocks
    };
    
    Vector2 origin = {(8*scaleBlocks)/2, 8*scaleBlocks};

    Rectangle armsSource = {
        0, 0, 4, 12
    };
    
    
    
    Rectangle armsDest = {
        posX+scaleBlocks+2+(8*scaleBlocks)/4, posY+8*scaleBlocks, 4*scaleBlocks, 12*scaleBlocks
    };

    Rectangle legsSource = {
        0, 0, 4, 12
    };
    
    Rectangle legsDest = {
        posX+scaleBlocks+2+(8*scaleBlocks)/4 , posY+(8*scaleBlocks)*2.5f, 4*scaleBlocks, 12*scaleBlocks
    };
    
    Rectangle collisionPlayer = {
        posX, posY, 10*scaleBlocks, 28*scaleBlocks
    };

    Camera2D cam = {0};
    cam.target = {armsDest.x, armsDest.y};
    cam.offset = {screenWidth/2, screenHeight/2};
    cam.zoom = 1.0f;

    vector<skinBlocco>posBlocks = {};
    vector<dropBlocco>dropBlocks = {};
    
    Rectangle destroySource = {
        0, 0, 16, 16
    };
    
    Rectangle destroyDest = {
        0, 0, 16*scaleBlocks, 16*scaleBlocks
    };
    
    Rectangle dropRect{
        0, 0, 16*dropScale, 16*dropScale
    };
    
    Rectangle buttonSource = {
        0, 0, 200, 20
    };
    
    Rectangle buttonDest{
        0, 0, 200*scaleBlocks, 20*scaleBlocks
    };
    
    Rectangle morteDrop{
        0, 0, 16*dropScale, 16*dropScale
    };

    mouseInventory mouseInfo = {};

    for(int i = 0; i < 30; i++){
        /*int rndGen = GetRandomValue(-1, 1);
        posBlocks.push_back({sizeBlocks * scaleBlocks *i, (sizeBlocks*scaleBlocks)*rndGen+500});*/
        
        Vector2 sup = generazioneMondo(i, gridSize, seed);
        generaColonna(sup.x, sup.y, gridSize, altezzaMondo, posBlocks);
    }

    /*for(auto& blocco : posBlocks){
        for(int i = blocco.pos.y + gridSize; i < altezzaMondo; i+= gridSize){
            newBlocks.push_back({blocco.pos.x, blocco.pos.y}); 
                    
        }
                        
    }
            
    posBlocks.insert(posBlocks.end(), newBlocks.begin(), newBlocks.end());
    newBlocks.clear();*/

    //vector<slotInventory>inventory = {};
    slotInventory FullInventory[larghezzaInv][altezzaInv] = {};
    slotInventory MorteInventory[larghezzaInv][altezzaInv] = {};
    
    slotInventory miniCrafting[2][2] = {};
    slotInventory craftato = {0, -1};
    
    for(int i = 0; i < altezzaInv; i++){
        for(int j = 0; j < larghezzaInv; j++){
            FullInventory[j][i].tipo = -1;
            FullInventory[j][i].quantity = 0;
            MorteInventory[j][i].tipo = -1;
            MorteInventory[j][i].quantity = 0;
        }
    }
    
    for(int i = 0; i < 2; i++){
        for(int j = 0; j < 2; j++){
            miniCrafting[j][i].tipo = -1;
            miniCrafting[j][i].quantity = 0;
        }
    }
    
    while(!WindowShouldClose()){
        collisionPlayer.x = playerDest.x - 5*scaleBlocks;
        collisionPlayer.y = playerDest.y - 8*scaleBlocks;
        cam.target = {armsDest.x, armsDest.y};
        float angle = atan2f(GetMousePosition().y - posY + sizeBlocks/2, GetMousePosition().x - posX + sizeBlocks/2) * RAD2DEG;
        
        int playerCol = playerDest.x / gridSize;
        
        if(IsKeyPressed(KEY_E) && !openInv){
            openInv = true;
        }else if(IsKeyPressed(KEY_E) && openInv){
            openInv = false;
        }
        
        while(maxCol < playerCol + 20){
            maxCol++;
            Vector2 superficie = generazioneMondo(maxCol, gridSize, seed);
            generaColonna(superficie.x, superficie.y, gridSize, altezzaMondo, posBlocks); 
        }
        
        while(minCol > playerCol - 20){
            minCol--;
            Vector2 superficie = generazioneMondo(minCol, gridSize, seed);
            generaColonna(superficie.x, superficie.y, gridSize, altezzaMondo, posBlocks); 
        }
        
        
        
        if(abs(angle) >= 90){
            origin = {(8*scaleBlocks)/2, 0};
            mirror = -1;
        }else{
            origin = {(8*scaleBlocks)/2, 8*scaleBlocks};
            mirror = 1;
        }
        
        playerSource.height = abs(playerSource.height) * mirror;
        armsSource.width = abs(armsSource.width) * mirror;
        legsSource.width = abs(legsSource.width) * mirror;


        
        
        if(IsKeyDown(KEY_SPACE) && !isJumping){
            jumpForce = 7.5;
            gravity = -0.3;
            isJumping = true;
        }
        
        if(IsKeyDown(KEY_LEFT_CONTROL)){
            spd = 6;
        }else{
            spd = 4;
        }
        
        if(isJumping){
            jumpForce += gravity;
            playerDest.y -= jumpForce;
            armsDest.y -= jumpForce;
            legsDest.y -= jumpForce;
        }
        
        
        
        bool collision = false;
        
        for(auto& i : posBlocks){
            if(CheckCollisionRecs(legsDest, {i.pos.x, i.pos.y, gridSize, gridSize}) && (i.tipo != 9 && i.tipo != 10)){
                isJumping = false;
                collision = true;
                acc = 0;
                gravity = 0;
                jumpForce = 0;
            }
        }
        direction = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
        for(auto& i : posBlocks){
            if(CheckCollisionRecs({collisionPlayer.x + 1.0f, collisionPlayer.y, collisionPlayer.width, collisionPlayer.height}, {i.pos.x, i.pos.y, gridSize, gridSize}) && (i.tipo != 9 && i.tipo != 10)){
                if (direction > 0) direction = 0;
                break;

            }
        }
        
        for(auto& i : posBlocks){
            
            if(CheckCollisionRecs({collisionPlayer.x - 1.0f, collisionPlayer.y, collisionPlayer.width, collisionPlayer.height}, {i.pos.x, i.pos.y, gridSize, gridSize}) && (i.tipo != 9 && i.tipo != 10)){
                if (direction < 0) direction = 0;
                break;

            }
        }
        
        for(auto& i : posBlocks){
            if(CheckCollisionRecs({collisionPlayer.x, collisionPlayer.y, collisionPlayer.width, collisionPlayer.height}, {i.pos.x, i.pos.y, gridSize, gridSize}) && (i.tipo != 9 && i.tipo != 10)){
                if(isJumping && jumpForce > 0) jumpForce = 0;
                break;

            }
        }
        
        /*for(auto& i : posBlocks){
            for(int j = 1; j < 4; j++){
                float targetX = i.pos.x * j + gridSize;
                bool trovato = any_of(posBlocks.begin(), posBlocks.end(), [&](const skinBlocco& b){
                    return b.pos.x == targetX;
                });
                if(trovato){
                    i.luce += 1.0f/3;
                }
            }
            
        }*/
        
        for(auto it = dropBlocks.begin(); it != dropBlocks.end(); it++){
            dropRect.x = it->pos.x;
            dropRect.y = it->pos.y;
            if(CheckCollisionRecs(collisionPlayer, dropRect)){
                
                    
                bool trovato = false;
                for(int i = 3; i >= 0; i--){
                    for(int j = 0; j < 9; j++){
                        if(FullInventory[j][i].tipo == it->tipo && FullInventory[j][i].quantity < 64){
                            FullInventory[j][i].quantity++;
                            FullInventory[j][i].tipo = it->tipo;
                            trovato = true;
                            break;
                        }
                    }
                }
                    
                if(!trovato){
                    bool fullUsed = true;
                    for(int i = 3; i >= 0; i--){
                        for(int j = 0; j < 9; j++){
                            if(FullInventory[j][i].tipo == -1){
                                FullInventory[j][i].quantity = 1;
                                FullInventory[j][i].tipo = it->tipo;
                                fullUsed = false;
                                break;
                            }
                        }
                        if(!fullUsed) break;
                            
                    }
                    if(fullUsed){
                        //inventory.push_back({1, it->tipo});
                        bool trovatoSlot = false;
                        for(int i = 3; i >= 0 && !trovatoSlot; i--){
                            for(int j = 0; j < 9; j++){
                                if(FullInventory[j][i].tipo == -1 || FullInventory[j][i].tipo == it->tipo){
                                    if(FullInventory[j][i].tipo == -1){
                                        FullInventory[j][i].quantity = 1;
                                        FullInventory[j][i].tipo = it->tipo;
                                    }else{
                                        FullInventory[j][i].quantity++;
                                    }
                                    trovatoSlot = true;
                                    break;
                                }
                                
                            }
                        }
                        
                    }
                }
                
                dropBlocks.erase(it);
                break;

            }
        }
        
        
            
        playerDest.x += spd * direction;
        armsDest.x += spd * direction;
        legsDest.x += spd * direction;
        
        
        if(!collision && !isJumping){
            gravity = -0.3;
            acc += gravity;
            playerDest.y -= acc;
            armsDest.y -= acc;
            legsDest.y -= acc;
        }
        
        if(!collision && !falling){
            fallYtop = collisionPlayer.y;
            falling = true;
        }
        
        if(collision && falling){
            danno = (collisionPlayer.y - fallYtop)/gridSize - 3;
            if(danno > 0) vita -= danno/2;
            fallYtop = 0;
            falling = false;
        }
        
        if(vita <= 0 && !death){
            
            for(int i = 0; i < altezzaInv; i++){
                for(int j = 0; j < larghezzaInv; j++){
                    MorteInventory[j][i] = FullInventory[j][i];
                    FullInventory[j][i] = {0, -1};
                }
            }
            
            
            morteDrop.x = playerDest.x;
            morteDrop.y = playerDest.y;
            
            playerDest.x = 0.0f;
            armsDest.x = 0.0f;
            legsDest.x = 0.0f;
            
            playerDest.y = posY+8*scaleBlocks;
            armsDest.y = posY+8*scaleBlocks;
            legsDest.y = posY+8*scaleBlocks * 2.5f;
            
            death = true;
            
        }
        
        if(IsKeyDown(KEY_R)){
            
            
            showDrop = true;
            death = false;
            vita = 10;
        }
        
        if(CheckCollisionRecs(collisionPlayer, morteDrop) && showDrop){
            for(int i = 3; i >= 0; i--){
                for(int j = 0; j < larghezzaInv; j++){
                    if(FullInventory[j][i].tipo == -1){
                        bool findMorte = false;
                        for(int k = 3; k >= 0; k--){
                            for(int z = 0; z < larghezzaInv; z++){
                                if(MorteInventory[z][k].tipo != -1){
                                    FullInventory[j][i] = MorteInventory[z][k];
                                    MorteInventory[z][k] = {0, -1};
                                    findMorte = true;
                                    break;
                                }
                            }
                            if(findMorte){
                                break;
                            }
                        }
                    }
                    
                }
            }
            showDrop = false;
        }
        
        if(direction != 0){
            angleAnim = (sin(GetTime() * 5.0f) + 1.0f) / 2.0f * (45.0f - (-45)) + (-45.0f);
        }else{
            angleAnim = 0.0f;
        }


        
        
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), cam);
            Vector2 block = {floor(mousePos.x / gridSize) * gridSize, floor(mousePos.y / gridSize) * gridSize};

            auto it = find_if(posBlocks.begin(), posBlocks.end(), [&](skinBlocco b){
                return b.pos.x == block.x && b.pos.y == block.y;
            });
            
            
            static Vector2 lastBlock = {-1, -1};
            
    
            if(block.x != lastBlock.x || block.y != lastBlock.y){
                findScavo = false;
                nAnim = 1;
                destroySource.x = 0;
                lastBlock = block;
            }

            if(it != posBlocks.end() && !findScavo){
                tempoScavo = it->durezza;
                tempoFisso = it->durezza;
                tempoAnim = tempoScavo/10;
                findScavo = true;
                
            }
            if(it != posBlocks.end()){
                destroySource.width = 16;
                angleScavo = (sin(GetTime() * 8.0f) + 1.0f) / 2.0f * (-65.0f* mirror - (-30.0f* mirror)) + (-30.0f* mirror) ;
                if(tempoScavo >= 0 && findScavo) tempoScavo--;
                
                if(tempoScavo < tempoFisso-tempoAnim*nAnim){
                    nAnim++;
                    destroySource.x += 16;
                }
                destroyDest.x = block.x;
                destroyDest.y = block.y;
            }

            if(it != posBlocks.end() && tempoScavo <= 0.0f){
                tipoDistrutto = it->tipo;
                posBlocks.erase(it);
                
                bool trovato = false;
                /*for(auto& slot : inventory){
                    if(slot.tipo == tipoDistrutto && slot.quantity < 64){
                        slot.quantity++;
                        slot.tipo = tipoDistrutto;
                        trovato = true;
                        break;
                    }
                }*/
                
                if(!trovato){
                    
                    dropBlocks.push_back({{block.x, block.y}, tipoDistrutto});
                }
                findScavo = false;
                nAnim = 1;
                destroySource.x = 0;
                angleScavo = 0.0f;
                destroySource.width = 0;
            }

            

            
        }else{
            angleScavo = 0.0f;
            findScavo = false;
            nAnim = 1;
            destroySource.x = 0;
            angleScavo = 0.0f;
            destroySource.width = 0;
        }
        bool blockHand = slotSelected < larghezzaInv && FullInventory[slotSelected][3].quantity > 0;
        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){

            Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), cam);
            Vector2 block = {floor(mousePos.x / gridSize) * gridSize, floor(mousePos.y / gridSize) * gridSize};
            
            bool occupato = false;
            
            for(auto& b : posBlocks){
                if(b.pos.x == block.x && b.pos.y == block.y){
                    occupato = true;
                    break;
                }
            }
            
            
            if(blockHand && !occupato && getPlaceable(FullInventory[slotSelected][3].tipo)){
                Rectangle nuovoBlocco = {block.x, block.y, gridSize, gridSize};
                
                if(!CheckCollisionRecs(collisionPlayer, nuovoBlocco)){
                    if(FullInventory[slotSelected][3].quantity > 0){
                        posBlocks.push_back({block, FullInventory[slotSelected][3].tipo, (float)getDurezzaBlocco(FullInventory[slotSelected][3].tipo)});
                        FullInventory[slotSelected][3].quantity--;
                        if(FullInventory[slotSelected][3].quantity == 0){
                            FullInventory[slotSelected][3] = {0, -1};
                        }
                    }
                }
                
            }
        }
        
        
        
        for(int i = 0; i < altezzaInv; i++){
            for(int j = 0; j < larghezzaInv; j++){
                bool pressed = CheckCollisionPointRec(GetMousePosition(), {j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2,18*scaleHUD, 18*scaleHUD});
                if(pressed){
                    xInv = floor(j*scaleHUD*18+screenHeight/2 + scaleHUD*13)/(scaleHUD*18)-7;
                    yInv = floor(i*scaleHUD*18 + screenHeight/2)/(scaleHUD*18)-6;
                }
            }
        
        }
        
        if(IsKeyPressed(KEY_ONE)){
            slotSelected = 0;
        }else if(IsKeyPressed(KEY_TWO)){
            slotSelected = 1;
        }else if(IsKeyPressed(KEY_THREE)){
            slotSelected = 2;
        }else if(IsKeyPressed(KEY_FOUR)){
            slotSelected = 3;
        }else if(IsKeyPressed(KEY_FIVE)){
            slotSelected = 4;
        }else if(IsKeyPressed(KEY_SIX)){
            slotSelected = 5;
        }else if(IsKeyPressed(KEY_SEVEN)){
            slotSelected = 6;
        }else if(IsKeyPressed(KEY_EIGHT)){
            slotSelected = 7;
        }else if(IsKeyPressed(KEY_NINE)){
            slotSelected = 8;
        }
        
        if(GetMouseWheelMove() > 0){
            if(slotSelected > 0) slotSelected--;
            //if(slotSelected == 0) slotSelected = 8;
        }else if(GetMouseWheelMove() < 0){
            if(slotSelected < 8) slotSelected++;
            //if(slotSelected == 8) slotSelected = 0;
            
        }

        for(int i = 0; i < altezzaInv; i++){
                    for(int j = 0; j < larghezzaInv; j++){
                            //DrawRectangle(j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2,18*scaleHUD, 18*scaleHUD, (Color){255,0,0,128});
                        bool pressed = CheckCollisionPointRec(GetMousePosition(), {j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2,18*scaleHUD, 18*scaleHUD});
                        if(pressed){
                            xInv = floor(j*scaleHUD*18+screenHeight/2 + scaleHUD*13)/(scaleHUD*18)-7;
                            yInv = floor(i*scaleHUD*18 + screenHeight/2)/(scaleHUD*18)-6;
                        }
                        if(pressed && openInv){
                            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !mouseDrag){
                                
                                if(FullInventory[xInv][yInv].tipo != -1 && FullInventory[xInv][yInv].quantity != 0){
                                    mouseInfo.tipo = FullInventory[xInv][yInv].tipo;
                                    mouseInfo.quantity = FullInventory[xInv][yInv].quantity;
                                    FullInventory[xInv][yInv] = {0, -1};
                                    mouseDrag = true;
                                }
                            }else if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseDrag){
                                if((FullInventory[xInv][yInv].tipo == -1 || FullInventory[xInv][yInv].tipo == mouseInfo.tipo)){
                                    bool resetMouse = false;
                                    if(FullInventory[xInv][yInv].tipo == -1){
                                        FullInventory[xInv][yInv] = {mouseInfo.quantity, mouseInfo.tipo};
                                        resetMouse = true;
                                    }
                                    else if(FullInventory[xInv][yInv].tipo == mouseInfo.tipo && FullInventory[xInv][yInv].quantity < 64){
                                        FullInventory[xInv][yInv].quantity += mouseInfo.quantity;
                                        resetMouse = true;
                                    }
                                    if(resetMouse){
                                        mouseInfo.tipo = -1;
                                        mouseInfo.quantity = 0;
                                        mouseDrag = false;
                                    }
                                }
                            }
                        }
                    }
                
        }
        
        
        
        
        if(mouseInfo.tipo != -1 && !openInv){
            bool resetMouse = false;
            for(int i = 3; i >= 0; i--){
                for(int j = 0; j < 9; j++){
                    if(FullInventory[j][i].tipo == -1){
                        FullInventory[j][i].tipo = mouseInfo.tipo;
                        FullInventory[j][i].quantity = mouseInfo.quantity;
                        resetMouse = true;
                        break;
                    }
                    
                }
                if(resetMouse) break;
            }
            
            if(resetMouse){
                mouseInfo.tipo = -1;
                mouseInfo.quantity = 0;
                mouseDrag = false;
            }
        }
        
        for(int i = 0; i < 2; i++){
            for(int j = 0; j < 2; j++){
                bool pressed = CheckCollisionPointRec(GetMousePosition(), {j*scaleHUD*18+screenHeight/2 + scaleHUD*92, i*scaleHUD*18 + screenHeight/2 - 43*scaleBlocks, 18*scaleHUD, 18*scaleHUD});
                
                if(pressed){
                    xCraft = j;
                    yCraft = i;
                    
                    if(mouseInfo.tipo == miniCrafting[xCraft][yCraft].tipo){
                        if(openInv && pressed){
                            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                                
                                miniCrafting[xCraft][yCraft].quantity += mouseInfo.quantity;
                                mouseInfo.quantity = 0;
                                
                            }else if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                                
                                miniCrafting[xCraft][yCraft].quantity += 1;
                                mouseInfo.quantity -= 1;
                                
                            }
                        }
                    }else if(openInv && mouseInfo.tipo != -1){
                        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                            miniCrafting[xCraft][yCraft] = {mouseInfo.quantity, mouseInfo.tipo};
                            mouseInfo.quantity = 0; 
                            
                        }else if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                            miniCrafting[xCraft][yCraft] = {1, mouseInfo.tipo};
                            mouseInfo.quantity -= 1; 
                        }
                        
                    }else if(openInv && mouseInfo.tipo == -1){
                        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                            mouseDrag = true;
                            mouseInfo.quantity = miniCrafting[xCraft][yCraft].quantity;
                            mouseInfo.tipo = miniCrafting[xCraft][yCraft].tipo;
                            miniCrafting[xCraft][yCraft] = {0, -1};
                        }
                    }
                    
                    if(mouseInfo.quantity <= 0){
                        mouseInfo.tipo = -1;
                        mouseDrag = false;
                    }
                }
                
            }
        
        }
        
        if(monoCrafting(2, miniCrafting, 10)){
            craftato.tipo = 11;
            craftato.quantity = 4; 
        }else if((
        miniCrafting[0][0].tipo == 11 &&
        miniCrafting[0][1].tipo == 11 &&
        miniCrafting[1][0].tipo == -1 &&
        miniCrafting[1][1].tipo == -1) ||
        (miniCrafting[1][0].tipo == 11 &&
        miniCrafting[1][1].tipo == 11 &&
        miniCrafting[0][0].tipo == -1 &&
        miniCrafting[0][1].tipo == -1)){
            craftato.tipo = 12;
            craftato.quantity = 4; 
        }else if(
        miniCrafting[0][0].tipo == 11 && 
        miniCrafting[0][1].tipo == 11 &&
        miniCrafting[1][0].tipo == 11 &&
        miniCrafting[1][1].tipo == 11){
            craftato.tipo = 13;
            craftato.quantity = 1; 
        }else{
            craftato = {0, -1};
        }
        
        bool pressed = CheckCollisionPointRec(GetMousePosition(), {scaleHUD*18+screenHeight/2 + scaleHUD*130, scaleHUD*18 + screenHeight/2 - 50*scaleBlocks, 18*scaleHUD, 18*scaleHUD});
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(pressed && craftato.tipo != -1){
                mouseInfo.tipo = craftato.tipo;
                mouseInfo.quantity += craftato.quantity;
                for(int i = 0; i < 2; i++){
                    for(int j = 0; j < 2; j++){
                        miniCrafting[j][i].quantity -= 1;
                        if(miniCrafting[j][i].quantity <= 0){
                            miniCrafting[j][i] = {0, -1};
                        }
                    }
                }
                craftato = {0, -1};
                mouseDrag = true;
                
            }
        }
        
        
        
        BeginDrawing();
            ClearBackground(SKYBLUE);
            
            //DrawFPS(10, 10);
            //DrawText((to_string(xCraft)).c_str(), 10, 10, 20, GREEN);
            //DrawText((to_string(yCraft)).c_str(), 10, 30, 20, GREEN);
            
            BeginMode2D(cam);
                
                
                for(auto& i : posBlocks){
                        Texture2D blockTexture;
                        blockTexture = getTexture(i.tipo, textures);
                        DrawTextureEx(blockTexture, i.pos, 0.0f, scaleBlocks, WHITE);
                }
                DrawTexturePro(destroyTexture, destroySource, destroyDest, {0, 0}, 0.0f, WHITE);
                
                for(int i = 0; i < (int)dropBlocks.size(); i++){
                    Texture2D blockTexture;
                    blockTexture = getTexture(dropBlocks[i].tipo, textures);
                    DrawTextureEx(blockTexture, {dropBlocks[i].pos.x+gridSize/2-(16*dropScale)/2, dropBlocks[i].pos.y+gridSize/2-(16*dropScale)/2}, 0.0f, dropScale, WHITE);
                    
                    
                }
                
                
                //DrawRectangleRec(collisionPlayer, RED);
                
                
                
                
                DrawTexturePro(head, playerSource, playerDest, origin, angle, WHITE);
                
                DrawTexturePro(armL, armsSource, armsDest, {6, 2}, angleAnim*-1, WHITE);
                DrawTexturePro(body, armsSource, armsDest, {6, 2}, 0.0f, WHITE);
                DrawTexturePro(armR, armsSource, armsDest, {6, 2}, angleAnim + angleScavo, WHITE);
                
                DrawTexturePro(legL, legsSource, legsDest, {6, 2}, angleAnim, WHITE);
                DrawTexturePro(legR, legsSource, legsDest, {6, 2}, angleAnim*-1, WHITE);
                
                
                if(showDrop){
                    DrawRectangle(morteDrop.x, morteDrop.y, morteDrop.width, morteDrop.height, RED);
                }
                
                
                
            EndMode2D();
            
            
            
            DrawTextureEx(hotbar, {screenWidth/2-91*scaleBlocks, screenHeight-22*scaleBlocks}, 0.0f, scaleBlocks, WHITE);
            DrawTextureEx(hotbarSelection, {(screenWidth/2-91*scaleBlocks+(slotSelected*scaleBlocks*22))-2*slotSelected*scaleBlocks, (screenHeight-22*scaleBlocks)-1}, 0.0f, scaleBlocks, WHITE);
            if(openInv){
                DrawTextureEx(inventoryTexture, {screenWidth/2-88*scaleHUD, screenHeight/2-83*scaleHUD}, 0.0f, scaleHUD, WHITE);
            
                int bordoInv = 0;
                for(int i = 0; i < altezzaInv; i++){
                        if(i == altezzaInv-1){
                            bordoInv = 12;
                        }
                        for(int j = 0; j < larghezzaInv; j++){
                            Texture2D blockTexture;
                            blockTexture = getTexture(FullInventory[j][i].tipo, textures);
                            //DrawRectangle(j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2 + bordoInv,18*scaleHUD, 18*scaleHUD, (Color){255,0,0,128});
                            DrawTextureEx(blockTexture, {j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2 + bordoInv}, 0.0f, scaleHUD, WHITE);
                            if(FullInventory[j][i].quantity > 0){
                                DrawText(to_string(FullInventory[j][i].quantity).c_str(), j*scaleHUD*18+screenHeight/2 + scaleHUD*13, i*scaleHUD*18 + screenHeight/2 + bordoInv, 30, WHITE);
                            }
                        }
                    
                }
                
                for(int i = 0; i < 2; i++){
                    for(int j = 0; j < 2; j++){
                        Texture2D blockTexture;
                        blockTexture = getTexture(miniCrafting[j][i].tipo, textures);
                        //DrawRectangle(j*scaleHUD*18+screenHeight/2 + scaleHUD*92, i*scaleHUD*18 + screenHeight/2 - 43*scaleBlocks ,18*scaleHUD, 18*scaleHUD, (Color){255,0,0,128});    
                        DrawTextureEx(blockTexture, {j*scaleHUD*18+screenHeight/2 + scaleHUD*92, i*scaleHUD*18 + screenHeight/2 - 43*scaleBlocks}, 0.0f, scaleHUD, WHITE);
                        if(miniCrafting[j][i].quantity > 0){
                            DrawText(to_string(miniCrafting[j][i].quantity).c_str(), j*scaleHUD*18+screenHeight/2 + scaleHUD*92, i*scaleHUD*18 + screenHeight/2 - 43*scaleBlocks, 30, WHITE);
                        }
                    }
                }
            }
            if(craftato.tipo != -1){
                Texture2D blockTexture;
                blockTexture = getTexture(craftato.tipo, textures);
                DrawTextureEx(blockTexture, {scaleHUD*18+screenHeight/2 + scaleHUD*130, scaleHUD*18 + screenHeight/2 - 50*scaleBlocks}, 0.0f, scaleHUD, WHITE);
                if(craftato.quantity > 0){
                    DrawText(to_string(craftato.quantity).c_str(), scaleHUD*18+screenHeight/2 + scaleHUD*130, scaleHUD*18 + screenHeight/2 - 50*scaleBlocks, 30, WHITE);
                }
                
                //DrawRectangle(scaleHUD*18+screenHeight/2 + scaleHUD*130, scaleHUD*18 + screenHeight/2 - 50*scaleBlocks ,18*scaleHUD, 18*scaleHUD, (Color){255,0,0,128});
            }
            if(mouseInfo.tipo != -1){
                Texture2D blockTexture;
                blockTexture = getTexture(mouseInfo.tipo, textures);
                DrawTextureEx(blockTexture, GetMousePosition(), 0.0f, scaleHUD, WHITE);
                if(mouseInfo.quantity > 0){
                    DrawText(to_string(mouseInfo.quantity).c_str(), GetMouseX(), GetMouseY(), 30, WHITE);
                }
            }
            
            
            for(int i = 0; i < larghezzaInv; i++){
                Texture2D blockTexture;
                blockTexture = getTexture(FullInventory[i][3].tipo, textures);
                    
                DrawTextureEx(blockTexture, {(screenWidth/2-91*scaleBlocks + i * gridSize)+17.5f*(i+1), (screenHeight-22*scaleBlocks) + 20}, 0.0f, scaleHUD, WHITE);
                if(FullInventory[i][3].quantity > 0){
                    DrawText(to_string(FullInventory[i][3].quantity).c_str(), (screenWidth/2-91*scaleBlocks + i * gridSize)+17.5f*(i+1), (screenHeight-22*scaleBlocks) + 20, 30, WHITE);
                }
            }
            
            
            
            
            for(int i = 0; i < 10; i++){
                DrawTextureEx(containerHeart, {(screenWidth/2+(i*9*scaleHUD))-9*scaleBlocks*10, screenHeight-9*scaleHUD-22*scaleBlocks}, 0.0f, scaleHUD, WHITE);
            }
            
            for(int i = 0; i < vita; i++){
                DrawTextureEx(fullHeart, {(screenWidth/2+(i*9*scaleHUD))-9*scaleBlocks*10, screenHeight-9*scaleHUD-22*scaleBlocks}, 0.0f, scaleHUD, WHITE);
            }
            
            
            
            for(int i = 10; i > 0; i--){
                DrawTextureEx(containerFood, {(screenWidth/2+(i*9*scaleHUD)) + 2*10*scaleBlocks, screenHeight-9*scaleHUD-22*scaleBlocks}, 0.0f, scaleHUD, WHITE);
                DrawTextureEx(fullFood, {(screenWidth/2+(i*9*scaleHUD)) + 2*10*scaleBlocks , screenHeight-9*scaleHUD-22*scaleBlocks}, 0.0f, scaleHUD, WHITE);
            }
            
            
            
            if(vita <= 0){
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color{255, 0, 0, 100}));
                DrawTextEx(classicFont, "Game over!", {screenWidth/2-MeasureText("Game over!", 90)/2.0f, screenHeight/2-200}, 90, 7,WHITE);
                DrawTextEx(classicFont, "Score: ", {screenWidth/2-MeasureText("Score: ", 30)/2.0f, screenHeight/2-50}, 30, 3,WHITE);
                DrawTexturePro(button, buttonSource, {screenWidth/2-buttonDest.width/2, screenHeight/2+30, buttonDest.width, buttonDest.height}, {0, 0}, 0.0f, WHITE);
                DrawTexturePro(button, buttonSource, {screenWidth/2-buttonDest.width/2.0f, screenHeight/2+120, buttonDest.width, buttonDest.height}, {0, 0}, 0.0f, WHITE);
                DrawTextEx(classicFont, "Respawn", {screenWidth/2-MeasureText("Respawn", 30)/2.0f, screenHeight/2+15+buttonDest.height/2}, 30, 3,WHITE);
                DrawTextEx(classicFont, "Title menu", {screenWidth/2-MeasureText("Title menu", 30)/2.0f, screenHeight/2+105+buttonDest.height/2}, 30, 3,WHITE);
            
            }
            
            
        EndDrawing();
        
    }

    CloseWindow();
    return 0;

}
