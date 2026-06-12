#pragma once

#include "header.h"
#include "IMG.h"
#include "Block.h"
#include "Theme.h"
#include "MapLevel.h"
#include "Player.h"
#include "PlayerFireBall.h"
#include "Vector2.h"
#include "LevelText.h"
#include "Goombas.h"
#include "Koppa.h"
#include "Beetle.h"
#include "Mushroom.h"
#include "Flag.h"
#include "Toad.h"
#include "Bowser.h"
#include "Plant.h"
#include "Hammer.h"
#include "HammerBro.h"
#include "Star.h"
#include "Cheep.h"
#include "CheepSpawner.h"
#include "Squid.h"
#include "Flower.h"
#include "Lakito.h"
#include "Spikey.h"
#include "FireBall.h"
#include "Fire.h"
#include "Pipe.h"
#include "Spring.h"
#include "BulletBill.h"
#include "BulletBillSpawner.h"
#include "Vine.h"
#include "UpFire.h"
#include "Platform.h"
#include "Event.h"
#include "Coin.h"
#include "Points.h"
#include "BlockDebris.h"
#include "Bubble.h"
#include <ea_data_structures/Pointers/OwningPointer.h>
#include <ea_data_structures/Structures/OwnedVector.h>
#include <vector>

class Map
{
private:
    int getListID(int nXPos);

    // ----- Add a minion to the spawn list covering x (map pixels)
    void addMinion(int x, Minion* m);

    int getNumOfMinions(); // ----- Ilosc minionow w grze.

    // ---------- Methods ----------

    int getStartBlock();
    int getEndBlock();

    // ----- Load -----
    void loadGameData(Renderer& renderer);

    void createMap();

    void checkSpawnPoint();
    int getNumOfSpawnPoints();
    int getSpawnPointXPos(int id);
    int getSpawnPointYPos(int id);

    void loadLVL_1_1();
    void loadLVL_1_2();
    void loadLVL_1_3();
    void loadLVL_1_4();
    void loadLVL_2_1();
    void loadLVL_2_2();
    void loadLVL_2_3();
    void loadLVL_2_4();
    void loadLVL_3_1();
    void loadLVL_3_2();
    void loadLVL_3_3();
    void loadLVL_3_4();
    void loadLVL_4_1();
    void loadLVL_4_2();
    void loadLVL_4_3();
    void loadLVL_4_4();
    void loadLVL_5_1();
    void loadLVL_5_2();
    void loadLVL_5_3();
    void loadLVL_5_4();
    void loadLVL_6_1();
    void loadLVL_6_2();
    void loadLVL_6_3();
    void loadLVL_6_4();
    void loadLVL_7_1();
    void loadLVL_7_2();
    void loadLVL_7_3();
    void loadLVL_7_4();
    void loadLVL_8_1();
    void loadLVL_8_2();
    void loadLVL_8_3();
    void loadLVL_8_4();

    void loadMinionsLVL_1_1();
    void loadMinionsLVL_1_2();
    void loadMinionsLVL_1_3();
    void loadMinionsLVL_1_4();
    void loadMinionsLVL_2_1();
    void loadMinionsLVL_2_2();
    void loadMinionsLVL_2_3();
    void loadMinionsLVL_2_4();
    void loadMinionsLVL_3_1();
    void loadMinionsLVL_3_2();
    void loadMinionsLVL_3_3();
    void loadMinionsLVL_3_4();
    void loadMinionsLVL_4_1();
    void loadMinionsLVL_4_2();
    void loadMinionsLVL_4_3();
    void loadMinionsLVL_4_4();
    void loadMinionsLVL_5_1();
    void loadMinionsLVL_5_2();
    void loadMinionsLVL_5_3();
    void loadMinionsLVL_5_4();
    void loadMinionsLVL_6_1();
    void loadMinionsLVL_6_2();
    void loadMinionsLVL_6_3();
    void loadMinionsLVL_6_4();
    void loadMinionsLVL_7_1();
    void loadMinionsLVL_7_2();
    void loadMinionsLVL_7_3();
    void loadMinionsLVL_7_4();
    void loadMinionsLVL_8_1();
    void loadMinionsLVL_8_2();
    void loadMinionsLVL_8_3();
    void loadMinionsLVL_8_4();

    void clearPipeEvents();
    void loadPipeEventsLVL_1_1();
    void loadPipeEventsLVL_1_2();
    void loadPipeEventsLVL_1_3();
    void loadPipeEventsLVL_2_1();
    void loadPipeEventsLVL_2_2();
    void loadPipeEventsLVL_3_1();
    void loadPipeEventsLVL_4_1();
    void loadPipeEventsLVL_4_2();
    void loadPipeEventsLVL_5_1();
    void loadPipeEventsLVL_5_2();
    void loadPipeEventsLVL_6_2();
    void loadPipeEventsLVL_7_1();
    void loadPipeEventsLVL_7_2();
    void loadPipeEventsLVL_8_1();
    void loadPipeEventsLVL_8_2();
    void loadPipeEventsLVL_8_4();

    void clearLevelText();

    void pipeUse();
    void endUse();
    void endBoss();
    void endBonus();

    void tpUse(int tpID);

    void spawnVine(int nX, int nY, int blockID);

    // ----- Spawn a block's power-up (mushroom, or flower for big Mario)
    void spawnPowerUp(int nX, int nY);
    // ----- Pop a coin out of a used block and credit the player
    void spawnBlockCoin(int nX, int nY);

    void clearMap();
    void clearMinions();

public:
    Map() = default;
    Map(Renderer& renderer);

    void update();

    void updatePlayer();
    void updateMinions();
    void updateMinionsCollisions();
    void resolveMinionCollisionPair(Minion* a, Minion* b);
    void updateBlocks();
    void updateMinionBlocks();

    void draw(Renderer& renderer);
    void drawMap(Renderer& renderer);
    void drawMinions(Renderer& renderer);
    void drawGameLayout(Renderer& renderer);
    void drawLines(Renderer& renderer);

    void moveMap(int x, int y);
    void setSpawnPoint();

    // ----- Which of the player's corners drove the block collision
    enum class BlockHitSide
    {
        Top = 0,    // top corners: head-bump from below
        Bottom = 1, // bottom corners
        Center = 2, // center corners
    };

    bool blockUse(int nX, int nY, int blockID, BlockHitSide POS);
    // ----- blockUse with the cell's own block ID
    bool blockUse(Vector2 t, BlockHitSide POS);

    void addPoints(Vector2 posToUse, std::string text, int w, int h);
    void addGoombas(PointF posToUse, bool moveDirection, int theme = Theme::Inherit);
    void addKoppa(PointF posToUse, int minionState, bool moveDirection, int theme = Theme::Inherit);
    void addBeetle(PointF posToUse, bool moveDirection);
    void addPlant(PointF posToUse, int theme = Theme::Inherit);
    void addToad(PointF posToUse, bool peach);
    void addSquid(PointF posToUse);
    void addCheep(PointF posToUse,
                  int minionType,
                  int moveSpeed,
                  bool moveDirection = false);
    void addCheepSpawner(int X, int XEnd);
    void addHammerBro(PointF posToUse);
    void addHammer(PointF posToUse, bool moveDirection);
    void addLakito(PointF posToUse, int maxXPos);
    void addSpikey(PointF posToUse);

    void addPlayerFireBall(PointF posToUse, bool moveDirection);

    void addUpFire(int X, int yEnd);
    void addSpring(PointF posToUse);

    void addBowser(PointF posToUse, bool spawnHammer = false);

    void addFire(PointF posToUse, int toYPos);
    void addFireBall(PointF posToUse, int width, int sliceID, bool LEFT);

    void addVine(PointF posToUse, int minionState, int blockID);

    void addText(Vector2 posToUse, std::string text);

    void addBubble(Vector2 posToUse);
    void addBulletBillSpawner(PointF posToUse, int minionState);
    void addBulletBill(PointF posToUse, bool moveDirection, int minionState);

    void lockMinions();
    void clearPlatforms();
    void clearBubbles();

    // ********** COLLISION
    Vector2 getBlockID(int nX, int nY);
    int getBlockIDX(int nX);
    int getBlockIDY(int nY);

    // ----- LEFT
    bool checkCollisionLB(int nX, int nY, int nHitBoxY, bool checkVisible);
    bool checkCollisionLT(int nX, int nY, bool checkVisible);
    // ----- RIGHT
    bool checkCollisionRB(
        int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible);
    bool checkCollisionRT(int nX, int nY, int nHitBoxX, bool checkVisible);

    // ----- Both bottom corners of a hitbox at (nX, nY), inset 2px horizontally
    bool checkCollisionBottom(
        int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible);
    // ----- Both top corners of a hitbox at (nX, nY), inset 2px horizontally
    bool checkCollisionTop(int nX, int nY, int nHitBoxX, bool checkVisible);
    // ----- Both corners of one side wall at x = nX, inset 2px vertically
    bool checkCollisionLeftWall(int nX, int nY, int nHitBoxY, bool checkVisible);
    bool checkCollisionRightWall(
        int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible);

    int checkCollisionWithPlatform(int nX, int nY, int hitBoxX, int hitBoxY);

    bool checkCollision(Vector2 nV, bool checkVisible);

    void checkCollisionOnTopOfTheBlock(int nX, int nY);
    // ********** COLLISION

    void playerDeath(bool animation, bool instantDeath);

    // ----- LOAD
    void resetGameData();
    void loadLVL();
    Color getBackgroundColor();
    std::string getLevelName();

    void startLevelAnimation();

    void structBush(int X, int Y, int sze);
    void structGrass(int X, int Y, int size);
    void structCloud(int X, int Y, int size);
    void structGND(int X, int Y, int width, int height);
    void structGND2(int X, int Y, int size, bool dir); // true = LEFT, false = RIGHT
    void structGND2(int X, int Y, int width, int height);
    void structUW1(int X, int Y, int width, int height);

    void structBonus(int X, int Y, int width);
    void structBonusEnd(int X);

    void structPipe(int X, int Y, int height);
    void structPipeVertical(int X, int Y, int height);
    void structPipeHorizontal(int X, int Y, int width);

    void structCoins(int X, int Y, int width, int height);

    void structBrick(int X, int Y, int width, int height);
    void struckBlockQ(int X, int Y, int width);
    void struckBlockQ2(int X, int Y, int width);

    void structEnd(int X, int Y, int height);

    void structCastleSmall(int X, int Y);
    void structCastleBig(int X, int Y);
    void structCastleWall(int X, int Y, int width, int height);

    void structT(int X, int Y, int width, int height);
    void structTMush(int X, int Y, int width, int height);

    void structWater(int X, int Y, int width, int height);
    void structLava(int X, int Y, int width, int height);
    void structBridge(int X, int Y, int width);

    void structTree(int X, int Y, int heigth, bool BIG);
    void structFence(int X, int Y, int width);
    void structBridge2(int X, int Y, int width);

    void structSeeSaw(int X, int Y, int width);
    void structPlatformLine(int X);

    void structBulletBill(int X, int Y, int hieght);

    void setBlockID(int X, int Y, int blockID);

    // ----- get & set -----

    // ----- Player's horizontal center in map (world) coordinates
    float getPlayerCenterX();

    PointF getPos() const { return pos; }
    void setPos(PointF posToUse) { pos = posToUse; }

    int getLevelType();
    void setLevelType(int levelTypeToUse);

    // ----- Picks a block ID for an explicit theme
    static int themedBlockID(int theme, int overworldID, int otherID);
    static int themedBlockID(int theme,
                             int overworldID,
                             int undergroundID,
                             int otherID);

    // ----- Picks a block ID based on the current level theme
    int getThemedBlockID(int overworldID, int otherID);
    int getThemedBlockID(int overworldID, int undergroundID, int otherID);

    int getCurrentLevelID();
    void setCurrentLevelID(int currentLevelIDToUse);

    bool getUnderWater();
    void setUnderWater(bool underWaterToUse);

    int getMapTime();
    void setMapTime(int mapTimeToUse);

    bool getDrawLines();
    void setDrawLines(bool drawLinesToUse);

    void setSpawnPointID(int spawnPointIDToUse);

    int getMapWidth();

    Block* getBlock(int id);
    Block* getMinionBlock(int id);
    MapLevel* getMapBlock(int x, int y);

    // ----- Block definition of the map cell at (x, y)
    Block* getBlockAt(int x, int y);

    Player& getPlayer();
    Platform* getPlatform(int id);

    Flag* getFlag();

    bool getMoveMap();
    void setMoveMap(bool moveMapToUse);

    Event& getEvent();
    bool getInEvent();
    void setInEvent(bool inEventToUse);

private:
    PointF pos;

    EA::OwnedVector<Block> block;
    int blockSize; // Size of block

    EA::OwnedVector<Block> minionBlocks;
    int minionSize; // Size of block

    EA::Vector<EA::OwnedVector<MapLevel>> map;
    int mapWidth = 0, mapHeight = 0;

    EA::OwnedVector<BlockDebris> blockDebris;

    EA::OwnedVector<Platform> platform;

    EA::OwnedVector<LevelText> levelText;

    EA::OwnedVector<Bubble> bubble;

    int currentLevelID = 0;
    int levelType = 0; // 0, 1, 2;
    bool underWater;

    int spawnPointID = 0;

    bool shouldMoveMap = true;

    int frameID = 0;
    int mapTime;

    bool inEvent = false;
    EA::OwningPointer<Event> event;

    // ----- PLAYER -----
    EA::OwningPointer<Player> player;

    // ----- MINIONS -----
    EA::Vector<EA::OwnedVector<Minion>> minion;
    int minionListSize;
    // ----- MINIONS -----

    // ----- POINTS & COIN -----

    EA::OwnedVector<Coin> coin;
    EA::OwnedVector<Points> points;

    // ----- POINTS & COIN -----

    // ----- PIPEEVENTS -----

    EA::OwnedVector<Pipe> pipe;

    // ----- ENDEVENTS

    EA::OwningPointer<Flag> flag;

    bool shouldDrawLines = false;

    bool tp = false; // -- TP LOOP
};
