#include "Map.h"
#include "CFG.h"
#include "Renderer.h"
#include "math.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

Map::Map(Renderer& renderer)
{
    player = new Player(renderer, 84, 368);

    Game::getText().setFont(renderer, "font");

    event = new Event();

    srand((unsigned) time(NULL));

    loadGameData(renderer);
    loadLVL();
}

void Map::update()
{
    auto& music = Game::getMusic();
    updateBlocks();

    if (!player->getInLevelAnimation())
    {
        updateMinionBlocks();

        updateMinions();

        if (!inEvent)
        {
            updatePlayer();

            ++frameID;
            if (frameID > 32)
            {
                frameID = 0;
                if (mapTime > 0)
                {
                    --mapTime;
                    if (mapTime == 90)
                    {
                        music.stopMusic();
                        music.playChunk(Music::eChunk::cLOWTIME);
                    }
                    else if (mapTime == 86)
                    {
                        music.changeMusic(true, true);
                    }

                    if (mapTime <= 0)
                    {
                        playerDeath(true, true);
                    }
                }
            }
        }
        else
        {
            event->animation();
        }

        for (auto& p: platform)
        {
            p->update();
        }
    }
    else
    {
        player->powerUPAnimation();
    }

    for (int i = 0; i < blockDebris.size(); i++)
    {
        if (blockDebris[i]->getDebrisState() != BlockDebris::DebrisState::Delete)
        {
            blockDebris[i]->update();
        }
        else
        {
            blockDebris.removeAt(i);
        }
    }

    for (int i = 0; i < points.size(); i++)
    {
        if (!points[i]->getDelete())
        {
            points[i]->update();
        }
        else
        {
            points.removeAt(i);
        }
    }

    for (int i = 0; i < coin.size(); i++)
    {
        if (!coin[i]->getDelete())
        {
            coin[i]->update();
        }
        else
        {
            points.add(
                new Points({coin[i]->getPos().x, coin[i]->getPos().y}, "200"));
            coin.removeAt(i);
        }
    }
}

void Map::updatePlayer()
{
    player->update();
    checkSpawnPoint();
}

void Map::updateMinions()
{
    for (int i = 0; i < minionListSize; i++)
    {
        for (int j = 0, jSize = minion[i].size(); j < jSize; j++)
        {
            if (minion[i][j]->updateMinion())
            {
                minion[i][j]->update();
            }
        }
    }

    // ----- UPDATE MINION LIST ID
    for (int i = 0; i < minionListSize; i++)
    {
        for (int j = 0, jSize = minion[i].size(); j < jSize; j++)
        {
            if (minion[i][j]->minionSpawned)
            {
                if (minion[i][j]->minionState == -1)
                {
                    minion[i].removeAt(j);
                    jSize = minion[i].size();
                    continue;
                }

                if (floor(minion[i][j]->pos.x / 160) != (float)i)
                {
                    minion[(int) floor((int) minion[i][j]->pos.x / 160)].add(
                        std::move(minion[i][j]));
                    minion[i].removeAt(j);
                    jSize = minion[i].size();
                }
            }
        }
    }

    for (int i = 0; i < bubble.size(); i++)
    {
        bubble[i]->update();

        if (bubble[i]->getDestroy())
        {
            bubble.removeAt(i);
        }
    }
}

void Map::resolveMinionCollisionPair(Minion* a, Minion* b)
{
    Rect aBox = a->getHitBox();
    Rect bBox = b->getHitBox();
    const Rect& leftBox = aBox.x < bBox.x ? aBox : bBox;
    const Rect& rightBox = aBox.x < bBox.x ? bBox : aBox;

    if (!rightBox.containsX(leftBox.right()) || !aBox.overlapsY(bBox))
    {
        return;
    }

    if (a->killOtherUnits && a->moveSpeed > 0 && b->minionSpawned)
    {
        b->setMinionState(-2);
        a->collisionWithAnotherUnit();
    }

    if (b->killOtherUnits && b->moveSpeed > 0 && a->minionSpawned)
    {
        a->setMinionState(-2);
        b->collisionWithAnotherUnit();
    }

    if (abs(bBox.bottom() - aBox.top()) <= 4)
    {
        b->onAnotherMinion = true;
    }
    else if (abs(aBox.bottom() - bBox.top()) <= 4)
    {
        a->onAnotherMinion = true;
    }
    else
    {
        a->collisionEffect();
        b->collisionEffect();
    }
}

void Map::updateMinionsCollisions()
{
    // ----- COLLISIONS
    for (int i = 0; i < minionListSize; i++)
    {
        for (int j = 0; j < minion[i].size(); j++)
        {
            if (!minion[i][j]->collisionOnlyWithPlayer && minion[i][j]->deadTime < 0)
            {
                // ----- WITH MINIONS IN SAME LIST
                for (int k = j + 1; k < minion[i].size(); k++)
                {
                    if (!minion[i][k]->collisionOnlyWithPlayer
                        && minion[i][k]->deadTime < 0)
                    {
                        resolveMinionCollisionPair(minion[i][j], minion[i][k]);
                    }
                }

                // ----- WITH MINIONS IN OTHER LIST
                if (i + 1 < minionListSize)
                {
                    for (int k = 0; k < minion[i + 1].size(); k++)
                    {
                        if (!minion[i + 1][k]->collisionOnlyWithPlayer
                            && minion[i + 1][k]->deadTime < 0)
                        {
                            resolveMinionCollisionPair(minion[i][j],
                                                       minion[i + 1][k]);
                        }
                    }
                }
            }
        }
    }

    if (!inEvent && !player->getInLevelAnimation())
    {
        // ----- COLLISION WITH PLAYER
        int playerListID = getListID((int) (player->getPos().x - (float)(int) pos.x));

        for (int i = playerListID - (playerListID > 0 ? 1 : 0), size = i + 2;
             i < size;
             i++)
        {
            for (int j = 0, jSize = minion[i].size(); j < jSize; j++)
            {
                if (minion[i][j]->deadTime < 0)
                {
                    // ----- Recomputed per minion: collisionWithPlayer can
                    // move the player
                    Rect playerBox = player->getHitBox().translated(-(int) pos.x, 0);
                    Rect minionBox = minion[i][j]->getHitBox();

                    if (minionBox.containsX(playerBox.left())
                        || minionBox.containsX(playerBox.right()))
                    {
                        if (playerBox.bottom() >= minionBox.top() - 2
                            && playerBox.bottom() <= minionBox.top() + Grid::HalfTile)
                        {
                            minion[i][j]->collisionWithPlayer(true);
                        }
                        else if (minionBox.containsY(playerBox.bottom())
                                 || minionBox.containsY(playerBox.top()))
                        {
                            minion[i][j]->collisionWithPlayer(false);
                        }
                    }
                }
            }
        }
    }
}

void Map::updateBlocks()
{
    static const int animatedBlocks[] = {2, 8, 29, 55, 57, 70, 71, 72, 73, 82};

    for (int id: animatedBlocks)
    {
        block[id]->getSprite()->update();
    }
}

void Map::updateMinionBlocks()
{
    static const int animatedMinionBlocks[] = {
        0,  4,  6,  7,  8,  10, 12, 14, 15, 17, 18, 19, 20, 21, 22, 23,
        24, 30, 31, 43, 44, 45, 46, 47, 48, 51, 52, 53, 55, 57, 62};

    for (int id: animatedMinionBlocks)
    {
        minionBlocks[id]->getSprite()->update();
    }
}

void Map::draw(Renderer& renderer)
{
    drawMap(renderer);

    for (auto& p: platform)
    {
        p->draw(renderer);
    }

    drawMinions(renderer);

    for (auto& p: points)
    {
        p->draw(renderer);
    }

    for (auto& c: coin)
    {
        c->draw(renderer);
    }

    for (auto& d: blockDebris)
    {
        d->draw(renderer);
    }

    for (auto& t: levelText)
    {
        Game::getText().draw(
            renderer, t->getText(), t->getPos().x + (int) pos.x, t->getPos().y);
    }

    for (auto& b: bubble)
    {
        b->draw(renderer, block[b->getBlockID()]->getSprite()->getTexture());
    }

    player->draw(renderer);

    if (inEvent)
    {
        event->draw(renderer);
    }

    drawGameLayout(renderer);
}

void Map::drawMap(Renderer& renderer)
{
    if (flag != NULL)
    {
        flag->drawCastleFlag(renderer, block[51]->getSprite()->getTexture());
    }

    for (int i = getStartBlock(), end = getEndBlock(); i < end && i < mapWidth; i++)
    {
        for (int j = mapHeight - 1; j >= 0; j--)
        {
            if (map[i][j]->getBlockID() != 0)
            {
                block[map[i][j]->getBlockID()]->draw(renderer,
                                                     Grid::TileSize * i + (int) pos.x,
                                                     Game::getGameState().gameHeight
                                                         - Grid::TileSize * j - Grid::HalfTile
                                                         - map[i][j]->updateYPos());
            }
        }
    }

    if (flag != NULL)
    {
        flag->draw(renderer, block[flag->blockID]->getSprite()->getTexture());
    }
}

void Map::drawMinions(Renderer& renderer)
{
    for (int i = 0; i < minionListSize; i++)
    {
        for (int j = 0, jSize = minion[i].size(); j < jSize; j++)
        {
            minion[i][j]->draw(renderer,
                               minionBlocks[minion[i][j]->getBloockID()]
                                   ->getSprite()
                                   ->getTexture());
        }
    }
}

void Map::drawGameLayout(Renderer& renderer)
{
    auto& menu = Game::getMM();
    auto& text = Game::getText();
    text.draw(renderer, "MARIO", 54, 16);

    if (player->getScore() < 100)
    {
        text.draw(renderer, "00000" + std::to_string(player->getScore()), 54, 32);
    }
    else if (player->getScore() < 1000)
    {
        text.draw(renderer, "000" + std::to_string(player->getScore()), 54, 32);
    }
    else if (player->getScore() < 10000)
    {
        text.draw(renderer, "00" + std::to_string(player->getScore()), 54, 32);
    }
    else if (player->getScore() < 100000)
    {
        text.draw(renderer, "0" + std::to_string(player->getScore()), 54, 32);
    }
    else
    {
        text.draw(renderer, std::to_string(player->getScore()), 54, 32);
    }

    text.draw(renderer, "WORLD", 462, 16);
    text.draw(renderer, getLevelName(), 480, 32);

    if (levelType != 1)
    {
        block[2]->draw(renderer, 268, 32);
    }
    else
    {
        block[57]->draw(renderer, 268, 32);
    }
    text.draw(renderer, "y", 286, 32);
    text.draw(renderer,
              (player->getCoins() < 10 ? "0" : "")
                  + std::to_string(player->getCoins()),
              302,
              32);

    text.draw(renderer, "TIME", 672, 16);
    if (menu.getViewID() == MenuManager::gameState::eGame)
    {
        if (mapTime > 100)
        {
            text.draw(renderer, std::to_string(mapTime), 680, 32);
        }
        else if (mapTime > 10)
        {
            text.draw(renderer, "0" + std::to_string(mapTime), 680, 32);
        }
        else
        {
            text.draw(renderer, "00" + std::to_string(mapTime), 680, 32);
        }
    }
}

void Map::drawLines(Renderer& renderer)
{
    auto& state = Game::getGameState();
    const auto lineColor = Color {255, 255, 255, 128};

    for (int i = 0; i < state.gameWidth / Grid::TileSize + 1; i++)
    {
        renderer.drawLineV(Grid::TileSize * i - (-(int) pos.x) % Grid::TileSize,
                           0,
                           Game::getGameState().gameHeight,
                           lineColor);
    }

    for (int i = 0; i < state.gameHeight / Grid::TileSize + 1; i++)
    {
        renderer.drawLineH(
            0, Grid::TileSize * i - Grid::HalfTile + (int) pos.y, Game::getGameState().gameWidth, lineColor);
    }

    for (int i = 0; i < state.gameWidth / Grid::TileSize + 1; i++)
    {
        for (int j = 0; j < Game::getGameState().gameHeight / Grid::TileSize; j++)
        {
            Game::getText().draw(
                renderer,
                std::to_string(i + (-((int) pos.x + (-(int) pos.x) % Grid::TileSize)) / Grid::TileSize),
                Grid::TileSize * i + Grid::HalfTile - (-(int) pos.x) % Grid::TileSize
                    - Game::getText().getTextWidth(
                          std::to_string(
                              i + (-((int) pos.x + (-(int) pos.x) % Grid::TileSize)) / Grid::TileSize),
                          8)
                          / 2,
                Game::getGameState().gameHeight - 9 - Grid::TileSize * j,
                8);
            Game::getText().draw(
                renderer,
                std::to_string(j),
                Grid::TileSize * i + Grid::HalfTile - (-(int) pos.x) % Grid::TileSize
                    - Game::getText().getTextWidth(std::to_string(j), 8) / 2 + 1,
                Game::getGameState().gameHeight - Grid::TileSize * j,
                8);
        }
    }
}

void Map::moveMap(int nX, int)
{
    if (pos.x + (float)nX > 0)
    {
        player->updateXPos((int) ((float)nX - pos.x));
        pos.x = 0;
    }
    else
    {
        pos.x += (float)nX;
    }
}

int Map::getStartBlock()
{
    return (int) (-pos.x - (float)((-(int) pos.x) % Grid::TileSize)) / Grid::TileSize;
}

int Map::getEndBlock()
{
    return (int) (-pos.x - (float)((-(int) pos.x) % Grid::TileSize) + (float)Game::getGameState().gameWidth) / Grid::TileSize
           + 2;
}

/* ---------------- COLLISION ---------------- */

Vector2 Map::getBlockID(int nX, int nY)
{
    auto& state = Game::getGameState();
    return Vector2((int) (nX < 0 ? 0 : nX) / Grid::TileSize,
                   (int) (nY > state.gameHeight - Grid::HalfTile
                              ? 0
                              : (state.gameHeight - Grid::HalfTile - nY + Grid::TileSize) / Grid::TileSize));
}

int Map::getBlockIDX(int nX)
{
    return (int) (nX < 0 ? 0 : nX) / Grid::TileSize;
}

int Map::getBlockIDY(int nY)
{
    auto& state = Game::getGameState();
    return (int) (nY > state.gameHeight - Grid::HalfTile
                      ? 0
                      : (state.gameHeight - Grid::HalfTile - nY + Grid::TileSize) / Grid::TileSize);
}

bool Map::checkCollisionLB(int nX, int nY, int nHitBoxY, bool checkVisible)
{
    return checkCollision(getBlockID(nX, nY + nHitBoxY), checkVisible);
}

bool Map::checkCollisionLT(int nX, int nY, bool checkVisible)
{
    return checkCollision(getBlockID(nX, nY), checkVisible);
}

bool Map::checkCollisionRB(
    int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible)
{
    return checkCollision(getBlockID(nX + nHitBoxX, nY + nHitBoxY), checkVisible);
}

bool Map::checkCollisionRT(int nX, int nY, int nHitBoxX, bool checkVisible)
{
    return checkCollision(getBlockID(nX + nHitBoxX, nY), checkVisible);
}

bool Map::checkCollisionBottom(
    int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible)
{
    return checkCollisionLB(nX + 2, nY, nHitBoxY, checkVisible)
           || checkCollisionRB(nX - 2, nY, nHitBoxX, nHitBoxY, checkVisible);
}

bool Map::checkCollisionTop(int nX, int nY, int nHitBoxX, bool checkVisible)
{
    return checkCollisionLT(nX + 2, nY, checkVisible)
           || checkCollisionRT(nX - 2, nY, nHitBoxX, checkVisible);
}

bool Map::checkCollisionLeftWall(int nX, int nY, int nHitBoxY, bool checkVisible)
{
    return checkCollisionLB(nX, nY - 2, nHitBoxY, checkVisible)
           || checkCollisionLT(nX, nY + 2, checkVisible);
}

bool Map::checkCollisionRightWall(
    int nX, int nY, int nHitBoxX, int nHitBoxY, bool checkVisible)
{
    return checkCollisionRB(nX, nY - 2, nHitBoxX, nHitBoxY, checkVisible)
           || checkCollisionRT(nX, nY + 2, nHitBoxX, checkVisible);
}

int Map::checkCollisionWithPlatform(int nX, int nY, int hitBoxX, int hitBoxY)
{
    Rect entityBox = Rect {nX, nY, hitBoxX, hitBoxY}.translated(-(int) pos.x, 0);

    for (int i = 0; i < platform.size(); i++)
    {
        Rect platformBox {(int) platform[i]->getPos().x,
                          (int) platform[i]->getPos().y,
                          platform[i]->getSize() * 16,
                          16};

        if (platformBox.overlapsX(entityBox)
            && platformBox.containsY(entityBox.bottom()))
        {
            return i;
        }
    }

    return -1;
}

bool Map::checkCollision(Vector2 nV, bool checkVisible)
{
    bool output =
        block[map[nV.x][nV.y]->getBlockID()]->getCollision()
        && (checkVisible ? block[map[nV.x][nV.y]->getBlockID()]->getVisible()
                         : true);
    return output;
}

void Map::checkCollisionOnTopOfTheBlock(int nX, int nY)
{
    auto& state = Game::getGameState();
    auto& music = Game::getMusic();
    switch (map[nX][nY + 1]->getBlockID())
    {
        case 29:
        case 71:
        case 72:
        case 73: // COIN
            map[nX][nY + 1]->setBlockID(0);
            coin.add(new Coin({nX * Grid::TileSize + 7, state.gameHeight - nY * Grid::TileSize - 48}));
            music.playChunk(Music::eChunk::cCOIN);
            player->setCoins(player->getCoins() + 1);
            return;
            break;
    }

    // ----- The region a minion's feet occupy while standing on the hit block
    Rect blockTopBox {nX * Grid::TileSize, state.gameHeight - 24 - nY * Grid::TileSize, 32, 40};

    for (int i = (nX - nX % 5) / 5, end = i + 3; i < end && i < minionListSize; i++)
    {
        for (auto& m: minion[i])
        {
            Rect minionBox = m->getHitBox();

            if (!m->collisionOnlyWithPlayer && m->getMinionState() >= 0
                && (blockTopBox.containsX(minionBox.left())
                    || blockTopBox.containsX(minionBox.right()))
                && blockTopBox.containsY(minionBox.bottom()))
            {
                m->moveDirection = !m->moveDirection;
                m->setMinionState(-2);
            }
        }
    }
}

/* ---------------- COLLISION ---------------- */
/* ----------------- MINIONS ----------------- */

int Map::getListID(int nX)
{
    return (int) (nX / 160);
}

void Map::addMinion(int x, Minion* m)
{
    minion[getListID(x)].add(m);
}

void Map::addPoints(Vector2 posToUse, std::string text, int w, int h)
{
    points.add(new Points(posToUse, text, w, h));
}

void Map::addGoombas(PointF posToUse, bool moveDirection)
{
    addMinion((int) posToUse.x,
              new Goombas(posToUse, getThemedBlockID(0, 8, 10), moveDirection));
}

void Map::addKoppa(PointF posToUse, int minionState, bool moveDirection)
{
    int tempBlock;

    switch (minionState)
    {
        case 0:
        case 3:
            tempBlock = getThemedBlockID(7, 14, 17);
            break;
        case 1:
            tempBlock = getThemedBlockID(4, 12, 15);
            break;
        case 2:
            tempBlock = getThemedBlockID(5, 13, 16);
            break;
    }

    addMinion((int) posToUse.x,
              new Koppa(posToUse, minionState, moveDirection, tempBlock));
}

void Map::addBeetle(PointF posToUse, bool moveDirection)
{
    addMinion((int) posToUse.x, new Beetle(posToUse, moveDirection));
}

void Map::addPlant(PointF posToUse)
{
    addMinion((int) posToUse.x, new Plant(posToUse, getThemedBlockID(18, 19)));
}

void Map::addToad(PointF posToUse, bool peach)
{
    addMinion((int) posToUse.x, new Toad(posToUse, peach));
}

void Map::addSquid(PointF posToUse)
{
    addMinion((int) posToUse.x, new Squid(posToUse));
}

void Map::addHammer(PointF posToUse, bool moveDirection)
{
    addMinion((int) posToUse.x, new Hammer(posToUse, moveDirection));
}

void Map::addHammerBro(PointF posToUse)
{
    addMinion((int) posToUse.x, new HammerBro(posToUse));
}

void Map::addFireBall(PointF posToUse, int width, int sliceID, bool DIR)
{
    for (int i = 0; i < width; i++)
    {
        addMinion(
            (int) posToUse.x,
            new FireBall({posToUse.x + 8, posToUse.y + 8}, 14 * i, sliceID, DIR));
    }
}

void Map::addSpikey(PointF posToUse)
{
    addMinion((int) posToUse.x, new Spikey(posToUse));
}

void Map::addPlayerFireBall(PointF posToUse, bool moveDirection)
{
    addMinion((int) posToUse.x, new PlayerFireBall(posToUse, moveDirection));
}

void Map::addBowser(PointF posToUse, bool spawnHammer)
{
    addMinion((int) posToUse.x, new Bowser(posToUse, spawnHammer));
}

void Map::addUpFire(int X, int yEnd)
{
    addMinion(X, new UpFire(X, yEnd));
}

void Map::addFire(PointF posToUse, int toYPos)
{
    addMinion((int) posToUse.x, new Fire(posToUse, toYPos));
}

void Map::addCheep(PointF posToUse,
                   int minionType,
                   int moveSpeed,
                   bool moveDirection)
{
    addMinion((int) posToUse.x,
              new Cheep(posToUse, minionType, moveSpeed, moveDirection));
}

void Map::addCheepSpawner(int X, int XEnd)
{
    addMinion(X, new CheepSpawner(X, XEnd));
}

void Map::addBubble(Vector2 posToUse)
{
    bubble.add(new Bubble(posToUse));
}

void Map::addLakito(PointF posToUse, int maxXPos)
{
    addMinion((int) posToUse.x, new Lakito(posToUse, maxXPos));
}

void Map::addVine(PointF posToUse, int minionState, int blockID)
{
    auto& music = Game::getMusic();
    addMinion((int) posToUse.x, new Vine(posToUse, minionState, blockID));
    if (minionState == 0)
    {
        music.playChunk(Music::eChunk::cVINE);
    }
}

void Map::addSpring(PointF posToUse)
{
    addMinion((int) posToUse.x, new Spring(posToUse));
}

void Map::addBulletBillSpawner(PointF posToUse, int minionState)
{
    addMinion(
        (int) (posToUse.x * Grid::TileSize),
        new BulletBillSpawner(
            {posToUse.x * Grid::TileSize, (float)Game::getGameState().gameHeight - posToUse.y * Grid::TileSize},
            minionState));
}

void Map::addBulletBill(PointF posToUse, bool moveDirection, int minionState)
{
    addMinion((int) posToUse.x,
              new BulletBill(posToUse, moveDirection, minionState));
}

void Map::lockMinions()
{
    for (auto& minionList: minion)
    {
        for (auto& m: minionList)
        {
            m->lockMinion();
        }
    }
}
void Map::addText(Vector2 posToUse, std::string text)
{
    levelText.add(new LevelText(posToUse, text));
}

int Map::getNumOfMinions()
{
    int output = 0;

    for (auto& minionList: minion)
    {
        output += minionList.size();
    }

    return output;
}

/* ----------------- MINIONS ----------------- */

/* ---------- LOAD GAME DATA ---------- */

void Map::loadGameData(Renderer& renderer)
{
    EA::Vector<std::string> sprite;
    EA::Vector<unsigned int> delay;

    // ----- 0 Transparent -----
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        0, new Sprite(renderer, sprite, delay, false), false, true, false, false));
    sprite.clear();
    delay.clear();
    // ----- 1 -----
    sprite.add("gnd_red_1");
    delay.add(0);
    block.add(new Block(
        1, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 2 -----
    sprite.add("coin_0");
    delay.add(300);
    sprite.add("coin_2");
    delay.add(30);
    sprite.add("coin_1");
    delay.add(130);
    sprite.add("coin_2");
    delay.add(140);
    block.add(new Block(
        2, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 3 -----
    sprite.add("bush_center_0");
    delay.add(0);
    block.add(new Block(
        3, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 4 -----
    sprite.add("bush_center_1");
    delay.add(0);
    block.add(new Block(
        4, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 5 -----
    sprite.add("bush_left");
    delay.add(0);
    block.add(new Block(
        5, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 6 -----
    sprite.add("bush_right");
    delay.add(0);
    block.add(new Block(
        6, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 7 -----
    sprite.add("bush_top");
    delay.add(0);
    block.add(new Block(
        7, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 8 -----
    sprite.add("blockq_0");
    delay.add(300);
    sprite.add("blockq_2");
    delay.add(30);
    sprite.add("blockq_1");
    delay.add(130);
    sprite.add("blockq_2");
    delay.add(140);
    block.add(new Block(
        8, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 9 -----
    sprite.add("blockq_used");
    delay.add(0);
    block.add(new Block(
        9, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 10 -----
    sprite.add("grass_left");
    delay.add(0);
    block.add(new Block(
        10, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 11 -----
    sprite.add("grass_center");
    delay.add(0);
    block.add(new Block(
        11, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 12 -----
    sprite.add("grass_right");
    delay.add(0);
    block.add(new Block(
        12, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 13 -----
    sprite.add("brickred");
    delay.add(0);
    block.add(new Block(
        13, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 14 -----
    sprite.add("cloud_left_bot");
    delay.add(0);
    block.add(new Block(
        14, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 15 -----
    sprite.add("cloud_left_top");
    delay.add(0);
    block.add(new Block(
        15, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 16 -----
    sprite.add("cloud_center_bot");
    delay.add(0);
    block.add(new Block(
        16, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 17 -----
    sprite.add("cloud_center_top");
    delay.add(0);
    block.add(new Block(
        17, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 18 -----
    sprite.add("cloud_right_bot");
    delay.add(0);
    block.add(new Block(
        18, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 19 -----
    sprite.add("cloud_right_top");
    delay.add(0);
    block.add(new Block(
        19, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 20 -----
    sprite.add("pipe_left_bot");
    delay.add(0);
    block.add(new Block(
        20, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 21 -----
    sprite.add("pipe_left_top");
    delay.add(0);
    block.add(new Block(
        21, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 22 -----
    sprite.add("pipe_right_bot");
    delay.add(0);
    block.add(new Block(
        22, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 23 -----
    sprite.add("pipe_right_top");
    delay.add(0);
    block.add(new Block(
        23, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 24 BlockQ2 -----
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        24, new Sprite(renderer, sprite, delay, false), true, false, true, false));
    sprite.clear();
    delay.clear();
    // ----- 25 -----
    sprite.add("gnd_red2");
    delay.add(0);
    block.add(new Block(
        25, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 26 -----
    sprite.add("gnd1");
    delay.add(0);
    block.add(new Block(
        26, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 27 -----
    sprite.add("gnd1_2");
    delay.add(0);
    block.add(new Block(
        27, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 28 -----
    sprite.add("brick1");
    delay.add(0);
    block.add(new Block(
        28, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 29 -----
    sprite.add("coin_use0");
    delay.add(300);
    sprite.add("coin_use2");
    delay.add(30);
    sprite.add("coin_use1");
    delay.add(130);
    sprite.add("coin_use2");
    delay.add(140);
    block.add(new Block(
        29, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 30 -----
    sprite.add("pipe1_left_bot");
    delay.add(0);
    block.add(new Block(
        30, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 31 -----
    sprite.add("pipe1_left_top");
    delay.add(0);
    block.add(new Block(
        31, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 32 -----
    sprite.add("pipe1_right_bot");
    delay.add(0);
    block.add(new Block(
        32, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 33 -----
    sprite.add("pipe1_right_top");
    delay.add(0);
    block.add(new Block(
        33, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 34 -----
    sprite.add("pipe1_hor_bot_right");
    delay.add(0);
    block.add(new Block(
        34, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 35 -----
    sprite.add("pipe1_hor_top_center");
    delay.add(0);
    block.add(new Block(
        35, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 36 -----
    sprite.add("pipe1_hor_top_left");
    delay.add(0);
    block.add(new Block(
        36, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 37 -----
    sprite.add("pipe1_hor_bot_center");
    delay.add(0);
    block.add(new Block(
        37, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 38 -----
    sprite.add("pipe1_hor_bot_left");
    delay.add(0);
    block.add(new Block(
        38, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 39 -----
    sprite.add("pipe1_hor_top_right");
    delay.add(0);
    block.add(new Block(
        39, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 40 -----
    sprite.add("end0_l");
    delay.add(0);
    block.add(new Block(
        40, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 41 -----
    sprite.add("end0_dot");
    delay.add(0);
    block.add(new Block(
        41, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 42 -----
    sprite.add("end0_flag");
    delay.add(0);
    block.add(new Block(
        42, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 43 -----
    sprite.add("castle0_brick");
    delay.add(0);
    block.add(new Block(
        43, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 44 -----
    sprite.add("castle0_top0");
    delay.add(0);
    block.add(new Block(
        44, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 45 -----
    sprite.add("castle0_top1");
    delay.add(0);
    block.add(new Block(
        45, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 46 -----
    sprite.add("castle0_center_center_top");
    delay.add(0);
    block.add(new Block(
        46, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 47 -----
    sprite.add("castle0_center_center");
    delay.add(0);
    block.add(new Block(
        47, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 48 -----
    sprite.add("castle0_center_left");
    delay.add(0);
    block.add(new Block(
        48, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 49 -----
    sprite.add("castle0_center_right");
    delay.add(0);
    block.add(new Block(
        49, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 50 -----
    sprite.add("coin_an0");
    delay.add(0);
    sprite.add("coin_an1");
    delay.add(0);
    sprite.add("coin_an2");
    delay.add(0);
    sprite.add("coin_an3");
    delay.add(0);
    block.add(new Block(
        50, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 51 -----
    sprite.add("castle_flag");
    delay.add(0);
    block.add(new Block(
        51, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 52 -----
    sprite.add("firework0");
    delay.add(0);
    block.add(new Block(
        52, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 53 -----
    sprite.add("firework1");
    delay.add(0);
    block.add(new Block(
        53, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 54 -----
    sprite.add("firework2");
    delay.add(0);
    block.add(new Block(
        54, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 55 -----
    sprite.add("blockq1_0");
    delay.add(300);
    sprite.add("blockq1_2");
    delay.add(30);
    sprite.add("blockq1_1");
    delay.add(130);
    sprite.add("blockq1_2");
    delay.add(140);
    block.add(new Block(
        55, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 56 -----
    sprite.add("blockq1_used");
    delay.add(0);
    block.add(new Block(
        56, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 57 -----
    sprite.add("coin1_0");
    delay.add(300);
    sprite.add("coin1_2");
    delay.add(30);
    sprite.add("coin1_1");
    delay.add(130);
    sprite.add("coin1_2");
    delay.add(140);
    block.add(new Block(
        57, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 58 -----
    sprite.add("pipe_hor_bot_right");
    delay.add(0);
    block.add(new Block(
        58, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 59 -----
    sprite.add("pipe_hor_top_center");
    delay.add(0);
    block.add(new Block(
        59, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 60 -----
    sprite.add("pipe_hor_top_left");
    delay.add(0);
    block.add(new Block(
        60, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 61 -----
    sprite.add("pipe_hor_bot_center");
    delay.add(0);
    block.add(new Block(
        61, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 62 -----
    sprite.add("pipe_hor_bot_left");
    delay.add(0);
    block.add(new Block(
        62, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 63 -----
    sprite.add("pipe_hor_top_right");
    delay.add(0);
    block.add(new Block(
        63, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 64 -----
    sprite.add("block_debris0");
    delay.add(0);
    block.add(new Block(
        64, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 65 -----
    sprite.add("block_debris1");
    delay.add(0);
    block.add(new Block(
        65, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 66 -----
    sprite.add("block_debris2");
    delay.add(0);
    block.add(new Block(
        66, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 67 -----
    sprite.add("t_left");
    delay.add(0);
    block.add(new Block(
        67, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 68 -----
    sprite.add("t_center");
    delay.add(0);
    block.add(new Block(
        68, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 69 -----
    sprite.add("t_right");
    delay.add(0);
    block.add(new Block(
        69, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 70 -----
    sprite.add("t_bot");
    delay.add(0);
    block.add(new Block(
        70, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 71 -----
    sprite.add("coin_use00");
    delay.add(300);
    sprite.add("coin_use02");
    delay.add(30);
    sprite.add("coin_use01");
    delay.add(130);
    sprite.add("coin_use02");
    delay.add(140);
    block.add(new Block(
        71, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 72 -----
    sprite.add("coin_use20");
    delay.add(300);
    sprite.add("coin_use22");
    delay.add(30);
    sprite.add("coin_use21");
    delay.add(130);
    sprite.add("coin_use22");
    delay.add(140);
    block.add(new Block(
        72, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 73 -----
    sprite.add("coin_use30");
    delay.add(300);
    sprite.add("coin_use32");
    delay.add(30);
    sprite.add("coin_use31");
    delay.add(130);
    sprite.add("coin_use32");
    delay.add(140);
    block.add(new Block(
        73, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 74 -----
    sprite.add("platform");
    delay.add(0);
    block.add(new Block(
        74, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 75 -----
    sprite.add("gnd_4");
    delay.add(0);
    block.add(new Block(
        75, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 76 -----
    sprite.add("bridge_0");
    delay.add(0);
    block.add(new Block(
        76, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 77 -----
    sprite.add("lava_0");
    delay.add(0);
    block.add(new Block(
        77, new Sprite(renderer, sprite, delay, false), false, true, false, true));
    sprite.clear();
    delay.clear();
    // ----- 78 -----
    sprite.add("lava_1");
    delay.add(0);
    block.add(new Block(
        78, new Sprite(renderer, sprite, delay, false), false, true, false, true));
    sprite.clear();
    delay.clear();
    // ----- 79 -----
    sprite.add("bridge_1");
    delay.add(0);
    block.add(new Block(
        78, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 80 -----
    sprite.add("blockq2_used");
    delay.add(0);
    block.add(new Block(
        80, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 81 -----
    sprite.add("brick2");
    delay.add(0);
    block.add(new Block(
        81, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 82 -----
    sprite.add("axe_0");
    delay.add(225);
    sprite.add("axe_1");
    delay.add(225);
    sprite.add("axe_2");
    delay.add(200);
    block.add(new Block(
        82, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 83 ----- END BRIDGE
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        83, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 84 -----
    sprite.add("tree_1");
    delay.add(0);
    block.add(new Block(
        84, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 85 -----
    sprite.add("tree_2");
    delay.add(0);
    block.add(new Block(
        85, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 86 -----
    sprite.add("tree_3");
    delay.add(0);
    block.add(new Block(
        86, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 87 -----
    sprite.add("tree1_1");
    delay.add(0);
    block.add(new Block(
        87, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 88 -----
    sprite.add("tree1_2");
    delay.add(0);
    block.add(new Block(
        88, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 89 -----
    sprite.add("tree1_3");
    delay.add(0);
    block.add(new Block(
        89, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 90 -----
    sprite.add("fence");
    delay.add(0);
    block.add(new Block(
        90, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 91 -----
    sprite.add("tree_0");
    delay.add(0);
    block.add(new Block(
        91, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 92 -----
    sprite.add("uw_0");
    delay.add(0);
    block.add(new Block(
        92, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 93 -----
    sprite.add("uw_1");
    delay.add(0);
    block.add(new Block(
        93, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 94 -----
    sprite.add("water_0");
    delay.add(0);
    block.add(new Block(
        94, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 95 -----
    sprite.add("water_1");
    delay.add(0);
    block.add(new Block(
        95, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 96 -----
    sprite.add("bubble");
    delay.add(0);
    block.add(new Block(
        96, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 97 -----
    sprite.add("pipe2_left_bot");
    delay.add(0);
    block.add(new Block(
        97, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 98 -----
    sprite.add("pipe2_left_top");
    delay.add(0);
    block.add(new Block(
        98, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 99 -----
    sprite.add("pipe2_right_bot");
    delay.add(0);
    block.add(new Block(
        99, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 100 -----
    sprite.add("pipe2_right_top");
    delay.add(0);
    block.add(new Block(
        100, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 101 -----
    sprite.add("pipe2_hor_bot_right");
    delay.add(0);
    block.add(new Block(
        101, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 102 -----
    sprite.add("pipe2_hor_top_center");
    delay.add(0);
    block.add(new Block(
        102, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 103 -----
    sprite.add("pipe2_hor_top_left");
    delay.add(0);
    block.add(new Block(
        103, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 104 -----
    sprite.add("pipe2_hor_bot_center");
    delay.add(0);
    block.add(new Block(
        104, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 105 -----
    sprite.add("pipe2_hor_bot_left");
    delay.add(0);
    block.add(new Block(
        105, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 106 -----
    sprite.add("pipe2_hor_top_right");
    delay.add(0);
    block.add(new Block(
        106, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 107 -----
    sprite.add("bridge2");
    delay.add(0);
    block.add(new Block(
        107, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 108 -----
    sprite.add("bridge3");
    delay.add(0);
    block.add(new Block(
        108, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 109 -----
    sprite.add("platform1");
    delay.add(0);
    block.add(new Block(
        109, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 110 -----
    sprite.add("water_2");
    delay.add(0);
    block.add(new Block(
        110, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 111 -----
    sprite.add("water_3");
    delay.add(0);
    block.add(new Block(
        111, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 112 -----
    sprite.add("pipe3_left_bot");
    delay.add(0);
    block.add(new Block(
        112, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 113 -----
    sprite.add("pipe3_left_top");
    delay.add(0);
    block.add(new Block(
        113, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 114 -----
    sprite.add("pipe3_right_bot");
    delay.add(0);
    block.add(new Block(
        114, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 115 -----
    sprite.add("pipe3_right_top");
    delay.add(0);
    block.add(new Block(
        115, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 116 -----
    sprite.add("pipe3_hor_bot_right");
    delay.add(0);
    block.add(new Block(
        116, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 117 -----
    sprite.add("pipe3_hor_top_center");
    delay.add(0);
    block.add(new Block(
        117, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 118 -----
    sprite.add("pipe3_hor_top_left");
    delay.add(0);
    block.add(new Block(
        118, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 119 -----
    sprite.add("pipe3_hor_bot_center");
    delay.add(0);
    block.add(new Block(
        119, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 120 -----
    sprite.add("pipe3_hor_bot_left");
    delay.add(0);
    block.add(new Block(
        120, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 121 -----
    sprite.add("pipe3_hor_top_right");
    delay.add(0);
    block.add(new Block(
        121, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 122 -----
    sprite.add("bridge4");
    delay.add(0);
    block.add(new Block(
        122, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 123 -----
    sprite.add("end1_l");
    delay.add(0);
    block.add(new Block(
        123, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 124 -----
    sprite.add("end1_dot");
    delay.add(0);
    block.add(new Block(
        124, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 125 -----
    sprite.add("bonus");
    delay.add(0);
    block.add(new Block(
        125, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 126 -----
    sprite.add("platformbonus");
    delay.add(0);
    block.add(new Block(
        126, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 127 ----- // -- BONUS END
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        127, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 128 ----- // -- SPAWN VINE
    sprite.add("brickred");
    delay.add(0);
    block.add(new Block(
        128, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 129 ----- // -- SPAWN VINE
    sprite.add("brick1");
    delay.add(0);
    block.add(new Block(
        129, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 130 -----
    sprite.add("vine");
    delay.add(0);
    block.add(new Block(
        130, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 131 -----
    sprite.add("vine1");
    delay.add(0);
    block.add(new Block(
        131, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 132 -----
    sprite.add("seesaw_0");
    delay.add(0);
    block.add(new Block(
        132, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 133 -----
    sprite.add("seesaw_1");
    delay.add(0);
    block.add(new Block(
        133, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 134 -----
    sprite.add("seesaw_2");
    delay.add(0);
    block.add(new Block(
        134, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 135 -----
    sprite.add("seesaw_3");
    delay.add(0);
    block.add(new Block(
        135, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 136 -----
    sprite.add("pipe4_left_bot");
    delay.add(0);
    block.add(new Block(
        136, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 137 -----
    sprite.add("pipe4_left_top");
    delay.add(0);
    block.add(new Block(
        137, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 138 -----
    sprite.add("pipe4_right_bot");
    delay.add(0);
    block.add(new Block(
        138, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 139 -----
    sprite.add("pipe4_right_top");
    delay.add(0);
    block.add(new Block(
        139, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 140 -----
    sprite.add("t_left1");
    delay.add(0);
    block.add(new Block(
        140, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 141 -----
    sprite.add("t_center1");
    delay.add(0);
    block.add(new Block(
        141, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 142 -----
    sprite.add("t_right1");
    delay.add(0);
    block.add(new Block(
        142, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 143 -----
    sprite.add("t_bot0");
    delay.add(0);
    block.add(new Block(
        143, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 144 -----
    sprite.add("t_bot1");
    delay.add(0);
    block.add(new Block(
        144, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 145 -----
    sprite.add("b_top");
    delay.add(0);
    block.add(new Block(
        145, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 146 -----
    sprite.add("b_top1");
    delay.add(0);
    block.add(new Block(
        146, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 147 -----
    sprite.add("b_bot");
    delay.add(0);
    block.add(new Block(
        147, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 148 -----
    sprite.add("cloud_left_bot1");
    delay.add(0);
    block.add(new Block(
        148, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 149 -----
    sprite.add("cloud_center_bot1");
    delay.add(0);
    block.add(new Block(
        149, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 150 -----
    sprite.add("cloud_center_top1");
    delay.add(0);
    block.add(new Block(
        150, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 151 -----
    sprite.add("t_left2");
    delay.add(0);
    block.add(new Block(
        151, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 152 -----
    sprite.add("t_center2");
    delay.add(0);
    block.add(new Block(
        152, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 153 -----
    sprite.add("t_right2");
    delay.add(0);
    block.add(new Block(
        153, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 154 -----
    sprite.add("t_bot2");
    delay.add(0);
    block.add(new Block(
        154, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 155 -----
    sprite.add("castle1_brick");
    delay.add(0);
    block.add(new Block(
        155, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 156 -----
    sprite.add("castle1_top0");
    delay.add(0);
    block.add(new Block(
        156, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 157 -----
    sprite.add("castle1_top1");
    delay.add(0);
    block.add(new Block(
        157, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 158 -----
    sprite.add("castle1_center_center_top");
    delay.add(0);
    block.add(new Block(
        158, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 159 -----
    sprite.add("castle1_center_center");
    delay.add(0);
    block.add(new Block(
        159, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 160 -----
    sprite.add("castle1_center_left");
    delay.add(0);
    block.add(new Block(
        160, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 161 -----
    sprite.add("castle1_center_right");
    delay.add(0);
    block.add(new Block(
        161, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 162 -----
    sprite.add("seesaw1_0");
    delay.add(0);
    block.add(new Block(
        162, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 163 -----
    sprite.add("seesaw1_1");
    delay.add(0);
    block.add(new Block(
        163, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 164 -----
    sprite.add("seesaw1_2");
    delay.add(0);
    block.add(new Block(
        164, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 165 -----
    sprite.add("seesaw1_3");
    delay.add(0);
    block.add(new Block(
        165, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 166 -----
    sprite.add("gnd2");
    delay.add(0);
    block.add(new Block(
        166, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 167 -----
    sprite.add("gnd2_2");
    delay.add(0);
    block.add(new Block(
        167, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 168 -----
    sprite.add("end1_flag");
    delay.add(0);
    block.add(new Block(
        168, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 169 ----- TP
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        169, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 170 ----- TP2
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        170, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 171 ----- TP3 - tp
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        171, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 172 -----
    sprite.add("pipe5_left_bot");
    delay.add(0);
    block.add(new Block(
        172, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 173 -----
    sprite.add("pipe5_left_top");
    delay.add(0);
    block.add(new Block(
        173, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 174 -----
    sprite.add("pipe5_right_bot");
    delay.add(0);
    block.add(new Block(
        174, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 175 -----
    sprite.add("pipe5_right_top");
    delay.add(0);
    block.add(new Block(
        175, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 176 -----
    sprite.add("pipe6_left_bot");
    delay.add(0);
    block.add(new Block(
        176, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 177 -----
    sprite.add("pipe6_left_top");
    delay.add(0);
    block.add(new Block(
        177, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 178 -----
    sprite.add("pipe6_right_bot");
    delay.add(0);
    block.add(new Block(
        178, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 179 -----
    sprite.add("pipe6_right_top");
    delay.add(0);
    block.add(new Block(
        179, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 180 -----
    sprite.add("crown");
    delay.add(0);
    block.add(new Block(
        180, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 181 -----
    sprite.add("gnd_5");
    delay.add(0);
    block.add(new Block(
        166, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 182 ----- ENDUSE
    sprite.add("transp");
    delay.add(0);
    block.add(new Block(
        182, new Sprite(renderer, sprite, delay, false), false, false, true, true));
    sprite.clear();
    delay.clear();

    // --------------- MINION ---------------

    // ----- 0 -----
    sprite.add("goombas_0");
    delay.add(200);
    sprite.add("goombas_1");
    delay.add(200);
    minionBlocks.add(new Block(
        0, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 1 -----
    sprite.add("goombas_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        1, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 2 -----
    sprite.add("mushroom");
    delay.add(0);
    minionBlocks.add(new Block(
        2, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 3 -----
    sprite.add("mushroom_1up");
    delay.add(0);
    minionBlocks.add(new Block(
        3, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 4 -----
    sprite.add("koopa_0");
    delay.add(200);
    sprite.add("koopa_1");
    delay.add(200);
    minionBlocks.add(new Block(
        4, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 5 -----
    sprite.add("koopa_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        5, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 6 -----
    sprite.add("flower0");
    delay.add(50);
    sprite.add("flower1");
    delay.add(50);
    sprite.add("flower2");
    delay.add(50);
    sprite.add("flower3");
    delay.add(50);
    minionBlocks.add(new Block(
        6, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 7 -----
    sprite.add("koopa_2");
    delay.add(200);
    sprite.add("koopa_3");
    delay.add(200);
    minionBlocks.add(new Block(
        7, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 8 -----
    sprite.add("goombas1_0");
    delay.add(200);
    sprite.add("goombas1_1");
    delay.add(200);
    minionBlocks.add(new Block(
        8, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 9 -----
    sprite.add("goombas1_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        9, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 10 -----
    sprite.add("goombas2_0");
    delay.add(200);
    sprite.add("goombas2_1");
    delay.add(200);
    minionBlocks.add(new Block(
        10, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 11 -----
    sprite.add("goombas2_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        11, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 12 -----
    sprite.add("koopa1_0");
    delay.add(200);
    sprite.add("koopa1_1");
    delay.add(200);
    minionBlocks.add(new Block(
        12, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 13 -----
    sprite.add("koopa1_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        13, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 14 -----
    sprite.add("koopa1_2");
    delay.add(200);
    sprite.add("koopa1_3");
    delay.add(200);
    minionBlocks.add(new Block(
        14, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 15 -----
    sprite.add("koopa2_0");
    delay.add(200);
    sprite.add("koopa2_1");
    delay.add(200);
    minionBlocks.add(new Block(
        15, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 16 -----
    sprite.add("koopa2_ded");
    delay.add(0);
    minionBlocks.add(new Block(
        16, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 17 -----
    sprite.add("koopa2_2");
    delay.add(200);
    sprite.add("koopa2_3");
    delay.add(200);
    minionBlocks.add(new Block(
        17, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 18 -----
    sprite.add("plant_0");
    delay.add(125);
    sprite.add("plant_1");
    delay.add(125);
    minionBlocks.add(new Block(
        18, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 19 -----
    sprite.add("plant1_0");
    delay.add(125);
    sprite.add("plant1_1");
    delay.add(125);
    minionBlocks.add(new Block(
        19, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 20 -----
    sprite.add("bowser0");
    delay.add(285);
    sprite.add("bowser1");
    delay.add(285);
    minionBlocks.add(new Block(
        20, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 21 -----
    sprite.add("bowser2");
    delay.add(285);
    sprite.add("bowser3");
    delay.add(285);
    minionBlocks.add(new Block(
        21, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 22 -----
    sprite.add("fire_0");
    delay.add(35);
    sprite.add("fire_1");
    delay.add(35);
    minionBlocks.add(new Block(
        22, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 23 -----
    sprite.add("fireball_0");
    delay.add(75);
    sprite.add("fireball_1");
    delay.add(75);
    sprite.add("fireball_2");
    delay.add(75);
    sprite.add("fireball_3");
    delay.add(75);
    minionBlocks.add(new Block(
        23, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 24 -----
    sprite.add("star_0");
    delay.add(75);
    sprite.add("star_1");
    delay.add(75);
    sprite.add("star_2");
    delay.add(75);
    sprite.add("star_3");
    delay.add(75);
    minionBlocks.add(new Block(
        24, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 25 -----
    sprite.add("mushroom1_1up");
    delay.add(0);
    minionBlocks.add(new Block(
        25, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 26 -----
    sprite.add("toad");
    delay.add(0);
    minionBlocks.add(new Block(
        26, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 27 -----
    sprite.add("peach");
    delay.add(0);
    minionBlocks.add(new Block(
        27, new Sprite(renderer, sprite, delay, false), false, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 28 -----
    sprite.add("squid0");
    delay.add(0);
    minionBlocks.add(new Block(
        28, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 29 -----
    sprite.add("squid1");
    delay.add(0);
    minionBlocks.add(new Block(
        29, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 30 -----
    sprite.add("cheep0");
    delay.add(120);
    sprite.add("cheep1");
    delay.add(120);
    minionBlocks.add(new Block(
        30, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 31 -----
    sprite.add("cheep2");
    delay.add(110);
    sprite.add("cheep3");
    delay.add(110);
    minionBlocks.add(new Block(
        31, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 32 -----
    sprite.add("upfire");
    delay.add(0);
    minionBlocks.add(new Block(
        32, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 33 -----
    sprite.add("vine_top");
    delay.add(0);
    minionBlocks.add(new Block(
        33, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 34 -----
    sprite.add("vine");
    delay.add(0);
    minionBlocks.add(new Block(
        34, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 35 -----
    sprite.add("vine1_top");
    delay.add(0);
    minionBlocks.add(new Block(
        35, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 36 -----
    sprite.add("vine1");
    delay.add(0);
    minionBlocks.add(new Block(
        36, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 37 -----
    sprite.add("spring_0");
    delay.add(0);
    minionBlocks.add(new Block(
        37, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 38 -----
    sprite.add("spring_1");
    delay.add(0);
    minionBlocks.add(new Block(
        38, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 39 -----
    sprite.add("spring_2");
    delay.add(0);
    minionBlocks.add(new Block(
        39, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 40 -----
    sprite.add("spring1_0");
    delay.add(0);
    minionBlocks.add(new Block(
        40, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 41 -----
    sprite.add("spring1_1");
    delay.add(0);
    minionBlocks.add(new Block(
        41, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 42 -----
    sprite.add("spring1_2");
    delay.add(0);
    minionBlocks.add(new Block(
        42, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 43 -----
    sprite.add("hammerbro_0");
    delay.add(175);
    sprite.add("hammerbro_1");
    delay.add(175);
    minionBlocks.add(new Block(
        43, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 44 -----
    sprite.add("hammerbro_2");
    delay.add(155);
    sprite.add("hammerbro_3");
    delay.add(155);
    minionBlocks.add(new Block(
        44, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 45 -----
    sprite.add("hammerbro1_0");
    delay.add(175);
    sprite.add("hammerbro1_1");
    delay.add(175);
    minionBlocks.add(new Block(
        45, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 46 -----
    sprite.add("hammerbro1_2");
    delay.add(155);
    sprite.add("hammerbro1_3");
    delay.add(155);
    minionBlocks.add(new Block(
        46, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 47 -----
    sprite.add("hammer_0");
    delay.add(95);
    sprite.add("hammer_1");
    delay.add(95);
    sprite.add("hammer_2");
    delay.add(95);
    sprite.add("hammer_3");
    delay.add(95);
    minionBlocks.add(new Block(
        47, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 48 -----
    sprite.add("hammer1_0");
    delay.add(95);
    sprite.add("hammer1_1");
    delay.add(95);
    sprite.add("hammer1_2");
    delay.add(95);
    sprite.add("hammer1_3");
    delay.add(95);
    minionBlocks.add(new Block(
        48, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 49 -----
    sprite.add("lakito_0");
    delay.add(0);
    minionBlocks.add(new Block(
        49, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 50 -----
    sprite.add("lakito_1");
    delay.add(0);
    minionBlocks.add(new Block(
        50, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 51 -----
    sprite.add("spikey0_0");
    delay.add(135);
    sprite.add("spikey0_1");
    delay.add(135);
    minionBlocks.add(new Block(
        51, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 52 -----
    sprite.add("spikey1_0");
    delay.add(75);
    sprite.add("spikey1_1");
    delay.add(75);
    minionBlocks.add(new Block(
        52, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 53 -----
    sprite.add("beetle_0");
    delay.add(155);
    sprite.add("beetle_1");
    delay.add(155);
    minionBlocks.add(new Block(
        53, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 54 -----
    sprite.add("beetle_2");
    delay.add(0);
    minionBlocks.add(new Block(
        54, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 55 -----
    sprite.add("beetle1_0");
    delay.add(155);
    sprite.add("beetle1_1");
    delay.add(155);
    minionBlocks.add(new Block(
        55, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 56 -----
    sprite.add("beetle1_2");
    delay.add(0);
    minionBlocks.add(new Block(
        56, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 57 -----
    sprite.add("beetle2_0");
    delay.add(155);
    sprite.add("beetle2_1");
    delay.add(155);
    minionBlocks.add(new Block(
        57, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 58 -----
    sprite.add("beetle2_2");
    delay.add(0);
    minionBlocks.add(new Block(
        58, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 59 -----
    sprite.add("bulletbill");
    delay.add(0);
    minionBlocks.add(new Block(
        59, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 60 -----
    sprite.add("bulletbill1");
    delay.add(0);
    minionBlocks.add(new Block(
        60, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 61 -----
    sprite.add("hammer1_0");
    delay.add(0);
    minionBlocks.add(new Block(
        61, new Sprite(renderer, sprite, delay, false), true, false, true, true));
    sprite.clear();
    delay.clear();
    // ----- 62 -----
    sprite.add("fireball_0");
    delay.add(155);
    sprite.add("fireball_1");
    delay.add(155);
    sprite.add("fireball_2");
    delay.add(155);
    sprite.add("fireball_3");
    delay.add(155);
    minionBlocks.add(new Block(
        62, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 63 -----
    sprite.add("firework0");
    delay.add(0);
    minionBlocks.add(new Block(
        63, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 64 -----
    sprite.add("firework1");
    delay.add(0);
    minionBlocks.add(new Block(
        64, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();
    // ----- 65 -----
    sprite.add("firework1");
    delay.add(0);
    minionBlocks.add(new Block(
        65, new Sprite(renderer, sprite, delay, false), true, false, false, true));
    sprite.clear();
    delay.clear();

    blockSize = block.size();
    minionSize = minionBlocks.size();
}

void Map::clearMap()
{
    map.clear();

    mapWidth = mapHeight = 0;

    flag.reset();

    event->eventTypeID = Event::eventType::eNormal;

    clearLevelText();
}

void Map::clearMinions()
{
    for (int i = 0; i < minionListSize; i++)
    {
        minion[i].clear();
    }

    clearPlatforms();
}

void Map::clearPlatforms()
{
    platform.clear();
}

void Map::clearBubbles()
{
    bubble.clear();
}

Color Map::getBackgroundColor()
{
    switch (levelType)
    {
        case 1:
        case 3:
        case 4:
            return Colors::Black;
        default:
            return {93, 148, 252, 255};
    }
}

std::string Map::getLevelName()
{
    return "" + std::to_string(1 + currentLevelID / 4) + "-"
           + std::to_string(currentLevelID % 4 + 1);
}

void Map::loadMinionsLVL_1_1()
{
    clearMinions();

    addGoombas({704, 368}, true);

    addGoombas({1280, 368}, true);

    addGoombas({1632, 368}, true);
    addGoombas({1680, 368}, true);

    addGoombas({2560, 112}, true);
    addGoombas({2624, 112}, true);

    addGoombas({3104, 368}, true);
    addGoombas({3152, 368}, true);

    addKoppa({107 * Grid::TileSize, 368}, 1, true);

    addGoombas({3648, 368}, true);
    addGoombas({3696, 368}, true);

    addGoombas({3968, 368}, true);
    addGoombas({4016, 368}, true);

    addGoombas({4096, 368}, true);
    addGoombas({4144, 368}, true);

    addGoombas({5568, 368}, true);
    addGoombas({5612, 368}, true);
}

void Map::loadMinionsLVL_1_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    levelType = 1;

    addGoombas({16 * Grid::TileSize, 368}, true);
    addGoombas({17 * Grid::TileSize + 8, 368 - Grid::TileSize}, true);

    addGoombas({29 * Grid::TileSize, 368}, true);

    addKoppa({44 * Grid::TileSize, 368}, 1, true);
    addKoppa({45 * Grid::TileSize + Grid::HalfTile, 368}, 1, true);

    addKoppa({59 * Grid::TileSize, 368}, 1, true);

    addGoombas({62 * Grid::TileSize, 368}, true);
    addGoombas({64 * Grid::TileSize, 368}, true);

    addGoombas({73 * Grid::TileSize, 368 - 8 * Grid::TileSize}, true);

    addGoombas({76 * Grid::TileSize, 368 - 4 * Grid::TileSize}, true);
    addGoombas({77 * Grid::TileSize + Grid::HalfTile, 368 - 4 * Grid::TileSize}, true);

    addGoombas({99 * Grid::TileSize, 368}, true);
    addGoombas({100 * Grid::TileSize + Grid::HalfTile, 368}, true);
    addGoombas({102 * Grid::TileSize, 368}, true);

    addGoombas({113 * Grid::TileSize, 368}, true);

    addGoombas({135 * Grid::TileSize, 368 - 3 * Grid::TileSize}, true);
    addGoombas({136 * Grid::TileSize + Grid::HalfTile, 368 - 4 * Grid::TileSize}, true);

    levelType = 3;

    addKoppa({146 * Grid::TileSize, 368}, 1, false);

    levelType = 1;
    addPlant({103 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({109 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({115 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    levelType = 0;
    addPlant({284 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    levelType = 1;
}

void Map::loadMinionsLVL_1_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    levelType = 3;

    addKoppa({30 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);
    addKoppa({110 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 1, true);

    addKoppa({74 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 3, false);
    addKoppa({114 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 3, false);

    addKoppa({133 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    levelType = 0;

    addGoombas({44 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, true);
    addGoombas({46 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, true);
    addGoombas({80 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, true);
}

void Map::loadMinionsLVL_1_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});

    addToad({153 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({30 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({49 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({60 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({67 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({76 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({84 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({88 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 6, rand() % 360, false);
}

void Map::loadMinionsLVL_2_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addSpring({188 * Grid::TileSize, 336});

    addGoombas({24 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, true);

    addGoombas({42 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({43 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({59 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({60 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({68 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({69 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({71 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({87 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({88 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({90 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({102 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({114 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, true);

    addGoombas({120 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({162 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addKoppa({Grid::TileSize * Grid::TileSize - 2, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({33 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addKoppa({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 1, true);
    addKoppa({66 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addKoppa({137 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({151 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({169 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({171 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);

    addKoppa({185 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addPlant({46 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({74 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({103 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({115 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({122 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({130 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 6 * Grid::TileSize});
    addPlant({176 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
}

void Map::loadMinionsLVL_2_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addSquid({22 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({46 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize});
    addSquid({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({83 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});
    addSquid({94 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize});
    addSquid({105 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});

    addCheep({75 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({78 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 0, 1);
    addCheep({81 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize - 28}, 0, 1);
    addCheep({94 * Grid::TileSize + 14, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 0, 1);
    addCheep({101 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({97 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 1, 1);
    addCheep({117 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 0, 1);
    addCheep({127 * Grid::TileSize + 24, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 1, 1);
    addCheep({131 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize - 4}, 0, 1);
    addCheep({136 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 0, 1);
    addCheep({145 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({149 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize - 4}, 1, 1);
    addCheep({164 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 0, 1);
    addCheep({167 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 1, 1);
    addCheep({175 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize - 4}, 0, 1);
    addCheep({183 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, 1);
    addCheep({186 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 1, 1);

    levelType = 0;
    addPlant({274 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    levelType = 2;
}

void Map::loadMinionsLVL_2_3()
{
    clearMinions();

    addCheepSpawner(5 * Grid::TileSize, 200 * Grid::TileSize);
}

void Map::loadMinionsLVL_2_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});

    addToad({153 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({49 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({61 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({73 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({82 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({92 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, false);

    addUpFire(16 * Grid::TileSize + 4, 9 * Grid::TileSize);
    addUpFire(30 * Grid::TileSize, 9 * Grid::TileSize);
}

void Map::loadMinionsLVL_3_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addSpring({126 * Grid::TileSize, 336});

    addGoombas({37 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({53 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({54 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({56 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({82 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({83 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({85 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({94 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({95 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({139 * Grid::TileSize - 4, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({140 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, true);
    addGoombas({154 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({155 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({157 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addPlant({Grid::TileSize * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({38 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({57 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({67 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({103 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});

    addKoppa({25 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({28 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({65 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({101 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({149 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({152 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);
    addKoppa({165 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({168 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({170 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 1, true);
    addKoppa({171 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({188 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 1, true);
    addKoppa({191 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);

    addHammerBro({113 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({116 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
}

void Map::loadMinionsLVL_3_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addKoppa({17 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({33 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({34 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({36 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({43 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({44 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({66 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({78 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({98 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({111 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({134 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({140 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({141 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({143 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({150 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({151 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({162 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({165 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({175 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addGoombas({24 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({25 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({27 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({71 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({72 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({74 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({119 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({120 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({122 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({179 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({180 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({182 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({188 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({189 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({191 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addPlant({169 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
}

void Map::loadMinionsLVL_3_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({26 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, true);

    levelType = 3;

    addKoppa({52 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 1, true);
    addKoppa({54 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 1, true);
    addKoppa({73 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addKoppa({114 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 3, false);

    addKoppa({124 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 1, true);
    addKoppa({126 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 1, true);

    levelType = 4;
}

void Map::loadMinionsLVL_3_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});

    addToad({153 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({19 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({24 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({29 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({54 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({54 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({64 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({64 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({80 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({80 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 6, rand() % 360, false);

    addUpFire(16 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(26 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(88 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(97 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(103 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(109 * Grid::TileSize, 9 * Grid::TileSize);
}

void Map::loadMinionsLVL_4_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addPlant({21 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({116 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({132 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    addLakito({26 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 207 * Grid::TileSize);
}

void Map::loadMinionsLVL_4_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({43 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({44 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({46 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);

    addKoppa({77 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({100 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({101 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({137 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({168 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({169 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addPlant({72 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({78 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});
    addPlant({84 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({107 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({138 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({142 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({180 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});

    addBeetle({83 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({88 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({154 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, true);
    addBeetle({179 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    levelType = 0;

    addPlant({394 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    levelType = 1;
}

void Map::loadMinionsLVL_4_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    levelType = 3;

    addKoppa({28 * Grid::TileSize - 2, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 1, true);
    addKoppa({29 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 1, true);
    addKoppa({39 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 1, true);
    addKoppa({68 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({78 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);

    addKoppa({35 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 3, false);

    levelType = 0;
}

void Map::loadMinionsLVL_4_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({167 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});

    addToad({186 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({53 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({60 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({115 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({122 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({162 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, true);

    addUpFire(165 * Grid::TileSize, 9 * Grid::TileSize);

    levelType = 1;

    addPlant({40 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});

    levelType = 3;
}

void Map::loadMinionsLVL_5_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({19 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({20 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({22 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({30 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({31 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({33 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({65 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({66 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({68 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({76 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({77 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({103 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({104 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({106 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({121 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({122 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({124 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({136 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({138 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addKoppa({16 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({41 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({42 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({61 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({87 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({127 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({144 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({145 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({178 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({182 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 1, true);

    addPlant({44 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({51 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({156 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 7 * Grid::TileSize});
    addPlant({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
}

void Map::loadMinionsLVL_5_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({143 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, true);
    addGoombas({145 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);
    addGoombas({235 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({236 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addKoppa({103 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({120 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({186 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({243 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({246 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({266 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 0, true);

    addHammerBro({126 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});
    addHammerBro({161 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({200 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({204 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize});

    addPlant({135 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({195 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    addBeetle({216 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({217 * Grid::TileSize + 4, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({218 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    levelType = 3;

    addKoppa({237 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);

    levelType = 0;

    // -- MAP 5-2-2

    addSquid({17 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({34 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({43 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});

    addCheep({27 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 9 * Grid::TileSize}, 0, 1);
    addCheep({38 * Grid::TileSize + 28, state.gameHeight - 4 * Grid::TileSize}, 0, 1);
    addCheep({48 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, 1, 1);
    addCheep({53 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 11 * Grid::TileSize}, 0, 1);
}

void Map::loadMinionsLVL_5_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    levelType = 3;

    addKoppa({30 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, true);
    addKoppa({110 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 1, true);

    addKoppa({74 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 3, false);
    addKoppa({114 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 3, false);

    addKoppa({133 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    levelType = 0;

    addGoombas({44 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, true);
    addGoombas({46 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, true);
    addGoombas({80 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, true);

    addBulletBillSpawner({174, 3}, 1);
}

void Map::loadMinionsLVL_5_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});

    addToad({153 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({49 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({61 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({73 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({82 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({92 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, false);

    addFireBall({23 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 12, rand() % 360, true);

    addFireBall({43 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 1 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 1 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({67 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 1 * Grid::TileSize}, 6, rand() % 360, true);

    addFireBall({103 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 6, rand() % 360, true);

    addUpFire(16 * Grid::TileSize + 4, 9 * Grid::TileSize);
    addUpFire(30 * Grid::TileSize, 9 * Grid::TileSize);

    addUpFire(109 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(113 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(131 * Grid::TileSize, 9 * Grid::TileSize);
}

void Map::loadMinionsLVL_6_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    levelType = 0;

    addLakito({23 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 176 * Grid::TileSize);

    addPlant({102 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});

    levelType = 4;
}

void Map::loadMinionsLVL_6_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addSquid({17 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({34 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({43 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});

    addCheep({27 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 9 * Grid::TileSize}, 0, 1);
    addCheep({38 * Grid::TileSize + 28, state.gameHeight - 4 * Grid::TileSize}, 0, 1);
    addCheep({48 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, 1, 1);
    addCheep({53 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 11 * Grid::TileSize}, 0, 1);

    addKoppa({111 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({128 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({291 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 0, true);

    addPlant({104 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({113 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({117 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});
    addPlant({120 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({122 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({131 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({141 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 6 * Grid::TileSize});
    addPlant({147 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 7 * Grid::TileSize});
    addPlant({152 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({165 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({169 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({172 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 7 * Grid::TileSize});
    addPlant({179 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({190 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({196 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});
    addPlant({200 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({216 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({220 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({238 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({252 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});
    addPlant({259 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({264 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({266 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({268 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({274 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({286 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});

    addBeetle({139 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({177 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({205 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, true);
    addBeetle({248 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({152 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, true);
    addGoombas({254 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
}

void Map::loadMinionsLVL_6_3()
{
    clearMinions();

    addBulletBillSpawner({174, 3}, 1);
}

void Map::loadMinionsLVL_6_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addBowser({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);

    addToad({153 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);

    addFireBall({30 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({49 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({60 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({67 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({76 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({84 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({88 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 6, rand() % 360, false);

    addFireBall({23 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({37 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({80 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({92 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 6, rand() % 360, true);

    addUpFire(27 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(33 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(131 * Grid::TileSize, 9 * Grid::TileSize);
}

void Map::loadMinionsLVL_7_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addKoppa({26 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({44 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({53 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({65 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);

    addKoppa({114 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addPlant({76 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({93 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({109 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({115 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({128 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    addHammerBro({85 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({87 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize});
    addHammerBro({137 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({135 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});

    addBeetle({169 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, true);
}

void Map::loadMinionsLVL_7_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addSquid({22 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({24 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addSquid({46 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize});
    addSquid({52 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addSquid({55 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({77 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize});
    addSquid({83 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});
    addSquid({90 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({94 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize});
    addSquid({105 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({150 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize});
    addSquid({173 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({179 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});

    addCheep({75 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({78 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 0, 1);
    addCheep({81 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize - 28}, 0, 1);
    addCheep({94 * Grid::TileSize + 14, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 0, 1);
    addCheep({101 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({97 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 1, 1);
    addCheep({117 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 0, 1);
    addCheep({127 * Grid::TileSize + 24, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 1, 1);
    addCheep({131 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize - 4}, 0, 1);
    addCheep({136 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 0, 1);
    addCheep({145 * Grid::TileSize + 8, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, 1);
    addCheep({149 * Grid::TileSize + 28, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize - 4}, 1, 1);
    addCheep({164 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 0, 1);
    addCheep({167 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 1, 1);
    addCheep({175 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize - 4}, 0, 1);
    addCheep({183 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 1, 1);
    addCheep({186 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 1, 1);

    levelType = 0;
    addPlant({274 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    levelType = 2;
}

void Map::loadMinionsLVL_7_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    addCheepSpawner(5 * Grid::TileSize, 200 * Grid::TileSize);

    addKoppa({52 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 0, true);
    addKoppa({140 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 0, true);
    addKoppa({156 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 0, true);

    levelType = 3;

    addKoppa({79 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 1, true);
    addKoppa({95 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 1, true);
    addKoppa({119 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    levelType = 0;
}

void Map::loadMinionsLVL_7_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addUpFire(20 * Grid::TileSize, 9 * Grid::TileSize);
    addUpFire(260 * Grid::TileSize, 9 * Grid::TileSize);

    addFireBall({167 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 6, rand() % 360, true);

    addBowser({263 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);

    addToad({281 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, false);
}

void Map::loadMinionsLVL_8_1()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({23 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({24 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({26 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({30 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({31 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({33 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({69 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({70 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({72 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({108 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({109 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({111 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({148 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({149 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({151 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({232 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({233 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({235 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({257 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({258 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({260 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({264 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({265 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({267 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({272 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({273 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addKoppa({43 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({44 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({61 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({119 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({124 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({125 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({127 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({130 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({131 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({133 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({161 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({172 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({177 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({207 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({208 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({305 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({332 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({339 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({340 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);
    addKoppa({342 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addBeetle({18 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({81 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({254 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({283 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addPlant({35 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({76 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({82 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({94 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({104 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({140 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({238 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({242 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({344 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({355 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
}

void Map::loadMinionsLVL_8_2()
{
    auto& state = Game::getGameState();
    clearMinions();

    addGoombas({184 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, true);
    addGoombas({186 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, true);

    addKoppa({18 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize}, 0, true);
    addKoppa({24 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize}, 0, true);
    addKoppa({57 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({66 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({69 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({92 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({95 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({139 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 0, true);
    addKoppa({170 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({172 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({175 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 0, true);
    addKoppa({203 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 0, true);

    addBeetle({111 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({121 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({123 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({189 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addLakito({16 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize}, 216 * Grid::TileSize);

    addPlant({131 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({142 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({156 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({131 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
}

void Map::loadMinionsLVL_8_3()
{
    auto& state = Game::getGameState();
    clearMinions();

    addKoppa({30 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({93 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({137 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, 1, true);

    addPlant({53 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({126 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 5 * Grid::TileSize});
    addPlant({168 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});

    addHammerBro({63 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addHammerBro({65 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({117 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize});
    addHammerBro({119 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addHammerBro({146 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addHammerBro({159 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addHammerBro({177 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addHammerBro({185 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
}

void Map::loadMinionsLVL_8_4()
{
    auto& state = Game::getGameState();
    clearMinions();

    addPlant({19 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({51 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({81 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 6 * Grid::TileSize});
    addPlant({126 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({133 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({143 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({153 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 4 * Grid::TileSize});
    addPlant({163 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 8 * Grid::TileSize});
    addPlant({215 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({302 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});
    addPlant({224 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 6 * Grid::TileSize});
    addPlant({232 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 7 * Grid::TileSize});
    addPlant({248 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 6 * Grid::TileSize});
    addPlant({309 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 10 - 3 * Grid::TileSize});

    addBeetle({139 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addBeetle({141 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addGoombas({56 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({57 * Grid::TileSize + Grid::HalfTile, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);
    addGoombas({59 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize}, true);

    addHammerBro({316 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});

    levelType = 1;

    addKoppa({150 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);
    addKoppa({152 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({165 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize}, 0, true);
    addKoppa({167 * Grid::TileSize - 8, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 0, true);

    levelType = 3;

    addCheepSpawner(224 * Grid::TileSize, 237 * Grid::TileSize);

    addBowser({338 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, true);

    addToad({356 * Grid::TileSize, state.gameHeight - 3 * Grid::TileSize}, true);

    addUpFire(332 * Grid::TileSize, 9 * Grid::TileSize);

    addFireBall({410 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({421 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize}, 6, rand() % 360, false);
    addFireBall({430 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({446 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize}, 6, rand() % 360, true);
    addFireBall({454 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize}, 6, rand() % 360, false);

    addSquid({418 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize});
    addSquid({441 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize});
    addSquid({443 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize});
}

void Map::createMap()
{
    // ----- MIONION LIST -----

    for (int i = 0; i < mapWidth; i += 5)
    {
        minion.create();
    }

    minionListSize = minion.size();

    // ----- MIONION LIST -----
    // ----- CREATE MAP -----

    for (int i = 0; i < mapWidth; i++)
    {
        auto& column = map.create();
        for (int j = 0; j < mapHeight; j++)
        {
            column.createNew(0);
        }
    }

    // ----- CREATE MAP -----

    underWater = false;
    tp = false;
}

void Map::checkSpawnPoint()
{
    if (getNumOfSpawnPoints() > 1)
    {
        for (int i = spawnPointID + 1; i < getNumOfSpawnPoints(); i++)
        {
            if ((float)getSpawnPointXPos(i) > player->getPos().x - pos.x
                && (float)getSpawnPointXPos(i) < player->getPos().x - pos.x + 128)
            {
                spawnPointID = i;
            }
        }
    }
}

int Map::getNumOfSpawnPoints()
{
    switch (currentLevelID)
    {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 20:
        case 21:
        case 22:
        case 24:
        case 25:
        case 26:
            return 2;
    }

    return 1;
}

int Map::getSpawnPointXPos(int id)
{
    switch (currentLevelID)
    {
        case 0:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 82 * Grid::TileSize;
            }
        case 1:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 89 * Grid::TileSize;
            }
        case 2:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 66 * Grid::TileSize;
            }
        case 3:
            return 64;
        case 4:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 98 * Grid::TileSize;
            }
        case 5:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 86 * Grid::TileSize;
            }
        case 6:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 114 * Grid::TileSize;
            }
        case 7:
            return 64;
        case 8:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 90 * Grid::TileSize;
            }
        case 9:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 98 * Grid::TileSize;
            }
        case 10:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 66 * Grid::TileSize;
            }
        case 13:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 95 * Grid::TileSize;
            }
        case 14:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 65 * Grid::TileSize;
            }
        case 16:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 97 * Grid::TileSize;
            }
        case 17:
            switch (id)
            {
                case 0:
                    return 84 + 80 * Grid::TileSize;
                case 1:
                    return 177 * Grid::TileSize;
            }
        case 18:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 66 * Grid::TileSize;
            }
        case 20:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 98 * Grid::TileSize;
            }
        case 21:
            switch (id)
            {
                case 0:
                    return 84 + 85 * Grid::TileSize;
                case 1:
                    return 183 * Grid::TileSize;
            }
        case 22:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 98 * Grid::TileSize;
            }
        case 24:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 98 * Grid::TileSize;
            }
        case 25:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 86 * Grid::TileSize;
            }
        case 26:
            switch (id)
            {
                case 0:
                    return 84;
                case 1:
                    return 113 * Grid::TileSize;
            }
    }

    return 84;
}

int Map::getSpawnPointYPos(int id)
{
    switch (currentLevelID)
    {
        case 1:
            switch (id)
            {
                case 0:
                    return 64;
            }
        case 5:
        case 25:
            switch (id)
            {
                case 0:
                    return 64;
                case 1:
                    return Game::getGameState().gameHeight - 48
                           - player->getHitBoxY();
                    ;
            }
        case 3:
        case 7:
        case 11:
        case 15:
        case 19:
        case 23:
        case 27:
        case 31:
            return 150;
    }

    return Game::getGameState().gameHeight - 48 - player->getHitBoxY();
}

void Map::setSpawnPoint()
{
    float X = (float) getSpawnPointXPos(spawnPointID);

    if (X > 6 * Grid::TileSize)
    {
        pos.x = -(X - 6 * Grid::TileSize);
        player->setPos({6 * Grid::TileSize, player->getPos().y});
        player->setPos(
            {player->getPos().x, (float) getSpawnPointYPos(spawnPointID)});
    }
    else
    {
        pos.x = 0;
        player->setPos({X, player->getPos().y});
        player->setPos(
            {player->getPos().x, (float) getSpawnPointYPos(spawnPointID)});
    }

    player->setMoveDirection(true);
}

void Map::resetGameData()
{
    currentLevelID = 0;
    spawnPointID = 0;

    player->setCoins(0);
    player->setScore(0);
    player->resetPowerLVL();

    player->setNumOfLives(3);

    setSpawnPoint();

    loadLVL();
}

void Map::loadLVL()
{
    clearPipeEvents();

    switch (currentLevelID)
    {
        case 0:
            loadLVL_1_1();
            break;
        case 1:
            loadLVL_1_2();
            break;
        case 2:
            loadLVL_1_3();
            break;
        case 3:
            loadLVL_1_4();
            break;
        case 4:
            loadLVL_2_1();
            break;
        case 5:
            loadLVL_2_2();
            break;
        case 6:
            loadLVL_2_3();
            break;
        case 7:
            loadLVL_2_4();
            break;
        case 8:
            loadLVL_3_1();
            break;
        case 9:
            loadLVL_3_2();
            break;
        case 10:
            loadLVL_3_3();
            break;
        case 11:
            loadLVL_3_4();
            break;
        case 12:
            loadLVL_4_1();
            break;
        case 13:
            loadLVL_4_2();
            break;
        case 14:
            loadLVL_4_3();
            break;
        case 15:
            loadLVL_4_4();
            break;
        case 16:
            loadLVL_5_1();
            break;
        case 17:
            loadLVL_5_2();
            break;
        case 18:
            loadLVL_5_3();
            break;
        case 19:
            loadLVL_5_4();
            break;
        case 20:
            loadLVL_6_1();
            break;
        case 21:
            loadLVL_6_2();
            break;
        case 22:
            loadLVL_6_3();
            break;
        case 23:
            loadLVL_6_4();
            break;
        case 24:
            loadLVL_7_1();
            break;
        case 25:
            loadLVL_7_2();
            break;
        case 26:
            loadLVL_7_3();
            break;
        case 27:
            loadLVL_7_4();
            break;
        case 28:
            loadLVL_8_1();
            break;
        case 29:
            loadLVL_8_2();
            break;
        case 30:
            loadLVL_8_3();
            break;
        case 31:
            loadLVL_8_4();
            break;
    }
}

// ---------- LEVELTEXT -----

void Map::clearLevelText()
{
    levelText.clear();
}

// ---------- LOADPIPEEVENTS -----

void Map::clearPipeEvents()
{
    pipe.clear();
}

void Map::loadPipeEventsLVL_1_1()
{
    pipe.add(new Pipe(
        0, 57, 5, 58, 5, 242 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      253,
                      3,
                      253,
                      2,
                      163 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_1_2()
{
    auto& state = Game::getGameState();
    pipe.add(new Pipe(
        0, 103, 4, 104, 4, 242 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      253,
                      3,
                      253,
                      2,
                      115 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      1,
                      true,
                      350,
                      1,
                      false));

    pipe.add(new Pipe(1,
                      166,
                      6,
                      166,
                      5,
                      284 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));

    // -- WARP ZONE 2
    pipe.add(new Pipe(
        0, 186, 4, 187, 4, 84, state.gameHeight - 80, 4, 0, true, 350, 1, false));
    // -- WARP ZONE 3
    pipe.add(new Pipe(
        0, 182, 4, 183, 4, 84, state.gameHeight - 80, 8, 4, true, 350, 1, false));
    // -- WARP ZONE 4
    pipe.add(new Pipe(
        0, 178, 4, 179, 4, 84, state.gameHeight - 80, 12, 0, true, 350, 1, false));
}

void Map::loadPipeEventsLVL_2_1()
{
    pipe.add(new Pipe(
        0, 103, 5, 104, 5, 232 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      243,
                      3,
                      243,
                      2,
                      115 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_2_2()
{
    pipe.add(new Pipe(1,
                      189,
                      7,
                      189,
                      6,
                      274 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_3_1()
{
    pipe.add(new Pipe(
        0, 38, 5, 39, 5, 242 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      253,
                      3,
                      253,
                      2,
                      67 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      4,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_4_1()
{
    pipe.add(new Pipe(
        0, 132, 5, 133, 5, 252 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      263,
                      3,
                      263,
                      2,
                      163 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_4_2()
{
    auto& state = Game::getGameState();
    pipe.add(new Pipe(
        0, 84, 4, 85, 4, 272 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      283,
                      3,
                      283,
                      2,
                      131 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      1,
                      true,
                      350,
                      1,
                      false));

    pipe.add(new Pipe(1,
                      187,
                      6,
                      187,
                      5,
                      394 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));

    // -- WARP ZONE 5
    pipe.add(new Pipe(
        0, 214, 4, 215, 4, 84, state.gameHeight - 80, 16, 0, true, 350, 1, false));
    // -- WARP ZONE 6
    pipe.add(new Pipe(
        0, 368, 4, 369, 4, 84, state.gameHeight - 80, 20, 4, true, 350, 1, false));
    // -- WARP ZONE 7
    pipe.add(new Pipe(
        0, 364, 4, 365, 4, 84, state.gameHeight - 80, 24, 0, true, 350, 1, false));
    // -- WARP ZONE 8
    pipe.add(new Pipe(
        0, 360, 4, 361, 4, 84, state.gameHeight - 80, 28, 0, true, 350, 1, false));
}

void Map::loadPipeEventsLVL_5_1()
{
    pipe.add(new Pipe(
        0, 156, 7, 157, 7, 230 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      241,
                      3,
                      241,
                      2,
                      163 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_5_2()
{
    pipe.add(
        new Pipe(0, 135, 4, 136, 4, 0, 32, currentLevelID, 2, true, 350, 1, true));

    pipe.add(new Pipe(1,
                      62,
                      7,
                      62,
                      6,
                      195 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_6_2()
{
    auto& state = Game::getGameState();
    pipe.add(
        new Pipe(0, 141, 6, 142, 6, 0, 32, currentLevelID, 2, true, 350, 1, true));

    pipe.add(new Pipe(1,
                      62,
                      7,
                      62,
                      6,
                      200 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      4,
                      true,
                      350,
                      1,
                      false));

    pipe.add(new Pipe(
        0, 104, 5, 105, 5, 332 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      343,
                      3,
                      343,
                      2,
                      120 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      4,
                      true,
                      350,
                      1,
                      false));

    pipe.add(new Pipe(
        0, 238, 4, 239, 4, 362 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      373,
                      3,
                      373,
                      2,
                      264 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      4,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_7_1()
{
    pipe.add(new Pipe(
        0, 93, 4, 94, 4, 212 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      223,
                      3,
                      223,
                      2,
                      115 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_7_2()
{
    pipe.add(new Pipe(1,
                      189,
                      7,
                      189,
                      6,
                      274 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_8_1()
{
    pipe.add(new Pipe(
        0, 104, 5, 105, 5, 412 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      423,
                      3,
                      423,
                      2,
                      115 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_8_2()
{
    pipe.add(new Pipe(
        0, 156, 5, 157, 5, 242 * Grid::TileSize, 32, currentLevelID, 1, false, 350, 1, false));

    pipe.add(new Pipe(1,
                      253,
                      3,
                      253,
                      2,
                      163 * Grid::TileSize,
                      Game::getGameState().gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      0,
                      true,
                      350,
                      1,
                      false));
}

void Map::loadPipeEventsLVL_8_4()
{
    auto& state = Game::getGameState();
    pipe.add(new Pipe(2,
                      81,
                      6,
                      82,
                      6,
                      126 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));

    pipe.add(new Pipe(2,
                      163,
                      8,
                      164,
                      8,
                      215 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));

    pipe.add(new Pipe(2,
                      248,
                      6,
                      249,
                      6,
                      393 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      2,
                      true,
                      250,
                      1,
                      true));
    pipe.add(new Pipe(1,
                      458,
                      7,
                      458,
                      6,
                      302 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      350,
                      1,
                      false));

    pipe.add(new Pipe(2,
                      51,
                      4,
                      52,
                      4,
                      19 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));
    pipe.add(new Pipe(2,
                      143,
                      3,
                      144,
                      3,
                      19 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));
    pipe.add(new Pipe(2,
                      232,
                      7,
                      232,
                      7,
                      19 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));
    pipe.add(new Pipe(2,
                      309,
                      3,
                      310,
                      3,
                      19 * Grid::TileSize,
                      state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                      currentLevelID,
                      3,
                      true,
                      250,
                      1,
                      false));
}

// ---------- LOADPIPEEVENTS -----

void Map::loadLVL_1_1()
{
    clearMap();

    mapWidth = 260;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------
    createMap();

    // ----- MINIONS
    loadMinionsLVL_1_1();

    // ----- PIPEEVENT
    loadPipeEventsLVL_1_1();

    // ----- Bush -----

    structBush(0, 2, 2);
    structBush(16, 2, 1);
    structBush(48, 2, 2);
    structBush(64, 2, 1);
    structBush(96, 2, 2);
    structBush(112, 2, 1);
    structBush(144, 2, 2);
    structBush(160, 2, 1);
    structBush(192, 2, 2);
    structBush(208, 2, 1);

    // ----- Bush -----

    // ----- Clouds -----

    structCloud(8, 10, 1);
    structCloud(19, 11, 1);
    structCloud(27, 10, 3);
    structCloud(36, 11, 2);
    structCloud(56, 10, 1);
    structCloud(67, 11, 1);
    structCloud(75, 10, 3);
    structCloud(84, 11, 2);
    structCloud(104, 10, 1);
    structCloud(115, 11, 1);
    structCloud(123, 10, 3);
    structCloud(132, 11, 2);
    structCloud(152, 10, 1);
    structCloud(163, 11, 1);
    structCloud(171, 10, 3);
    structCloud(180, 11, 2);
    structCloud(200, 10, 1);
    structCloud(211, 11, 1);
    structCloud(219, 10, 3);

    // ----- Clouds -----

    // ----- Grass -----

    structGrass(11, 2, 3);
    structGrass(23, 2, 1);
    structGrass(41, 2, 2);
    structGrass(59, 2, 3);
    structGrass(71, 2, 1);
    structGrass(89, 2, 2);
    structGrass(107, 2, 3);
    structGrass(119, 2, 1);
    structGrass(137, 2, 2);
    structGrass(157, 2, 1);
    structGrass(167, 2, 1);
    structGrass(205, 2, 1);
    structGrass(215, 2, 1);

    // ----- Grass -----

    // ----- GND -----

    structGND(0, 0, 69, 2);

    structGND(71, 0, 15, 2);

    structGND(89, 0, 64, 2);

    structGND(155, 0, 85, 2);

    // ----- GND -----

    // ----- GND 2 -----

    structGND2(134, 2, 4, true);
    structGND2(140, 2, 4, false);
    structGND2(148, 2, 4, true);
    structGND2(152, 2, 1, 4);
    structGND2(155, 2, 4, false);
    structGND2(181, 2, 8, true);
    structGND2(189, 2, 1, 8);

    structGND2(198, 2, 1, 1);

    // ----- GND 2 -----

    // ----- BRICK -----

    struckBlockQ(16, 5, 1);
    structBrick(20, 5, 1, 1);
    struckBlockQ(21, 5, 1);
    map[21][5]->setSpawnMushroom(true);
    structBrick(22, 5, 1, 1);
    struckBlockQ(22, 9, 1);
    struckBlockQ(23, 5, 1);
    structBrick(24, 5, 1, 1);

    struckBlockQ2(64, 6, 1);
    map[64][6]->setSpawnMushroom(true);
    map[64][6]->setPowerUP(false);

    structBrick(77, 5, 1, 1);
    struckBlockQ(78, 5, 1);
    map[78][5]->setSpawnMushroom(true);
    structBrick(79, 5, 1, 1);

    structBrick(80, 9, 8, 1);
    structBrick(91, 9, 3, 1);
    struckBlockQ(94, 9, 1);
    structBrick(94, 5, 1, 1);
    map[94][5]->setNumOfUse(4);

    structBrick(100, 5, 2, 1);

    struckBlockQ(106, 5, 1);
    struckBlockQ(109, 5, 1);
    struckBlockQ(109, 9, 1);
    map[109][9]->setSpawnMushroom(true);
    struckBlockQ(112, 5, 1);

    structBrick(118, 5, 1, 1);

    structBrick(121, 9, 3, 1);

    structBrick(128, 9, 1, 1);
    struckBlockQ(129, 9, 2);
    structBrick(131, 9, 1, 1);

    structBrick(129, 5, 2, 1);

    structBrick(168, 5, 2, 1);
    struckBlockQ(170, 5, 1);
    structBrick(171, 5, 1, 1);

    map[101][5]->setSpawnStar(true);

    // ----- BRICK -----

    // ----- PIPES -----

    structPipe(28, 2, 1);
    structPipe(38, 2, 2);
    structPipe(46, 2, 3);
    structPipe(57, 2, 3);
    structPipe(163, 2, 1);
    structPipe(179, 2, 1);

    // ----- PIPES -----

    // ----- END

    structEnd(198, 3, 9);
    structCastleSmall(202, 2);

    // ----- MAP 1_1_2 -----

    levelType = 1;

    structGND(240, 0, 17, 2);

    structBrick(240, 2, 1, 11);
    structBrick(244, 2, 7, 3);
    structBrick(244, 12, 7, 1);

    structPipeVertical(255, 2, 10);
    structPipeHorizontal(253, 2, 1);

    structCoins(244, 5, 7, 1);
    structCoins(244, 7, 7, 1);
    structCoins(245, 9, 5, 1);

    // ----- END LEVEL

    levelType = 0;
}

void Map::loadLVL_1_2()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 330;
    mapHeight = 25;
    levelType = 1;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    // ---------- LOAD LISTS ----------

    // ----- MINIONS
    loadMinionsLVL_1_2();

    // ----- PIPEEVENTS
    loadPipeEventsLVL_1_2();

    platform.add(new Platform(6,
                              0,
                              139 * Grid::TileSize + Grid::HalfTile,
                              139 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              139 * Grid::TileSize + Grid::HalfTile,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(6,
                              0,
                              139 * Grid::TileSize + Grid::HalfTile,
                              139 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              139 * Grid::TileSize + Grid::HalfTile,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    platform.add(new Platform(6,
                              1,
                              154 * Grid::TileSize + Grid::HalfTile,
                              154 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              154 * Grid::TileSize + Grid::HalfTile,
                              10 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              1,
                              154 * Grid::TileSize + Grid::HalfTile,
                              154 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              154 * Grid::TileSize + Grid::HalfTile,
                              2 * Grid::TileSize,
                              true));

    levelText.add(new LevelText({178 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize},
                                "WELCOME TO WARP ZONEz"));

    levelText.add(new LevelText({178 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "4"));
    levelText.add(new LevelText({182 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "3"));
    levelText.add(new LevelText({186 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "2"));

    // ----- GND -----

    structGND(0, 0, 80, 2);

    structGND(83, 0, 37, 2);

    structGND(122, 0, 2, 2);

    structGND(126, 0, 12, 2);

    structGND(145, 0, 8, 2);

    structGND(160, 0, 43, 2);

    // ----- GND -----

    // ----- Brick -----

    structBrick(0, 2, 1, 11);
    structBrick(122, 2, 2, 3);

    structBrick(6, 12, 132, 1);

    structBrick(29, 6, 1, 1);
    map[29][6]->setNumOfUse(10);

    structBrick(39, 5, 1, 3);
    structBrick(40, 5, 1, 1);
    structBrick(41, 5, 1, 3);
    structBrick(42, 7, 2, 1);
    structBrick(44, 5, 1, 3);
    structBrick(45, 5, 1, 1);
    structBrick(46, 5, 1, 3);

    structBrick(52, 5, 2, 5);
    structBrick(54, 3, 2, 3);
    structBrick(54, 10, 2, 2);
    structBrick(58, 10, 6, 2);
    structBrick(58, 5, 6, 1);
    structBrick(62, 6, 2, 4);

    structBrick(66, 10, 4, 2);
    structBrick(67, 5, 1, 5);
    structBrick(68, 5, 1, 1);
    structBrick(69, 5, 1, 2);
    map[69][6]->setSpawnMushroom(true);

    structBrick(72, 5, 2, 5);
    map[73][6]->setNumOfUse(10);

    structBrick(76, 5, 4, 1);
    structBrick(76, 10, 4, 2);

    structBrick(84, 6, 6, 2);
    map[89][12]->setSpawnMushroom(true);
    map[89][12]->setPowerUP(false);

    structBrick(145, 6, 6, 1);
    map[150][6]->setSpawnMushroom(true);

    structBrick(160, 2, 17, 3);
    structBrick(170, 5, 7, 8);
    structBrick(161, 12, 7, 1);
    structBrick(177, 12, 10, 1);

    structBrick(190, 2, 13, 17);

    map[46][7]->setSpawnStar(true);

    // ----- Brick -----

    // ----- GND2 -----

    structGND2(17, 2, 1, 1);
    structGND2(19, 2, 1, 2);
    structGND2(21, 2, 1, 3);
    structGND2(23, 2, 1, 4);
    structGND2(25, 2, 1, 4);
    structGND2(27, 2, 1, 3);
    structGND2(31, 2, 1, 3);
    structGND2(33, 2, 1, 2);

    structGND2(133, 2, 4, true);
    structGND2(137, 2, 1, 4);

    // ----- GND2 -----

    // ----- BLOCKQ -----

    struckBlockQ(10, 5, 5);
    map[10][5]->setSpawnMushroom(true);

    // ----- BLOCKQ -----

    // ----- PIPES -----

    structPipe(103, 2, 2);
    structPipe(109, 2, 3);
    structPipe(115, 2, 1);

    structPipeVertical(168, 5, 7);
    structPipeHorizontal(166, 5, 1);

    structPipe(178, 2, 2);
    structPipe(182, 2, 2);
    structPipe(186, 2, 2);

    // ----- PIPES -----

    // ----- COIN -----

    structCoins(40, 6, 1, 1);
    structCoins(41, 9, 4, 1);
    structCoins(45, 6, 1, 1);
    structCoins(58, 6, 4, 1);
    structCoins(68, 6, 1, 1);

    structCoins(84, 9, 6, 1);

    // ----- MAP 1-1-2

    levelType = 0;

    structGND(210, 0, 24, 2);

    structCastleSmall(210, 2);

    structCloud(213, 10, 2);
    structCloud(219, 6, 1);
    structCloud(228, 11, 2);

    structPipe(222, 2, 3);
    structPipeHorizontal(220, 2, 1);

    // ----- MAP 1-1-2
    // ----- MAP 1-1-3

    levelType = 1;

    structGND(240, 0, 17, 2);

    structBrick(240, 2, 1, 11);
    structBrick(243, 5, 10, 1);
    structBrick(243, 9, 10, 4);
    structBrick(253, 4, 2, 9);

    map[252][5]->setNumOfUse(10);

    structCoins(243, 2, 9, 1);
    structCoins(244, 6, 8, 1);

    structPipeVertical(255, 2, 10);
    structPipeHorizontal(253, 2, 1);

    // ----- MAP 1-1-3
    // ----- MAP 1-1-4

    levelType = 0;

    structCloud(285, 11, 2);
    structCloud(305, 10, 1);
    structCloud(316, 11, 1);

    structGrass(310, 2, 1);
    structGrass(320, 2, 1);

    structBush(297, 2, 2);
    structBush(313, 2, 1);

    structGND(281, 0, 42, 2);

    structPipe(284, 2, 1);

    structGND2(286, 2, 8, true);
    structGND2(294, 2, 1, 8);

    structGND2(303, 2, 1, 1);
    structEnd(303, 3, 9);

    structCastleSmall(307, 2);

    // ----- MAP 1-1-4

    // ----- END

    levelType = 1;
}

void Map::loadLVL_1_3()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 270;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_1_3();

    // ---------- LOAD LISTS ----------

    platform.add(new Platform(6,
                              2,
                              55 * Grid::TileSize,
                              55 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              state.gameHeight - Grid::TileSize,
                              55 * Grid::TileSize,
                              (float) state.gameHeight - Grid::TileSize,
                              true));

    platform.add(new Platform(6,
                              3,
                              83 * Grid::TileSize - Grid::HalfTile,
                              86 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              83 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true));

    platform.add(new Platform(6,
                              3,
                              91 * Grid::TileSize - Grid::HalfTile,
                              93 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              93 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              false));

    platform.add(new Platform(6,
                              3,
                              127 * Grid::TileSize - Grid::HalfTile,
                              131 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              127 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    // ----- CLOUDS

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(11, 18, 2);
    structCloud(18, 11, 2);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);
    structCloud(162, 11, 2);

    // ----- GND

    structGND(0, 0, 16, 2);
    structGND(129, 0, 47, 2);
    // ----- T

    structT(18, 0, 4, 3);
    structT(24, 0, 8, 6);
    structT(26, 6, 5, 4);
    structT(32, 0, 3, 3);
    structT(35, 0, 5, 7);
    structT(40, 0, 7, 11);
    structT(50, 0, 4, 2);
    structT(59, 0, 5, 2);
    structT(60, 2, 4, 8);
    structT(50, 0, 4, 2);
    structT(65, 0, 5, 2);
    structT(70, 0, 3, 6);
    structT(76, 0, 6, 9);
    structT(98, 0, 4, 4);
    structT(104, 0, 8, 8);
    structT(113, 0, 3, 2);
    structT(116, 0, 4, 6);
    structT(122, 0, 4, 6);

    // ----- GND2

    struckBlockQ(59, 4, 1);
    map[59][4]->setSpawnMushroom(true);

    structGND2(138, 2, 2, 4);
    structGND2(140, 2, 2, 6);
    structGND2(142, 2, 2, 8);

    // ----- COINS

    structCoins(27, 10, 3, 1);
    structCoins(33, 3, 1, 1);
    structCoins(37, 12, 2, 1);
    structCoins(50, 8, 2, 1);
    structCoins(60, 10, 4, 1);
    structCoins(85, 9, 2, 1);
    structCoins(93, 10, 2, 1);
    structCoins(97, 10, 2, 1);
    structCoins(113, 2, 3, 1);
    structCoins(120, 9, 2, 1);

    // ----- END

    structGND2(152, 2, 1, 1);
    structEnd(152, 3, 9);

    // ----- CASTLE

    structCastleSmall(0, 2);
    structCastleBig(155, 2);
    structCastleWall(164, 2, 12, 6);

    levelType = 0;
}

void Map::loadLVL_1_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 180;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_1_4();

    platform.add(new Platform(4,
                              3,
                              136 * Grid::TileSize - Grid::HalfTile,
                              138 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              136 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    structGND(0, 0, 3, 8);
    structGND(3, 0, 1, 7);
    structGND(4, 0, 1, 6);
    structGND(5, 0, 8, 5);
    structGND(15, 0, 11, 5);
    structGND(29, 0, 3, 5);
    structGND(35, 0, 37, 6);
    structGND(72, 0, 32, 5);
    structGND(104, 0, 24, 2);
    structGND(116, 2, 4, 3);
    structGND(123, 2, 5, 3);
    structGND(141, 0, 3, 6);
    structGND(144, 0, 19, 2);

    structGND(0, 10, 24, 3);
    structGND(23, 9, 1, 4);
    structGND(24, 12, 13, 1);
    structGND(37, 9, 35, 4);
    structGND(72, 12, 91, 1);
    structGND(80, 11, 1, 1);
    structGND(88, 11, 1, 1);
    structGND(97, 10, 7, 2);
    structGND(123, 10, 5, 2);
    structGND(142, 9, 2, 3);

    structBridge(128, 4, 13);

    structLava(13, 0, 2, 3);
    structLava(26, 0, 3, 2);
    structLava(32, 0, 3, 2);
    structLava(128, 0, 13, 2);

    map[23][8]->setBlockID(56);
    map[37][8]->setBlockID(56);
    map[80][10]->setBlockID(56);
    map[92][5]->setBlockID(56);

    map[30][4]->setBlockID(56);
    map[49][8]->setBlockID(56);
    map[60][8]->setBlockID(56);
    map[67][8]->setBlockID(56);
    map[76][5]->setBlockID(56);
    map[84][5]->setBlockID(56);
    map[88][10]->setBlockID(56);

    struckBlockQ(30, 8, 1);
    map[30][8]->setSpawnMushroom(true);

    struckBlockQ2(106, 5, 1);
    struckBlockQ2(109, 5, 1);
    struckBlockQ2(112, 5, 1);
    struckBlockQ2(107, 9, 1);
    struckBlockQ2(110, 9, 1);
    struckBlockQ2(113, 9, 1);

    levelType = 3;
}

void Map::loadLVL_2_1()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 365;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    structGND(0, 0, 92, 2);
    structGND(96, 0, 10, 2);
    structGND(109, 0, 30, 2);
    structGND(142, 0, 10, 2);
    structGND(154, 0, 70, 2);

    loadMinionsLVL_2_1();
    loadPipeEventsLVL_2_1();

    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);

    structFence(14, 2, 4);
    structFence(38, 2, 2);
    structFence(41, 2, 1);
    structFence(62, 2, 4);
    structFence(86, 2, 2);
    structFence(89, 2, 1);
    structFence(110, 2, 4);
    structFence(134, 2, 2);
    structFence(137, 2, 1);
    structFence(158, 2, 4);
    structFence(182, 2, 2);
    structFence(185, 2, 1);
    structFence(209, 2, 1);

    structPipe(46, 2, 3);
    structPipe(74, 2, 3);
    structPipe(103, 2, 3);
    structPipe(115, 2, 1);
    structPipe(122, 2, 3);
    structPipe(126, 2, 2);
    structPipe(130, 2, 4);
    structPipe(176, 2, 2);

    structCastleBig(-2, 2);

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(109, 2, 1, true);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(155, 2, 1, false);
    structTree(157, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(184, 2, 1, false);
    structTree(187, 2, 1, true);
    structTree(203, 2, 1, false);
    structTree(213, 2, 1, true);
    structTree(215, 2, 1, false);
    structTree(216, 2, 1, false);

    structBrick(15, 5, 3, 1);
    structBrick(28, 9, 4, 1);
    structBrick(68, 5, 1, 1);
    structBrick(69, 9, 4, 1);
    structBrick(81, 9, 5, 1);
    structBrick(92, 9, 4, 1);
    structBrick(125, 9, 4, 1);
    structBrick(161, 5, 1, 1);
    map[161][5]->setNumOfUse(7);
    structBrick(164, 9, 5, 1);
    structBrick(172, 9, 1, 1);
    structBrick(185, 5, 2, 1);

    map[69][9]->setSpawnStar(true);

    map[16][5]->setSpawnMushroom(true);
    map[28][9]->setSpawnMushroom(true);
    map[28][9]->setPowerUP(false);
    map[53][5]->setSpawnMushroom(true);
    map[125][9]->setSpawnMushroom(true);
    map[172][9]->setSpawnMushroom(true);

    struckBlockQ(53, 5, 5);
    struckBlockQ(53, 9, 5);
    struckBlockQ(79, 5, 4);
    struckBlockQ(85, 5, 3);
    struckBlockQ(170, 5, 1);

    struckBlockQ2(28, 5, 1);
    struckBlockQ2(186, 9, 1);

    structGND2(20, 2, 5, true);
    structGND2(34, 2, 1, 4);
    structGND2(35, 2, 1, 2);
    structGND2(154, 2, 1, 3);
    structGND2(190, 2, 2, 10);

    structGND2(200, 2, 1, 1);
    structEnd(200, 3, 9);
    structCastleSmall(204, 2);

    // -- MAP 2-1-2

    levelType = 1;

    structGND(230, 0, 17, 2);

    structBrick(230, 2, 1, 11);
    structBrick(234, 2, 7, 3);
    structBrick(234, 12, 7, 1);

    structPipeVertical(245, 2, 10);
    structPipeHorizontal(243, 2, 1);

    structCoins(234, 5, 7, 1);
    structCoins(234, 7, 7, 1);
    structCoins(235, 9, 5, 1);

    // -- MAP 2-1-3

    levelType = 0;

    map[83][9]->setBlockID(128);

    structBonus(270, 1, 4);
    structBonus(275, 1, 57);

    map[274][0]->setBlockID(130); // VINE
    map[274][1]->setBlockID(83);

    structCoins(285, 8, 16, 1);
    structCoins(302, 10, 3, 1);
    structCoins(306, 9, 16, 1);
    structCoins(323, 10, 3, 1);
    structCoins(333, 2, 3, 1);

    structBonusEnd(332);

    platform.add(new Platform(6,
                              4,
                              286 * Grid::TileSize + Grid::HalfTile,
                              335 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              286 * 32.0f + Grid::HalfTile,
                              (float)state.gameHeight - 16.0f - 4 * Grid::TileSize,
                              true));

    // -- BONUS END

    levelType = 0;
}

void Map::loadLVL_2_2()
{
    clearMap();

    mapWidth = 320;
    mapHeight = 25;
    levelType = 2;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_2_2();
    loadPipeEventsLVL_2_2();

    underWater = true;

    structWater(0, 0, 200, 13);

    structGND(0, 0, 66, 2);
    structGND(71, 0, 60, 2);
    structGND(140, 0, 17, 2);
    structGND(164, 0, 38, 2);

    structGND(64, 2, 1, 3);
    structGND(65, 2, 1, 5);
    structGND(71, 2, 1, 5);
    structGND(72, 2, 1, 3);

    structGND(78, 2, 2, 3);
    structGND(78, 10, 2, 3);
    structGND(82, 9, 3, 1);

    structGND(129, 2, 1, 4);
    structGND(130, 2, 1, 2);
    structGND(141, 2, 1, 4);
    structGND(140, 2, 1, 2);

    structGND(131, 10, 1, 3);
    structGND(132, 10, 8, 1);

    structGND(18, 5, 3, 1);
    structGND(42, 5, 2, 1);
    structGND(102, 5, 2, 1);
    structGND(115, 6, 2, 1);

    structGND(156, 2, 1, 8);
    structGND(157, 9, 2, 1);
    structGND(164, 2, 1, 8);
    structGND(162, 9, 2, 1);

    structGND(172, 5, 5, 1);
    structGND(172, 9, 5, 1);
    structGND(180, 5, 4, 1);
    structGND(180, 9, 4, 1);

    structCoins(14, 2, 2, 1);
    structCoins(27, 9, 3, 1);
    structCoins(36, 2, 3, 1);
    structCoins(67, 4, 3, 1);
    structCoins(101, 3, 3, 1);
    structCoins(113, 8, 3, 1);
    structCoins(133, 3, 1, 1);
    structCoins(134, 2, 3, 1);
    structCoins(137, 3, 1, 1);
    structCoins(159, 5, 3, 1);
    structCoins(159, 2, 3, 1);

    structUW1(11, 2, 1, 3);
    structUW1(33, 2, 1, 5);
    structUW1(42, 6, 1, 2);
    structUW1(50, 2, 1, 4);
    structUW1(83, 10, 1, 2);
    structUW1(89, 2, 1, 3);
    structUW1(102, 6, 1, 4);
    structUW1(120, 2, 1, 4);
    structUW1(147, 2, 1, 2);
    structUW1(149, 2, 1, 3);
    structUW1(173, 10, 1, 2);

    structPipeHorizontal(189, 6, 1);

    structGND(185, 2, 17, 1);
    structGND(186, 3, 16, 1);
    structGND(187, 4, 15, 1);
    structGND(188, 5, 14, 1);
    structGND(190, 6, 12, 3);
    structGND(188, 9, 14, 4);

    // -- MAP 2-2-2

    levelType = 0;

    structGND(220, 0, 24, 2);

    structCastleSmall(220, 2);

    structCloud(223, 10, 2);
    structCloud(229, 6, 1);
    structCloud(238, 11, 2);

    structPipe(232, 2, 3);
    structPipeHorizontal(230, 2, 1);

    // -- MAP 2-2-3

    structCloud(275, 11, 2);
    structCloud(295, 10, 1);
    structCloud(306, 11, 1);

    structGrass(300, 2, 1);
    structGrass(310, 2, 1);

    structBush(287, 2, 2);
    structBush(303, 2, 1);

    structGND(271, 0, 42, 2);

    structPipe(274, 2, 1);

    structGND2(276, 2, 8, true);
    structGND2(284, 2, 1, 8);

    structGND2(293, 2, 1, 1);
    structEnd(293, 3, 9);

    structCastleSmall(297, 2);

    // -- END

    levelType = 2;
}

void Map::loadLVL_2_3()
{
    clearMap();

    mapWidth = 250;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_2_3();

    structGND(0, 0, 7, 2);
    structGND(207, 0, 43, 2);

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(18, 11, 2);
    structCloud(28, 2, 1);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(105, 6, 1);
    structCloud(114, 11, 2);
    structCloud(124, 2, 1);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);
    structCloud(162, 11, 2);
    structCloud(172, 2, 1);
    structCloud(179, 6, 1);
    structCloud(182, 7, 1);
    structCloud(190, 2, 1);
    structCloud(195, 10, 2);
    structCloud(201, 6, 1);
    structCloud(210, 11, 2);
    structCloud(220, 2, 1);
    structCloud(227, 6, 1);
    structCloud(239, 9, 2);

    structT(8, 0, 8, 2);
    structGND2(10, 2, 3, true);
    structGND2(13, 2, 2, 3);

    structBridge2(15, 4, 16);
    structBridge2(32, 4, 15);
    structBridge2(48, 4, 15);
    structBridge2(69, 4, 10);
    structBridge2(85, 4, 10);
    structBridge2(100, 5, 5);

    structT(112, 0, 8, 2);

    structBridge2(122, 4, 3);
    structBridge2(128, 4, 15);
    structBridge2(147, 2, 8);
    structBridge2(160, 4, 8);

    structBridge2(171, 4, 2);
    structBridge2(175, 4, 2);
    structBridge2(179, 4, 2);

    structBridge2(184, 4, 9);

    structGND2(31, 0, 1, 5);
    structGND2(47, 0, 1, 5);
    structGND2(63, 0, 1, 5);
    structGND2(68, 0, 1, 5);
    structGND2(79, 0, 1, 5);
    structGND2(84, 0, 1, 5);
    structGND2(95, 0, 1, 5);
    structGND2(99, 0, 1, 6);
    structGND2(105, 0, 1, 6);
    structGND2(127, 0, 1, 5);
    structGND2(143, 0, 1, 5);
    structGND2(146, 0, 1, 3);
    structGND2(155, 0, 1, 3);
    structGND2(159, 0, 1, 5);
    structGND2(168, 0, 1, 5);
    structGND2(183, 0, 1, 5);

    structT(192, 0, 13, 2);

    structGND2(193, 2, 1, 3);
    structGND2(194, 2, 3, false);

    structGND2(208, 2, 8, true);
    structGND2(216, 2, 1, 8);

    structCoins(36, 9, 4, 1);
    structCoins(55, 9, 1, 1);
    structCoins(57, 9, 1, 1);
    structCoins(59, 9, 1, 1);
    structCoins(56, 8, 1, 1);
    structCoins(58, 8, 1, 1);
    structCoins(72, 9, 1, 1);
    structCoins(73, 10, 2, 1);
    structCoins(75, 9, 1, 1);
    structCoins(97, 9, 3, 1);
    structCoins(108, 9, 3, 1);
    structCoins(133, 9, 6, 1);
    structCoins(149, 6, 4, 1);
    structCoins(173, 8, 6, 1);

    struckBlockQ(102, 9, 1);
    map[102][9]->setSpawnMushroom(true);

    structCastleSmall(0, 2);

    structGND2(225, 2, 1, 1);
    structEnd(225, 3, 9);

    structCastleBig(228, 2);
    structCastleWall(237, 2, 13, 6);

    // -- END

    levelType = 0;
}

void Map::loadLVL_2_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 190;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------
    createMap();

    // ----- MINIONS
    loadMinionsLVL_2_4();

    platform.add(new Platform(3,
                              1,
                              85 * Grid::TileSize + 24,
                              85 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              85 * Grid::TileSize + 24,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(3,
                              1,
                              85 * Grid::TileSize + 24,
                              85 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              85 * Grid::TileSize + 24,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    platform.add(new Platform(3,
                              0,
                              88 * Grid::TileSize + 24,
                              88 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              88 * Grid::TileSize + 24,
                              10 * Grid::TileSize,
                              true));
    platform.add(new Platform(3,
                              0,
                              88 * Grid::TileSize + 24,
                              88 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              88 * Grid::TileSize + 24,
                              2 * Grid::TileSize,
                              true));

    platform.add(new Platform(4,
                              3,
                              136 * Grid::TileSize - Grid::HalfTile,
                              138 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              136 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    structGND(32, 0, 52, 2);
    structGND(92, 0, 17, 2);
    structGND(115, 0, 13, 2);
    structGND(141, 0, 40, 2);

    structGND(0, 0, 16, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 7, 3, 1);
    structGND(18, 5, 2, 1);
    structGND(22, 7, 3, 1);
    structGND(27, 5, 2, 1);

    structGND(32, 2, 2, 3);
    structGND(37, 5, 37, 1);
    structGND(80, 2, 4, 3);
    structGND(92, 2, 7, 3);
    structGND(108, 2, 1, 3);
    structGND(111, 0, 2, 5);
    structGND(115, 2, 5, 3);
    structGND(122, 2, 2, 3);
    structGND(126, 2, 2, 3);
    structGND(141, 2, 3, 4);

    structGND(0, 10, 16, 3);
    structGND(34, 9, 49, 4);
    structGND(93, 10, 6, 3);
    structGND(115, 10, 13, 3);
    structGND(128, 12, 42, 1);
    structGND(142, 9, 2, 3);

    map[23][7]->setBlockID(56);
    map[43][1]->setBlockID(56);
    map[49][5]->setBlockID(56);
    map[55][9]->setBlockID(56);
    map[55][1]->setBlockID(56);
    map[61][5]->setBlockID(56);
    map[67][1]->setBlockID(56);
    map[73][5]->setBlockID(56);
    map[82][8]->setBlockID(56);
    map[92][4]->setBlockID(56);
    map[103][3]->setBlockID(56);

    structCoins(102, 2, 3, 1);
    structCoins(102, 6, 3, 1);

    struckBlockQ(23, 11, 1);
    map[23][11]->setSpawnMushroom(true);

    structBridge(128, 4, 13);

    structBrick(128, 9, 6, 1);

    structLava(16, 0, 16, 2);
    structLava(109, 0, 2, 2);
    structLava(113, 0, 2, 2);
    structLava(128, 0, 13, 2);

    structPlatformLine(86);
    structPlatformLine(89);

    levelType = 3;
}

void Map::loadLVL_3_1()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 375;
    mapHeight = 25;
    levelType = 4;
    mapTime = 400;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_3_1();
    loadPipeEventsLVL_3_1();

    structGND(0, 0, 45, 2);
    structGND(48, 0, 29, 2);
    structGND(85, 0, 1, 2);
    structGND(88, 0, 40, 2);
    structGND(132, 0, 10, 2);
    structGND(144, 0, 33, 2);
    structGND(180, 0, 42, 2);

    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);

    structCastleBig(-2, 2);

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(24, 2, 1, false);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(109, 2, 1, true);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(155, 2, 1, false);
    structTree(157, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(203, 2, 1, false);
    structTree(213, 2, 1, true);
    structTree(215, 2, 1, false);
    structTree(216, 2, 1, false);

    structFence(14, 2, 4);
    structFence(41, 2, 1);
    structFence(62, 2, 4);
    structFence(110, 2, 4);
    structFence(134, 2, 2);
    structFence(158, 2, 4);
    structFence(182, 2, 1);
    structFence(209, 2, 1);

    structGND2(73, 2, 4, true);
    structBridge2(77, 5, 8);
    structGND2(85, 2, 1, 4);
    structGND2(88, 2, 1, 4);
    structGND2(89, 2, 1, 2);

    structWater(77, 0, 8, 3);
    structWater(86, 0, 2, 3);

    structGND2(136, 2, 6, true);

    structGND2(174, 2, 1, 3);
    structGND2(175, 2, 1, 6);

    structGND2(183, 2, 8, true);
    structGND2(191, 2, 1, 8);

    structPipe(32, 2, 2);
    structPipe(38, 2, 3);
    structPipe(57, 2, 2);
    structPipe(67, 2, 1);
    structPipe(103, 2, 3);

    structBrick(26, 5, 3, 1);
    structBrick(61, 5, 1, 1);
    structBrick(90, 9, 3, 1);
    map[90][9]->setSpawnStar(true);
    structBrick(111, 5, 12, 1);
    structBrick(111, 9, 11, 1);
    structBrick(129, 6, 3, 1);
    structBrick(129, 9, 3, 1);
    structBrick(150, 5, 3, 1);
    structBrick(155, 5, 3, 1);
    structBrick(150, 9, 3, 1);
    structBrick(155, 9, 3, 1);
    structBrick(166, 5, 5, 1);
    map[167][5]->setNumOfUse(8);

    struckBlockQ(16, 5, 1);
    struckBlockQ(19, 6, 1);
    struckBlockQ(22, 6, 1);
    map[22][6]->setSpawnMushroom(true);
    struckBlockQ(113, 9, 1);
    struckBlockQ(117, 9, 1);
    map[117][9]->setSpawnMushroom(true);
    struckBlockQ(151, 5, 1);
    struckBlockQ(156, 5, 1);
    struckBlockQ(151, 9, 1);
    struckBlockQ(156, 9, 1);
    map[156][5]->setSpawnMushroom(true);

    struckBlockQ2(82, 9, 1);
    map[82][9]->setSpawnMushroom(true);
    map[82][9]->setPowerUP(false);

    structGND2(200, 2, 1, 1);
    structEnd(200, 3, 9);

    structCastleSmall(204, 2);

    // -- MAP 3-1-2

    levelType = 1;

    structGND(240, 0, 17, 2);

    structBrick(240, 2, 1, 11);

    structBrick(243, 6, 1, 2);
    structBrick(243, 8, 2, 1);
    structBrick(243, 9, 3, 1);

    structBrick(252, 6, 1, 2);
    structBrick(251, 8, 2, 1);
    structBrick(250, 9, 3, 1);

    structBrick(244, 5, 1, 1);
    structBrick(245, 6, 1, 1);
    structBrick(246, 7, 1, 1);

    structBrick(251, 5, 1, 1);
    structBrick(250, 6, 1, 1);
    structBrick(249, 7, 1, 1);

    structBrick(247, 8, 2, 2);

    structCoins(244, 6, 1, 1);
    structCoins(245, 7, 1, 1);
    structCoins(246, 8, 1, 1);

    structCoins(251, 6, 1, 1);
    structCoins(250, 7, 1, 1);
    structCoins(249, 8, 1, 1);

    structCoins(246, 10, 4, 1);
    structCoins(247, 11, 2, 1);

    map[245][9]->setSpawnMushroom(true);

    structPipeVertical(255, 2, 10);
    structPipeHorizontal(253, 2, 1);

    // -- MAP 3-1-3 BONUS

    levelType = 4;

    map[131][9]->setBlockID(128);

    structBonus(270, 1, 4);
    map[274][0]->setBlockID(131); // VINE
    map[274][1]->setBlockID(83);
    structBonus(275, 1, 78);

    structBonus(301, 6, 1);
    structBonus(320, 6, 1);
    structBonus(320, 7, 1);
    structBonus(331, 6, 1);
    structBonus(331, 7, 1);
    structBonus(337, 8, 2);
    structBonus(341, 8, 1);
    structBonus(343, 8, 1);
    structBonus(345, 8, 1);
    structBonus(347, 8, 1);
    structBonus(349, 8, 1);

    structCoins(284, 8, 16, 1);
    structCoins(303, 8, 16, 1);
    structCoins(322, 9, 8, 1);
    structCoins(341, 9, 10, 1);
    structCoins(355, 3, 3, 1);

    structBonusEnd(353);

    platform.add(new Platform(6,
                              4,
                              286 * Grid::TileSize + Grid::HalfTile,
                              355 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              286 * 32.0f + Grid::HalfTile,
                              (float)state.gameHeight - 16.0f - 4 * Grid::TileSize,
                              true));

    // -- END

    levelType = 4;
}

void Map::loadLVL_3_2()
{
    clearMap();

    mapWidth = 230;
    mapHeight = 25;
    levelType = 4;
    mapTime = 300;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_3_2();

    structGND(0, 0, 80, 2);
    structGND(82, 0, 41, 2);
    structGND(125, 0, 3, 2);
    structGND(130, 0, 100, 2);

    structCloud(0, 10, 2);
    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);
    structCloud(222, 10, 1);

    structFence(14, 2, 4);
    structFence(38, 2, 2);
    structFence(41, 2, 1);
    structFence(62, 2, 4);
    structFence(86, 2, 2);
    structFence(89, 2, 1);
    structFence(110, 2, 4);
    structFence(134, 2, 2);
    structFence(137, 2, 1);
    structFence(158, 2, 4);
    structFence(182, 2, 2);
    structFence(185, 2, 1);
    structFence(206, 2, 3);

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(24, 2, 1, false);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(109, 2, 1, true);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(139, 2, 1, true);
    structTree(155, 2, 1, false);
    structTree(157, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(184, 2, 1, false);
    structTree(187, 2, 1, true);
    structTree(203, 2, 1, false);
    structTree(205, 2, 1, true);

    structGND2(49, 2, 1, 1);
    structGND2(60, 2, 1, 3);
    structGND2(75, 2, 1, 2);
    structGND2(79, 2, 1, 2);
    structGND2(126, 2, 1, 2);
    structGND2(192, 2, 8, true);
    structGND2(200, 2, 1, 8);

    structCoins(55, 5, 3, 1);
    structCoins(168, 8, 4, 1);

    struckBlockQ(60, 8, 1);
    map[60][8]->setSpawnMushroom(true);

    structBrick(77, 5, 1, 1);
    map[77][5]->setNumOfUse(8);
    structBrick(77, 9, 1, 1);
    map[77][9]->setSpawnStar(true);
    structBrick(126, 8, 1, 1);

    structPipe(169, 2, 2);

    structGND2(209, 2, 1, 1);
    structEnd(209, 3, 9);

    structCastleSmall(0, 2);
    structCastleSmall(213, 2);
}

void Map::loadLVL_3_3()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 180;
    mapHeight = 25;
    levelType = 4;
    mapTime = 300;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_3_3();

    structGND(0, 0, 16, 2);
    structGND(144, 0, 31, 2);

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(18, 11, 2);
    structCloud(28, 2, 1);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(105, 6, 1);
    structCloud(114, 11, 1);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);
    structCloud(162, 11, 2);

    structT(18, 0, 5, 5);
    structT(22, 0, 6, 8);
    structT(30, 0, 3, 2);
    structT(36, 0, 7, 3);
    structT(43, 0, 4, 6);
    structT(47, 0, 6, 8);
    structT(46, 0, 10, 4);
    structT(55, 0, 4, 12);
    structT(65, 0, 3, 8);
    structT(69, 0, 3, 8);
    structT(73, 0, 3, 8);
    structT(77, 0, 3, 11);
    structT(65, 0, 16, 2);
    structT(84, 0, 4, 4);
    structT(97, 0, 3, 6);
    structT(104, 0, 4, 10);
    structT(108, 0, 3, 8);
    structT(107, 0, 5, 4);
    structT(116, 0, 3, 2);
    structT(119, 0, 12, 5);

    structCoins(31, 2, 2, 1);
    structCoins(37, 8, 1, 1);
    structCoins(42, 8, 3, 1);
    structCoins(52, 5, 3, 1);
    structCoins(56, 12, 2, 1);
    structCoins(66, 8, 1, 1);
    structCoins(70, 8, 1, 1);
    structCoins(74, 8, 1, 1);
    structCoins(78, 11, 1, 1);
    structCoins(81, 9, 1, 1);
    structCoins(88, 9, 1, 1);
    structCoins(90, 9, 1, 1);
    structCoins(105, 10, 2, 1);
    structCoins(108, 4, 1, 1);

    struckBlockQ(49, 11, 1);
    map[49][11]->setSpawnMushroom(true);

    structCastleSmall(0, 2);
    structCastleBig(154, 2);
    structCastleWall(163, 2, 10, 6);

    levelType = 0;

    structGND2(151, 2, 1, 1);
    structEnd(151, 3, 9);

    // -- SEESAW
    structSeeSaw(82, 12, 8);

    platform.add(new Platform(6,
                              6,
                              81 * Grid::TileSize,
                              81 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              81 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              true,
                              1));
    platform.add(new Platform(6,
                              6,
                              88 * Grid::TileSize,
                              88 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              88 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true,
                              0));

    structSeeSaw(137, 12, 5);
    platform.add(new Platform(6,
                              6,
                              136 * Grid::TileSize,
                              136 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              136 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              3));
    platform.add(new Platform(6,
                              6,
                              140 * Grid::TileSize,
                              140 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              140 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true,
                              2));
    // -- SEESAW

    platform.add(new Platform(6,
                              3,
                              27 * Grid::TileSize - Grid::HalfTile,
                              30 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize,
                              27 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize,
                              false));
    platform.add(new Platform(6,
                              3,
                              30 * Grid::TileSize - Grid::HalfTile,
                              33 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              33 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              3,
                              91 * Grid::TileSize - Grid::TileSize,
                              94 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              94 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              3,
                              92 * Grid::TileSize,
                              96 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              92 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              false));
    platform.add(new Platform(6,
                              3,
                              100 * Grid::TileSize - Grid::HalfTile,
                              103 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              103 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              3,
                              129 * Grid::TileSize - Grid::HalfTile,
                              132 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              132 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              true));

    platform.add(new Platform(6,
                              5,
                              60 * Grid::TileSize,
                              60 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              60 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              true));

    levelType = 4;
}

void Map::loadLVL_3_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 225;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_3_4();

    platform.add(new Platform(4,
                              3,
                              136 * Grid::TileSize - Grid::HalfTile,
                              138 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              136 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    structGND(0, 0, 16, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 7, 3, 1);

    structGND(18, 0, 3, 5);
    structGND(23, 0, 3, 5);
    structGND(28, 0, 3, 5);
    structGND(33, 0, 2, 5);
    structGND(33, 0, 13, 2);
    structGND(53, 2, 3, 1);
    structGND(53, 10, 3, 2);
    structGND(63, 2, 3, 1);
    structGND(63, 10, 3, 2);
    structGND(79, 2, 3, 1);
    structGND(79, 10, 3, 2);
    structGND(90, 0, 6, 5);
    structGND(99, 0, 3, 5);
    structGND(105, 0, 3, 5);
    structGND(111, 10, 15, 2);
    structGND(111, 0, 5, 5);
    structGND(116, 0, 2, 2);
    structGND(118, 0, 10, 5);
    structGND(141, 0, 3, 6);
    structGND(142, 9, 2, 3);

    structGND(0, 10, 16, 3);
    structGND(16, 12, 149, 1);
    structGND(35, 10, 11, 2);
    structGND(90, 10, 6, 2);
    structGND(144, 0, 26, 2);

    structGND(48, 0, 40, 2);
    structLava(46, 0, 2, 2);
    structLava(88, 0, 2, 2);
    structLava(96, 0, 3, 2);
    structLava(102, 0, 3, 2);
    structLava(108, 0, 3, 2);

    structBrick(132, 9, 2, 3);

    structLava(128, 0, 13, 2);
    structBridge(128, 4, 13);

    map[19][3]->setBlockID(56);
    map[24][3]->setBlockID(56);
    map[29][3]->setBlockID(56);
    map[54][9]->setBlockID(56);
    map[54][3]->setBlockID(56);
    map[64][3]->setBlockID(56);
    map[64][9]->setBlockID(56);
    map[80][3]->setBlockID(56);
    map[80][9]->setBlockID(56);

    struckBlockQ(42, 5, 3);
    map[43][5]->setSpawnMushroom(true);

    structCoins(81, 8, 3, 1);
}

void Map::loadLVL_4_1()
{
    clearMap();

    mapWidth = 325;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_4_1();
    loadPipeEventsLVL_4_1();

    structGND(0, 0, 32, 2);
    structGND(34, 0, 44, 2);
    structGND(82, 0, 67, 2);
    structGND(151, 0, 23, 2);
    structGND(177, 0, 3, 2);
    structGND(182, 0, 8, 2);
    structGND(192, 0, 58, 2);

    structCloud(8, 10, 1);
    structCloud(19, 11, 1);
    structCloud(27, 10, 3);
    structCloud(36, 11, 2);
    structCloud(56, 10, 1);
    structCloud(67, 11, 1);
    structCloud(75, 10, 3);
    structCloud(85, 11, 2);
    structCloud(104, 10, 1);
    structCloud(115, 11, 1);
    structCloud(123, 10, 3);
    structCloud(132, 11, 2);
    structCloud(152, 10, 1);
    structCloud(163, 11, 1);
    structCloud(171, 10, 3);
    structCloud(180, 11, 2);
    structCloud(200, 10, 1);
    structCloud(211, 11, 1);
    structCloud(219, 10, 3);
    structCloud(228, 11, 2);

    structGrass(11, 2, 3);
    structGrass(23, 2, 1);
    structGrass(41, 2, 2);
    structGrass(59, 2, 3);
    structGrass(71, 2, 1);
    structGrass(89, 2, 2);
    structGrass(107, 2, 3);
    structGrass(119, 2, 1);
    structGrass(137, 2, 2);
    structGrass(155, 2, 3);
    structGrass(167, 2, 1);
    structGrass(185, 2, 2);
    structGrass(203, 2, 3);
    structGrass(215, 2, 1);
    structGrass(233, 2, 2);

    structBush(16, 2, 1);
    structBush(48, 2, 2);
    structBush(64, 2, 1);
    structBush(96, 2, 2);
    structBush(112, 2, 1);
    structBush(144, 2, 2);
    structBush(160, 2, 1);
    structBush(192, 2, 2);

    structPipe(21, 2, 2);
    structPipe(116, 2, 3);
    structPipe(132, 2, 3);
    structPipe(163, 2, 1);

    struckBlockQ(25, 5, 1);
    map[25][5]->setSpawnMushroom(true);
    struckBlockQ(25, 9, 1);

    struckBlockQ(64, 5, 1);
    struckBlockQ(64, 9, 1);
    struckBlockQ(66, 5, 1);
    struckBlockQ(66, 9, 1);

    struckBlockQ(90, 5, 4);

    struckBlockQ2(92, 9, 1);
    map[92][9]->setSpawnMushroom(true);
    map[92][9]->setPowerUP(false);

    struckBlockQ(146, 5, 3);
    struckBlockQ(151, 5, 3);
    struckBlockQ(148, 9, 4);
    map[148][5]->setSpawnMushroom(true);

    structBrick(149, 5, 2, 1);
    structBrick(220, 5, 1, 1);
    map[220][5]->setNumOfUse(6);

    structCoins(41, 5, 1, 1);
    structCoins(42, 6, 2, 1);
    structCoins(44, 5, 1, 1);
    structCoins(105, 8, 4, 1);
    structCoins(119, 8, 4, 1);
    structCoins(135, 8, 4, 1);

    structGND2(103, 2, 1, 3);
    structGND2(189, 2, 1, 3);
    structGND2(208, 2, 8, true);
    structGND2(216, 2, 1, 8);

    structCastleBig(-2, 2);
    structCastleSmall(229, 2);

    structGND2(225, 2, 1, 1);
    structEnd(225, 3, 9);

    // -- MAP 4-1-2

    levelType = 1;

    structGND(250, 0, 17, 2);

    structBrick(250, 2, 1, 11);
    structBrick(253, 3, 1, 3);
    structBrick(260, 3, 1, 3);
    structBrick(254, 5, 6, 1);
    structBrick(253, 12, 12, 1);

    structCoins(253, 2, 10, 1);
    structCoins(253, 6, 8, 1);

    structBrick(263, 5, 1, 1);
    map[263][5]->setSpawnMushroom(true);

    structPipeVertical(265, 2, 10);
    structPipeHorizontal(263, 2, 1);

    // -- END

    levelType = 0;
}

void Map::loadLVL_4_2()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 435;
    mapHeight = 25;
    levelType = 1;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    // ---------- LOAD LISTS ----------

    // ----- MINIONS
    loadMinionsLVL_4_2();

    // ----- PIPEEVENTS
    loadPipeEventsLVL_4_2();

    structGND(0, 0, 11, 2);
    structGND(13, 0, 2, 2);
    structGND(17, 0, 1, 2);
    structGND(21, 0, 36, 2);
    structGND(63, 0, 42, 2);
    structGND(107, 0, 2, 2);
    structGND(111, 0, 2, 2);
    structGND(119, 0, 4, 2);
    structGND(129, 0, 15, 2);
    structGND(146, 0, 9, 2);
    structGND(160, 0, 23, 2);
    structGND(185, 0, 49, 2);

    structBrick(0, 2, 1, 11);
    structBrick(6, 12, 14, 1);
    structBrick(22, 3, 5, 3);
    structBrick(27, 5, 2, 1);
    map[28][5]->setSpawnMushroom(true);
    structBrick(30, 2, 18, 4);
    structBrick(20, 9, 28, 4);
    structBrick(48, 12, 9, 1);
    map[43][10]->setNumOfUse(8);
    map[77][5]->setNumOfUse(6);
    map[81][5]->setSpawnStar(true);
    structBrick(65, 9, 2, 1);
    map[64][9]->setBlockID(129);
    structBrick(76, 5, 2, 1);
    structBrick(80, 5, 2, 1);
    structBrick(87, 6, 1, 1);
    structBrick(119, 5, 4, 1);
    structBrick(119, 9, 3, 1);
    structBrick(119, 12, 4, 1);
    structBrick(67, 12, 45, 1);
    structBrick(128, 12, 27, 1);
    structBrick(161, 5, 11, 1);
    map[161][5]->setSpawnMushroom(true);
    map[120][9]->setSpawnMushroom(true);
    structBrick(160, 7, 1, 6);
    structBrick(161, 9, 15, 4);
    structBrick(176, 12, 13, 1);
    structBrick(185, 2, 6, 3);
    structBrick(191, 2, 18, 11);
    structBrick(209, 12, 10, 1);
    structBrick(222, 2, 12, 18);

    struckBlockQ2(63, 6, 1);
    struckBlockQ2(64, 7, 1);
    struckBlockQ2(65, 6, 1);
    struckBlockQ2(66, 5, 1);

    struckBlockQ(50, 5, 2);
    struckBlockQ(54, 5, 3);
    struckBlockQ(50, 9, 2);
    map[55][5]->setSpawnMushroom(true);

    structGND2(103, 2, 1, 2);
    structGND2(104, 2, 1, 3);
    structGND2(111, 2, 2, 3);
    structGND2(152, 2, 3, true);
    structGND2(173, 2, 4, true);

    structPipe(72, 2, 2);
    structPipe(78, 2, 6);
    structPipe(84, 2, 2);
    structPipe(89, 2, 2);
    structPipe(107, 2, 3);
    structPipe(131, 2, 1);
    structPipe(138, 2, 2);
    structPipe(142, 2, 3);
    structPipe(180, 2, 6);
    structPipe(214, 2, 2);

    structPipeVertical(189, 5, 7);
    structPipeHorizontal(187, 5, 1);

    structCoins(27, 2, 3, 1);
    structCoins(162, 6, 10, 1);

    platform.add(new Platform(6,
                              0,
                              58 * Grid::TileSize + Grid::HalfTile,
                              58 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              58 * Grid::TileSize + Grid::HalfTile,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(6,
                              0,
                              58 * Grid::TileSize + Grid::HalfTile,
                              58 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              58 * Grid::TileSize + Grid::HalfTile,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    platform.add(new Platform(6,
                              0,
                              114 * Grid::TileSize + Grid::HalfTile,
                              114 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              114 * Grid::TileSize + Grid::HalfTile,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(6,
                              0,
                              114 * Grid::TileSize + Grid::HalfTile,
                              114 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              114 * Grid::TileSize + Grid::HalfTile,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    platform.add(new Platform(6,
                              1,
                              124 * Grid::TileSize,
                              124 * Grid::TileSize,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              124 * Grid::TileSize,
                              10 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              1,
                              124 * Grid::TileSize,
                              124 * Grid::TileSize,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              124 * Grid::TileSize,
                              2 * Grid::TileSize,
                              true));

    platform.add(new Platform(6,
                              0,
                              156 * Grid::TileSize,
                              156 * Grid::TileSize,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              156 * Grid::TileSize,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(6,
                              0,
                              156 * Grid::TileSize,
                              156 * Grid::TileSize,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              156 * Grid::TileSize,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    levelText.add(new LevelText({210 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize},
                                "WELCOME TO WARP ZONEz"));

    levelText.add(new LevelText({214 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "5"));

    // -- MAP 4-2-2

    levelType = 0;

    structGND(240, 0, 24, 2);

    structCastleSmall(240, 2);

    structCloud(243, 10, 2);
    structCloud(249, 6, 1);
    structCloud(258, 11, 2);

    structPipe(252, 2, 3);
    structPipeHorizontal(250, 2, 1);

    for (int i = 13; i < 19; i++)
    {
        map[285][i]->setBlockID(83);
    }

    // -- MAP 4-2-3

    levelType = 1;

    structGND(270, 0, 17, 2);

    structBrick(269, 2, 1, 18);
    structBrick(270, 2, 1, 11);
    structBrick(274, 7, 1, 2);
    structBrick(275, 7, 5, 1);
    structBrick(280, 7, 1, 6);
    structBrick(281, 8, 2, 1);
    structBrick(274, 12, 6, 1);

    structBrick(284, 7, 1, 1);
    map[284][7]->setNumOfUse(8);

    structCoins(275, 8, 5, 2);

    structPipeVertical(285, 2, 10);
    structPipeHorizontal(283, 2, 1);

    // -- MAP 4-2-4

    levelType = 0;

    structCloud(308, 2, 1);
    structCloud(313, 10, 2);
    structCloud(319, 6, 1);
    structCloud(328, 11, 2);
    structCloud(338, 2, 1);
    structCloud(345, 6, 1);
    structCloud(348, 7, 1);
    structCloud(361, 10, 2);
    structCloud(367, 6, 1);

    structGND(310, 0, 4, 2);
    structGND(315, 0, 59, 2);

    structTMush(322, 2, 3, 4);
    structTMush(326, 2, 3, 8);
    structTMush(328, 2, 3, 2);
    structTMush(332, 2, 3, 8);
    structTMush(332, 2, 5, 2);
    structTMush(336, 2, 3, 6);
    structTMush(340, 2, 5, 9);
    structTMush(341, 2, 7, 3);

    structGND2(350, 2, 9, true);
    structGND2(359, 10, 11, 1);
    structGND2(372, 2, 2, 11);

    structCoins(322, 6, 3, 1);
    structCoins(326, 10, 3, 1);
    structCoins(332, 10, 3, 1);
    structCoins(336, 8, 3, 1);
    structCoins(340, 11, 5, 1);
    structCoins(345, 5, 2, 1);

    levelText.add(new LevelText({360 * Grid::TileSize, state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize},
                                "WELCOME TO WARP ZONEz"));

    levelText.add(new LevelText({360 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "8"));
    levelText.add(new LevelText({364 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "7"));
    levelText.add(new LevelText({368 * Grid::TileSize + Grid::HalfTile, state.gameHeight - 6 * Grid::TileSize}, "6"));

    for (int i = 0; i < 19; i++)
    {
        map[374][i]->setBlockID(83);
    }

    levelType = 5;

    structPipe(360, 2, 2);
    structPipe(364, 2, 2);
    structPipe(368, 2, 2);

    map[314][0]->setBlockID(130);
    map[314][1]->setBlockID(83);

    // -- MAP 4-2-5

    levelType = 0;

    for (int i = 0; i < 19; i++)
    {
        map[390][i]->setBlockID(83);
    }

    structCloud(395, 11, 2);
    structCloud(415, 10, 1);
    structCloud(426, 11, 1);

    structGrass(420, 2, 1);
    structGrass(420, 2, 1);

    structBush(417, 2, 2);
    structBush(423, 2, 1);

    structGND(391, 0, 42, 2);

    structPipe(394, 2, 1);

    structGND2(396, 2, 8, true);
    structGND2(404, 2, 1, 8);

    structGND2(413, 2, 1, 1);
    structEnd(413, 3, 9);

    structCastleSmall(417, 2);

    // -- END

    levelType = 1;
}

void Map::loadLVL_4_3()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 170;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    // ----- MINIONS
    loadMinionsLVL_4_3();

    structGND(0, 0, 15, 2);
    structGND(141, 0, 28, 2);

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(18, 11, 2);
    structCloud(28, 2, 1);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(84, 2, 1);
    structCloud(99, 10, 2);
    structCloud(105, 6, 1);
    structCloud(114, 11, 2);
    structCloud(124, 2, 1);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);

    structTMush(16, 0, 5, 2);
    structTMush(19, 0, 5, 10);
    structTMush(23, 0, 7, 6);
    structTMush(32, 0, 3, 11);
    structTMush(39, 0, 5, 10);
    structTMush(36, 0, 7, 3);
    structTMush(44, 0, 3, 6);
    structTMush(51, 0, 3, 7);
    structTMush(67, 0, 3, 8);
    structTMush(65, 0, 5, 2);
    structTMush(70, 0, 3, 12);
    structTMush(72, 0, 3, 6);
    structTMush(74, 0, 5, 10);
    structTMush(84, 0, 3, 6);
    structTMush(99, 0, 3, 4);
    structTMush(105, 0, 3, 5);
    structTMush(113, 0, 5, 6);
    structTMush(117, 0, 3, 9);
    structTMush(121, 0, 7, 2);
    structTMush(130, 0, 5, 5);

    structCoins(20, 10, 3, 1);
    structCoins(24, 6, 5, 1);
    structCoins(38, 3, 3, 1);
    structCoins(48, 7, 1, 1);
    structCoins(57, 11, 1, 1);
    structCoins(67, 8, 3, 1);
    structCoins(73, 6, 1, 1);
    structCoins(70, 12, 3, 1);
    structCoins(96, 7, 1, 1);
    structCoins(104, 10, 1, 1);
    structCoins(113, 6, 5, 1);

    struckBlockQ(43, 12, 1);
    map[43][12]->setSpawnMushroom(true);

    // -- SEESAW
    structSeeSaw(49, 12, 8);
    platform.add(new Platform(6,
                              6,
                              48 * Grid::TileSize,
                              48 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              48 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              1));
    platform.add(new Platform(6,
                              6,
                              55 * Grid::TileSize,
                              55 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              55 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true,
                              0));

    structSeeSaw(81, 12, 9);
    platform.add(new Platform(6,
                              6,
                              80 * Grid::TileSize,
                              80 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              80 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              3));
    platform.add(new Platform(6,
                              6,
                              88 * Grid::TileSize,
                              88 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              88 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              2));

    structSeeSaw(92, 12, 6);
    platform.add(new Platform(6,
                              6,
                              91 * Grid::TileSize,
                              91 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              91 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              5));
    platform.add(new Platform(6,
                              6,
                              96 * Grid::TileSize,
                              96 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              96 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              4));

    structSeeSaw(103, 12, 7);
    platform.add(new Platform(6,
                              6,
                              102 * Grid::TileSize,
                              102 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              102 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              7));
    platform.add(new Platform(6,
                              6,
                              108 * Grid::TileSize,
                              108 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              108 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              6));
    // -- SEESAW

    platform.add(new Platform(6,
                              2,
                              58 * Grid::TileSize,
                              58 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize,
                              state.gameHeight - 64,
                              58 * Grid::TileSize,
                              (float) state.gameHeight - 64,
                              true));
    platform.add(new Platform(6,
                              2,
                              62 * Grid::TileSize,
                              62 * Grid::TileSize,
                              state.gameHeight - 12 * Grid::TileSize,
                              state.gameHeight - 128,
                              62 * Grid::TileSize,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));
    platform.add(new Platform(6,
                              2,
                              136 * Grid::TileSize,
                              136 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              state.gameHeight - 48,
                              136 * Grid::TileSize,
                              (float) state.gameHeight - 6 * Grid::TileSize,
                              false));

    structCastleSmall(0, 2);

    structGND2(147, 2, 1, 1);
    structEnd(147, 3, 9);

    structCastleBig(150, 2);
    structCastleWall(159, 2, 11, 6);
}

void Map::loadLVL_4_4()
{
    clearMap();

    mapWidth = 200;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    // ----- MINIONS
    loadMinionsLVL_4_4();

    structGND(0, 12, 147, 1);
    structGND(0, 10, 6, 2);

    structGND(0, 0, 7, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 5, 3, 1);
    structGND(0, 7, 3, 1);

    structGND(9, 0, 2, 5);
    structGND(13, 0, 3, 5);

    structGND(16, 0, 72, 2);
    structGND(90, 4, 5, 1);
    structGND(91, 4, 4, 1);
    structGND(94, 5, 1, 2);

    structGND(93, 7, 1, 1);
    structGND(95, 7, 1, 2);

    structGND(95, 0, 65, 2);

    structGND(18, 5, 6, 4);
    structGND(25, 5, 1, 4);
    structGND(27, 5, 1, 4);
    structGND(29, 5, 1, 4);
    structGND(31, 5, 1, 4);
    structGND(33, 5, 1, 4);

    structGND(35, 5, 3, 4);

    structGND(38, 8, 6, 1);
    structGND(44, 5, 31, 4);

    structGND(77, 2, 3, 3);
    structGND(86, 4, 2, 1);
    structGND(89, 6, 2, 1);
    structGND(96, 8, 2, 1);
    structGND(96, 4, 48, 1);
    structGND(144, 5, 1, 5);
    structGND(145, 10, 2, 3);

    structGND(77, 9, 3, 3);
    structGND(90, 0, 1, 4);

    structGND(100, 8, 4, 1);
    structGND(105, 5, 1, 4);
    structGND(106, 8, 2, 1);

    structGND(110, 8, 34, 1);
    structGND(152, 2, 4, 3);
    structGND(158, 2, 2, 3);

    structLava(160, 0, 13, 2);
    structBridge(160, 4, 13);

    structGND(152, 12, 41, 1);

    structGND(173, 0, 20, 2);
    structGND(173, 2, 3, 4);
    structGND(174, 9, 2, 3);

    structLava(7, 0, 2, 2);
    structLava(11, 0, 2, 2);
    structLava(88, 0, 2, 2);
    structLava(91, 0, 4, 2);

    levelType = 4;

    structPipe(40, 2, 2);

    // -- END

    levelType = 3;
}

void Map::loadLVL_5_1()
{
    clearMap();

    mapWidth = 300;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_5_1();
    loadPipeEventsLVL_5_1();

    structGND(0, 0, 49, 2);
    structGND(51, 0, 41, 2);
    structGND(96, 0, 18, 2);
    structGND(116, 0, 36, 2);
    structGND(155, 0, 70, 2);

    structCloud(0, 10, 2);
    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);
    structCloud(222, 10, 1);

    structFence(14, 2, 4);
    structFence(38, 2, 2);
    structFence(41, 2, 1);
    structFence(62, 2, 4);
    structFence(86, 2, 2);
    structFence(110, 2, 1);
    structFence(112, 2, 2);
    structFence(134, 2, 2);
    structFence(137, 2, 1);
    structFence(158, 2, 1);
    structFence(160, 2, 2);
    structFence(208, 2, 2);

    structGND2(90, 5, 4, 1);
    structGND2(89, 2, 1, 4);
    structGND2(116, 2, 1, 3);
    structGND2(147, 2, 1, 4);
    structGND2(156, 5, 2, 1);
    structGND2(182, 2, 5, true);
    structGND2(189, 4, 2, 6);

    levelType = 4;

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(24, 2, 1, false);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(109, 2, 1, false);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(139, 2, 1, true);
    structTree(155, 2, 1, false);
    structTree(157, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(187, 2, 1, true);
    structTree(213, 2, 1, true);
    structTree(215, 2, 1, false);
    structTree(216, 2, 1, false);

    structPipe(44, 2, 2);
    structPipe(51, 2, 2);
    structPipe(156, 6, 1);
    structPipe(163, 2, 1);

    structGND2(199, 2, 1, 1);
    structEnd(199, 3, 9);

    levelType = 0;

    structBulletBill(111, 2, 0);
    structBulletBill(159, 2, 0);
    structBulletBill(170, 2, 0);

    structBrick(90, 9, 3, 1);
    map[91][9]->setSpawnStar(true);

    structBrick(148, 5, 3, 1);
    map[148][5]->setSpawnMushroom(true);

    structCastleSmall(0, 2);
    structCastleSmall(203, 2);

    // -- MAP 5-1-2

    levelType = 1;

    structGND(228, 0, 17, 2);

    structBrick(227, 2, 1, 18);
    structBrick(228, 2, 1, 11);
    structBrick(232, 7, 1, 2);
    structBrick(233, 7, 5, 1);
    structBrick(238, 7, 1, 6);
    structBrick(239, 8, 2, 1);
    structBrick(232, 12, 6, 1);

    structBrick(242, 7, 1, 1);
    map[242][7]->setNumOfUse(8);

    structCoins(233, 8, 5, 2);

    structPipeVertical(243, 2, 10);
    structPipeHorizontal(241, 2, 1);

    // -- END

    levelType = 0;
}

void Map::loadLVL_5_2()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 415;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_5_2();
    loadPipeEventsLVL_5_2();

    for (int i = 0; i < 16; i++)
    {
        map[79][i]->setBlockID(83);
    }

    structGND(74, 0, 33, 2);
    structGND(109, 0, 37, 2);
    structGND(148, 0, 24, 2);
    structGND(176, 0, 31, 2);
    structGND(209, 0, 25, 2);
    structGND(231, 0, 19, 2);
    structGND(253, 0, 2, 2);
    structGND(257, 0, 8, 2);
    structGND(266, 0, 2, 2);
    structGND(269, 0, 35, 2);

    structCastleSmall(80, 2);
    structCastleSmall(284, 2);

    structGrass(75, 2, 2);

    structCloud(75, 11, 2);
    structCloud(80, 10, 2);
    structCloud(98, 10, 1);
    structCloud(107, 11, 1);
    structCloud(110, 10, 2);
    structCloud(125, 11, 1);
    structCloud(128, 10, 1);
    structCloud(146, 10, 1);
    structCloud(155, 11, 1);
    structCloud(158, 10, 2);
    structCloud(173, 11, 1);
    structCloud(176, 10, 2);
    structCloud(194, 10, 1);
    structCloud(203, 11, 1);
    structCloud(206, 10, 2);
    structCloud(221, 11, 1);
    structCloud(224, 10, 2);
    structCloud(242, 10, 1);
    structCloud(251, 11, 1);
    structCloud(254, 10, 2);
    structCloud(269, 11, 1);
    structCloud(272, 10, 2);
    structCloud(290, 10, 1);
    structCloud(299, 11, 1);

    addSpring({106 * Grid::TileSize, 336});

    structCoins(101, 10, 3, 1);
    structCoins(109, 6, 3, 1);
    structCoins(166, 10, 2, 1);
    structCoins(252, 10, 2, 1);

    structBulletBill(97, 6, 0);
    structBulletBill(187, 2, 0);

    levelType = 4;

    structGND2(280, 2, 1, 1);
    structEnd(280, 3, 9);

    structTree(91, 2, 1, false);
    structTree(93, 2, 1, true);
    structTree(102, 2, 1, true);
    structTree(104, 2, 1, false);
    structTree(105, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(123, 2, 1, true);
    structTree(139, 2, 1, false);
    structTree(141, 2, 1, true);
    structTree(151, 2, 1, false);
    structTree(152, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(171, 2, 1, true);
    structTree(189, 2, 1, true);
    structTree(197, 2, 1, true);
    structTree(199, 2, 1, false);
    structTree(200, 2, 1, false);
    structTree(216, 2, 1, false);
    structTree(219, 2, 1, true);
    structTree(235, 2, 1, false);
    structTree(237, 2, 1, true);
    structTree(245, 2, 1, true);
    structTree(247, 2, 1, false);
    structTree(248, 2, 1, false);
    structTree(283, 2, 1, false);
    structTree(293, 2, 1, true);
    structTree(295, 2, 1, false);
    structTree(296, 2, 1, false);

    structFence(96, 2, 3);
    structFence(118, 2, 2);
    structFence(121, 2, 1);
    structFence(166, 2, 2);
    structFence(190, 2, 4);
    structFence(214, 2, 2);
    structFence(217, 2, 1);
    structFence(238, 2, 4);
    structFence(262, 2, 1);
    structFence(289, 2, 1);

    structGND2(92, 2, 4, true);
    structGND2(96, 5, 3, 1);
    structGND2(124, 2, 4, true);
    structGND2(128, 2, 1, 4);
    structGND2(129, 2, 1, 2);
    structGND2(142, 2, 4, true);
    structGND2(148, 2, 1, 5);
    structGND2(149, 2, 1, 6);
    structGND2(150, 2, 1, 6);
    structGND2(209, 2, 1, 3);

    structGND2(263, 2, 2, true);
    structGND2(266, 2, 1, 4);
    structGND2(267, 2, 1, 5);

    structGND2(269, 2, 1, 7);
    structGND2(270, 2, 2, 8);

    structBrick(109, 5, 6, 1);
    structBrick(109, 9, 6, 1);
    map[114][9]->setSpawnMushroom(true);

    structBrick(166, 9, 2, 1);
    structBrick(169, 6, 3, 1);

    structBrick(198, 5, 8, 1);
    structBrick(198, 9, 8, 1);
    map[205][9]->setSpawnStar(true);

    structBrick(221, 3, 2, 1);
    map[221][3]->setNumOfUse(6);
    map[222][3]->setSpawnMushroom(true);

    structBrick(227, 5, 3, 1);
    structBrick(233, 9, 5, 1);
    structBrick(248, 5, 1, 1);
    map[248][5]->setSpawnMushroom(true);
    structBrick(252, 9, 4, 1);

    struckBlockQ(158, 5, 5);
    struckBlockQ2(164, 5, 1);

    structPipe(135, 2, 2);
    structPipe(195, 2, 1);
    structPipe(253, 2, 1);

    // -- MAP 5-2-2

    levelType = 2;

    structWater(0, 0, 65, 13);

    structPipeHorizontal(62, 6, 1);

    structGND(0, 0, 22, 2);
    structGND(26, 0, 2, 5);
    structGND(32, 0, 2, 5);
    structGND(34, 0, 4, 2);
    structGND(40, 0, 2, 2);
    structGND(44, 0, 30, 2);

    structGND(11, 8, 5, 1);
    structGND(26, 10, 2, 3);
    structGND(32, 10, 2, 3);
    structGND(38, 10, 6, 1);
    structGND(50, 5, 4, 1);
    structGND(54, 8, 4, 1);

    structGND(59, 2, 15, 1);
    structGND(60, 3, 14, 1);
    structGND(61, 4, 13, 2);
    structGND(63, 6, 11, 3);
    structGND(61, 9, 13, 4);

    structUW1(12, 2, 1, 3);
    structUW1(15, 9, 1, 2);
    structUW1(20, 2, 1, 4);
    structUW1(38, 6, 1, 4);
    structUW1(43, 6, 1, 4);
    structUW1(46, 2, 1, 2);

    structCoins(22, 7, 10, 1);
    structCoins(40, 2, 2, 1);
    structCoins(50, 6, 4, 1);
    structCoins(54, 9, 4, 1);

    platform.add(new Platform(6,
                              2,
                              22 * Grid::TileSize,
                              22 * Grid::TileSize,
                              state.gameHeight - 12 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              22 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              true));
    platform.add(new Platform(6,
                              2,
                              28 * Grid::TileSize,
                              28 * Grid::TileSize,
                              state.gameHeight - 12 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              28 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));

    levelType = 0;

    // -- MAP 5-2-3 BONUS

    levelType = 0;

    map[165][9]->setBlockID(128);

    structBonus(325, 1, 4);
    structBonus(330, 1, 57);

    map[329][0]->setBlockID(130); // VINE
    map[329][1]->setBlockID(83);

    structCoins(340, 8, 16, 1);
    structCoins(357, 10, 3, 1);
    structCoins(361, 9, 16, 1);
    structCoins(378, 10, 3, 1);
    structCoins(394, 2, 3, 1);

    structBonusEnd(387);

    platform.add(new Platform(6,
                              4,
                              341 * Grid::TileSize + Grid::HalfTile,
                              390 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              341 * 32.0f + Grid::HalfTile,
                              (float)state.gameHeight - 16.0f - 4 * Grid::TileSize,
                              true));
}

void Map::loadLVL_5_3()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 270;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_5_3();

    // ---------- LOAD LISTS ----------

    platform.add(new Platform(4,
                              2,
                              55 * Grid::TileSize,
                              55 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              state.gameHeight - Grid::TileSize,
                              55 * Grid::TileSize,
                              (float) state.gameHeight - Grid::TileSize,
                              true));

    platform.add(new Platform(4,
                              3,
                              83 * Grid::TileSize - Grid::HalfTile,
                              86 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              83 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true));

    platform.add(new Platform(4,
                              3,
                              91 * Grid::TileSize - Grid::HalfTile,
                              93 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              93 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              false));

    platform.add(new Platform(4,
                              3,
                              127 * Grid::TileSize - Grid::HalfTile,
                              131 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              127 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    // ----- CLOUDS

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(11, 18, 2);
    structCloud(18, 11, 2);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);
    structCloud(162, 11, 2);

    // ----- GND

    structGND(0, 0, 16, 2);
    structGND(129, 0, 47, 2);
    // ----- T

    structT(18, 0, 4, 3);
    structT(24, 0, 8, 6);
    structT(26, 6, 5, 4);
    structT(32, 0, 3, 3);
    structT(35, 0, 5, 7);
    structT(40, 0, 7, 11);
    structT(50, 0, 4, 2);
    structT(59, 0, 5, 2);
    structT(60, 2, 4, 8);
    structT(50, 0, 4, 2);
    structT(65, 0, 5, 2);
    structT(70, 0, 3, 6);
    structT(76, 0, 6, 9);
    structT(98, 0, 4, 4);
    structT(104, 0, 8, 8);
    structT(113, 0, 3, 2);
    structT(116, 0, 4, 6);
    structT(122, 0, 4, 6);

    // ----- GND2

    struckBlockQ(59, 4, 1);
    map[59][4]->setSpawnMushroom(true);

    structGND2(138, 2, 2, 4);
    structGND2(140, 2, 2, 6);
    structGND2(142, 2, 2, 8);

    // ----- COINS

    structCoins(27, 10, 3, 1);
    structCoins(33, 3, 1, 1);
    structCoins(37, 12, 2, 1);
    structCoins(50, 8, 2, 1);
    structCoins(60, 10, 4, 1);
    structCoins(85, 9, 2, 1);
    structCoins(93, 10, 2, 1);
    structCoins(97, 10, 2, 1);
    structCoins(113, 2, 3, 1);
    structCoins(120, 9, 2, 1);

    // ----- END

    structGND2(152, 2, 1, 1);
    structEnd(152, 3, 9);

    // ----- CASTLE

    structCastleSmall(0, 2);
    structCastleBig(155, 2);
    structCastleWall(164, 2, 12, 6);

    levelType = 0;
}

void Map::loadLVL_5_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 190;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------
    createMap();

    // ----- MINIONS
    loadMinionsLVL_5_4();

    platform.add(new Platform(3,
                              1,
                              85 * Grid::TileSize + 24,
                              85 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              85 * Grid::TileSize + 24,
                              9 * Grid::TileSize + Grid::HalfTile,
                              true));
    platform.add(new Platform(3,
                              1,
                              85 * Grid::TileSize + 24,
                              85 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              85 * Grid::TileSize + 24,
                              1 * Grid::TileSize + Grid::HalfTile,
                              true));

    platform.add(new Platform(3,
                              0,
                              88 * Grid::TileSize + 24,
                              88 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              88 * Grid::TileSize + 24,
                              10 * Grid::TileSize,
                              true));
    platform.add(new Platform(3,
                              0,
                              88 * Grid::TileSize + 24,
                              88 * Grid::TileSize + Grid::HalfTile,
                              -Grid::TileSize,
                              state.gameHeight + Grid::TileSize,
                              88 * Grid::TileSize + 24,
                              2 * Grid::TileSize,
                              true));

    platform.add(new Platform(4,
                              3,
                              136 * Grid::TileSize - Grid::HalfTile,
                              138 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              136 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    structGND(32, 0, 52, 2);
    structGND(92, 0, 17, 2);
    structGND(115, 0, 13, 2);
    structGND(141, 0, 40, 2);

    structGND(0, 0, 16, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 7, 3, 1);
    structGND(18, 5, 2, 1);
    structGND(22, 7, 3, 1);
    structGND(27, 5, 2, 1);

    structGND(32, 2, 2, 3);
    structGND(37, 5, 37, 1);
    structGND(80, 2, 4, 3);
    structGND(92, 2, 7, 3);
    structGND(108, 2, 1, 3);
    structGND(111, 0, 2, 5);
    structGND(115, 2, 5, 3);
    structGND(122, 2, 2, 3);
    structGND(126, 2, 2, 3);
    structGND(141, 2, 3, 4);

    structGND(0, 10, 16, 3);
    structGND(34, 9, 49, 4);
    structGND(93, 10, 6, 3);
    structGND(115, 10, 13, 3);
    structGND(128, 12, 42, 1);
    structGND(142, 9, 2, 3);

    map[23][7]->setBlockID(56);
    map[43][1]->setBlockID(56);
    map[49][5]->setBlockID(56);
    map[55][9]->setBlockID(56);
    map[55][1]->setBlockID(56);
    map[61][5]->setBlockID(56);
    map[67][1]->setBlockID(56);
    map[73][5]->setBlockID(56);
    map[82][8]->setBlockID(56);
    map[92][4]->setBlockID(56);
    map[103][3]->setBlockID(56);

    structCoins(102, 2, 3, 1);
    structCoins(102, 6, 3, 1);

    struckBlockQ(23, 11, 1);
    map[23][11]->setSpawnMushroom(true);

    structBridge(128, 4, 13);

    structBrick(128, 9, 6, 1);

    structLava(16, 0, 16, 2);
    structLava(109, 0, 2, 2);
    structLava(113, 0, 2, 2);
    structLava(128, 0, 13, 2);

    structPlatformLine(86);
    structPlatformLine(89);

    levelType = 3;
}

void Map::loadLVL_6_1()
{
    clearMap();

    mapWidth = 210;
    mapHeight = 25;
    levelType = 4;
    mapTime = 400;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_6_1();

    structGND(0, 0, 20, 2);
    structGND(22, 0, 9, 2);
    structGND(37, 0, 2, 2);
    structGND(41, 0, 16, 2);
    structGND(59, 0, 15, 2);
    structGND(77, 0, 16, 2);
    structGND(96, 0, 31, 2);
    structGND(134, 0, 2, 2);
    structGND(137, 0, 12, 2);
    structGND(155, 0, 9, 2);
    structGND(167, 0, 7, 2);
    structGND(176, 0, 34, 2);

    structCloud(8, 10, 1);
    structCloud(19, 11, 1);
    structCloud(27, 10, 3);
    structCloud(36, 11, 2);
    structCloud(56, 10, 1);
    structCloud(67, 11, 1);
    structCloud(75, 10, 3);
    structCloud(81, 11, 2);
    structCloud(104, 10, 1);
    structCloud(115, 11, 1);
    structCloud(123, 10, 3);
    structCloud(132, 11, 2);
    structCloud(152, 10, 1);
    structCloud(163, 11, 1);
    structCloud(171, 10, 3);
    structCloud(180, 11, 2);
    structCloud(200, 10, 1);

    structCastleBig(-2, 2);

    structBush(16, 2, 1);
    structBush(48, 2, 2);
    structBush(64, 2, 1);
    structBush(96, 2, 2);
    structBush(112, 2, 1);
    structBush(160, 2, 1);

    structGrass(11, 2, 3);
    structGrass(23, 2, 1);
    structGrass(41, 2, 2);
    structGrass(59, 2, 3);
    structGrass(89, 2, 2);
    structGrass(107, 2, 3);
    structGrass(119, 2, 1);
    structGrass(137, 2, 2);
    structGrass(155, 2, 3);
    structGrass(167, 2, 1);
    structGrass(185, 2, 2);
    structGrass(203, 2, 3);

    structCastleSmall(192, 2);

    structGND2(26, 2, 6, 1);
    structGND2(29, 3, 5, 1);
    structGND2(32, 4, 4, 1);
    structGND2(35, 5, 3, 1);
    structGND2(69, 2, 4, true);
    structGND2(73, 2, 1, 4);
    structGND2(84, 3, 2, true);
    structGND2(87, 2, 1, 5);
    structGND2(88, 2, 1, 6);
    structGND2(89, 2, 1, 7);
    structGND2(122, 2, 5, true);
    structGND2(143, 2, 6, true);
    structGND2(169, 2, 5, true);
    structGND2(176, 2, 2, 8);

    struckBlockQ(16, 5, 2);

    structBrick(36, 9, 2, 1);
    map[36][9]->setSpawnMushroom(true);
    structBrick(41, 5, 3, 1);
    map[43][5]->setNumOfUse(7);
    structBrick(90, 8, 3, 1);
    structBrick(92, 4, 3, 1);

    structBrick(127, 6, 2, 1);
    struckBlockQ(130, 6, 2);
    map[130][6]->setSpawnMushroom(true);
    structBrick(130, 2, 5, 1);

    structBrick(149, 7, 2, 1);
    structBrick(151, 5, 2, 1);
    map[152][5]->setNumOfUse(8);
    structBrick(152, 3, 2, 1);

    struckBlockQ2(90, 6, 1);
    map[90][6]->setSpawnMushroom(true);
    map[90][6]->setPowerUP(false);
    struckBlockQ2(113, 5, 1);
    struckBlockQ2(113, 9, 1);

    structCoins(62, 5, 3, 1);
    structCoins(76, 7, 2, 1);
    structCoins(105, 6, 3, 1);

    levelType = 0;

    structPipe(102, 2, 2);

    structGND2(186, 2, 1, 1);
    structEnd(186, 3, 9);

    levelType = 4;
}

void Map::loadLVL_6_2()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 495;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_6_2();
    loadPipeEventsLVL_6_2();

    for (int i = 0; i < 16; i++)
    {
        map[84][i]->setBlockID(83);
    }

    structGND(77, 0, 131, 2);
    structGND(214, 0, 12, 2);
    structGND(227, 0, 1, 2);
    structGND(229, 0, 8, 2);
    structGND(238, 0, 82, 2);

    structCloud(82, 11, 1);
    structCloud(93, 10, 1);
    structCloud(104, 11, 1);
    structCloud(112, 10, 3);
    structCloud(121, 11, 2);
    structCloud(141, 10, 1);
    structCloud(152, 11, 1);
    structCloud(160, 10, 3);
    structCloud(169, 11, 2);
    structCloud(189, 10, 1);
    structCloud(200, 11, 1);
    structCloud(208, 10, 3);
    structCloud(217, 11, 2);
    structCloud(237, 10, 1);
    structCloud(248, 11, 1);
    structCloud(256, 10, 3);
    structCloud(265, 11, 2);
    structCloud(285, 10, 1);
    structCloud(296, 11, 1);
    structCloud(304, 10, 3);
    structCloud(313, 11, 2);

    structGrass(80, 2, 2);
    structGrass(96, 2, 3);
    structGrass(108, 2, 1);
    structGrass(126, 2, 2);
    structGrass(144, 2, 3);
    structGrass(156, 2, 1);
    structGrass(174, 2, 2);
    structGrass(192, 2, 3);
    structGrass(204, 2, 1);
    structGrass(222, 2, 2);
    structGrass(240, 2, 3);
    structGrass(252, 2, 1);
    structGrass(270, 2, 2);
    structGrass(300, 2, 1);

    structBush(101, 2, 1);
    structBush(133, 2, 2);
    structBush(149, 2, 1);
    structBush(181, 2, 2);
    structBush(197, 2, 1);
    structBush(229, 2, 2);
    structBush(245, 2, 1);
    structBush(277, 2, 2);
    structBush(293, 2, 1);

    structGND2(117, 6, 2, 1);
    structGND2(147, 5, 2, 1);
    structGND2(196, 5, 2, 1);
    structGND2(234, 2, 3, true);
    structGND2(241, 2, 1, 4);
    structGND2(242, 2, 1, 2);
    structGND2(252, 5, 2, 1);
    structGND2(284, 2, 8, true);
    structGND2(292, 2, 1, 8);

    structBrick(95, 5, 3, 1);
    structBrick(108, 9, 3, 1);
    structBrick(136, 5, 2, 1);
    map[137][5]->setSpawnMushroom(true);
    structBrick(152, 9, 5, 1);
    structBrick(162, 9, 4, 1);
    structBrick(195, 5, 1, 1);
    structBrick(198, 5, 1, 1);
    structBrick(200, 9, 1, 1);
    structBrick(204, 9, 9, 1);
    structBrick(223, 6, 2, 1);
    structBrick(225, 9, 2, 1);
    map[225][9]->setSpawnStar(true);
    structBrick(229, 5, 3, 1);
    structBrick(230, 9, 2, 1);
    structBrick(245, 5, 3, 1);
    structBrick(245, 9, 3, 1);

    map[109][9]->setNumOfUse(8);

    structCastleSmall(85, 2);
    structCastleSmall(305, 2);

    struckBlockQ2(109, 5, 1);
    struckBlockQ2(167, 5, 1);

    levelType = 0;

    structPipe(104, 2, 3);
    structPipe(113, 2, 3);
    structPipe(117, 7, 1);
    structPipe(120, 2, 1);
    structPipe(122, 2, 1);
    structPipe(131, 2, 3);
    structPipe(141, 2, 4);
    structPipe(147, 6, 1);
    structPipe(152, 2, 1);
    structPipe(159, 2, 1);
    structPipe(165, 2, 2);
    structPipe(169, 2, 1);
    structPipe(172, 2, 5);
    structPipe(179, 2, 2);
    structPipe(187, 2, 3);
    structPipe(190, 2, 1);
    structPipe(196, 6, 2);
    structPipe(200, 2, 1);
    structPipe(216, 2, 1);
    structPipe(220, 2, 1);
    structPipe(238, 2, 2);
    structPipe(252, 6, 2);
    structPipe(259, 2, 3);
    structPipe(264, 2, 1);
    structPipe(266, 2, 2);
    structPipe(268, 2, 3);
    structPipe(274, 2, 2);
    structPipe(286, 2, 3);

    structGND2(301, 2, 1, 1);
    structEnd(301, 3, 9);

    // -- MAP 6-2-2

    levelType = 2;

    structWater(0, 0, 65, 13);

    structPipeHorizontal(62, 6, 1);

    structGND(0, 0, 22, 2);
    structGND(26, 0, 2, 5);
    structGND(32, 0, 2, 5);
    structGND(34, 0, 4, 2);
    structGND(40, 0, 2, 2);
    structGND(44, 0, 30, 2);

    structGND(11, 8, 5, 1);
    structGND(26, 10, 2, 3);
    structGND(32, 10, 2, 3);
    structGND(38, 10, 6, 1);
    structGND(50, 5, 4, 1);
    structGND(54, 8, 4, 1);

    structGND(59, 2, 15, 1);
    structGND(60, 3, 14, 1);
    structGND(61, 4, 13, 2);
    structGND(63, 6, 11, 3);
    structGND(61, 9, 13, 4);

    structUW1(12, 2, 1, 3);
    structUW1(15, 9, 1, 2);
    structUW1(20, 2, 1, 4);
    structUW1(38, 6, 1, 4);
    structUW1(43, 6, 1, 4);
    structUW1(46, 2, 1, 2);

    structCoins(22, 7, 10, 1);
    structCoins(40, 2, 2, 1);
    structCoins(50, 6, 4, 1);
    structCoins(54, 9, 4, 1);

    platform.add(new Platform(4,
                              2,
                              22 * Grid::TileSize,
                              22 * Grid::TileSize,
                              state.gameHeight - 12 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              22 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              2,
                              28 * Grid::TileSize,
                              28 * Grid::TileSize,
                              state.gameHeight - 12 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 3 * Grid::TileSize,
                              28 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));

    // -- MAP 6-2-3

    levelType = 1;

    structGND(330, 0, 17, 2);

    structBrick(329, 2, 1, 18);
    structBrick(330, 2, 1, 11);
    structBrick(334, 7, 1, 2);
    structBrick(335, 7, 5, 1);
    structBrick(340, 7, 1, 6);
    structBrick(341, 8, 2, 1);
    structBrick(334, 12, 6, 1);

    structBrick(344, 7, 1, 1);
    map[344][7]->setNumOfUse(8);

    structCoins(335, 8, 5, 2);

    structPipeVertical(345, 2, 10);
    structPipeHorizontal(343, 2, 1);

    // -- MAP 6-2-4

    levelType = 1;

    structGND(360, 0, 17, 2);

    structBrick(360, 2, 1, 11);
    structBrick(363, 3, 1, 3);
    structBrick(370, 3, 1, 3);
    structBrick(364, 5, 6, 1);
    structBrick(363, 12, 12, 1);

    structCoins(363, 2, 10, 1);
    structCoins(363, 6, 8, 1);

    structBrick(373, 5, 1, 1);
    map[373][5]->setSpawnMushroom(true);

    structPipeVertical(375, 2, 10);
    structPipeHorizontal(373, 2, 1);

    // -- MAP 6-2-5 BONUS

    levelType = 4;

    map[166][9]->setBlockID(128);

    for (int i = 0; i < 16; i++)
    {
        map[389][i]->setBlockID(83);
    }

    structBonus(390, 1, 4);
    map[394][0]->setBlockID(130); // VINE
    map[394][1]->setBlockID(83);
    structBonus(395, 1, 78);

    structBonus(421, 6, 1);
    structBonus(440, 6, 1);
    structBonus(440, 7, 1);
    structBonus(451, 6, 1);
    structBonus(451, 7, 1);
    structBonus(457, 8, 2);
    structBonus(461, 8, 1);
    structBonus(463, 8, 1);
    structBonus(465, 8, 1);
    structBonus(467, 8, 1);
    structBonus(469, 8, 1);

    structCoins(404, 8, 16, 1);
    structCoins(423, 8, 16, 1);
    structCoins(442, 9, 8, 1);
    structCoins(461, 9, 10, 1);
    structCoins(475, 3, 3, 1);

    structBonusEnd(473);

    platform.add(new Platform(6,
                              4,
                              406 * Grid::TileSize + Grid::HalfTile,
                              475 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize,
                              406 * 32.0f + Grid::HalfTile,
                              (float)state.gameHeight - 16.0f - 4 * Grid::TileSize,
                              true));

    // -- END

    levelType = 4;
}

void Map::loadLVL_6_3()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 200;
    mapHeight = 25;
    levelType = 6;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_6_3();

    structGND(0, 0, 16, 2);
    structGND(160, 0, 30, 2);

    levelType = 3;

    structCloud(3, 10, 2);
    structCloud(18, 11, 2);
    structCloud(9, 6, 1);
    structCloud(28, 2, 1);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(105, 6, 1);
    structCloud(114, 11, 2);
    structCloud(124, 2, 1);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);

    structT(18, 0, 3, 2);
    structT(21, 0, 3, 6);
    structT(24, 0, 3, 2);
    structT(31, 0, 4, 6);
    structT(37, 0, 3, 2);
    structT(43, 0, 3, 2);
    structT(49, 0, 4, 4);
    structT(65, 0, 5, 6);
    structT(85, 0, 3, 12);
    structT(85, 0, 5, 5);
    structT(90, 0, 3, 7);
    structT(93, 0, 3, 2);
    structT(97, 0, 4, 2);
    structT(103, 0, 3, 2);
    structT(107, 0, 5, 6);
    structT(113, 0, 5, 2);
    structT(123, 0, 3, 2);
    structT(132, 0, 3, 10);
    structT(132, 0, 4, 2);
    structT(135, 0, 4, 6);
    structT(156, 0, 3, 10);

    structCastleBig(170, 2);
    structCastleWall(179, 2, 11, 6);

    structCastleSmall(0, 2);

    // -- SEESAW
    structSeeSaw(71, 12, 5);

    platform.add(new Platform(4,
                              6,
                              70 * Grid::TileSize + Grid::HalfTile,
                              70 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              70 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              1));
    platform.add(new Platform(4,
                              6,
                              74 * Grid::TileSize + Grid::HalfTile,
                              74 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              74 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              0));

    structSeeSaw(79, 12, 4);

    platform.add(new Platform(4,
                              6,
                              78 * Grid::TileSize + Grid::HalfTile,
                              78 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              78 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              3));
    platform.add(new Platform(4,
                              6,
                              81 * Grid::TileSize + Grid::HalfTile,
                              81 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              81 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              2));

    structSeeSaw(127, 12, 4);

    platform.add(new Platform(4,
                              6,
                              126 * Grid::TileSize + Grid::HalfTile,
                              126 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              126 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              true,
                              5));
    platform.add(new Platform(4,
                              6,
                              129 * Grid::TileSize + Grid::HalfTile,
                              129 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 11 * Grid::TileSize,
                              129 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize,
                              true,
                              4));

    // -- SEESAW

    platform.add(new Platform(4,
                              2,
                              28 * Grid::TileSize,
                              28 * Grid::TileSize,
                              state.gameHeight - 11 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize,
                              28 * Grid::TileSize,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));

    platform.add(new Platform(4,
                              3,
                              39 * Grid::TileSize + Grid::HalfTile,
                              45 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - 9 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 9 * Grid::TileSize,
                              39 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 9 * Grid::TileSize,
                              false));
    platform.add(new Platform(4,
                              3,
                              45 * Grid::TileSize + Grid::HalfTile,
                              49 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - 7 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              45 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 7 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              3,
                              51 * Grid::TileSize,
                              56 * Grid::TileSize,
                              state.gameHeight - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              51 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 8 * Grid::TileSize,
                              false));

    platform.add(new Platform(4,
                              2,
                              60 * Grid::TileSize,
                              60 * Grid::TileSize,
                              state.gameHeight - 11 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize,
                              60 * Grid::TileSize,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));
    platform.add(new Platform(4,
                              2,
                              121 * Grid::TileSize + Grid::HalfTile,
                              121 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - 11 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 2 * Grid::TileSize,
                              121 * Grid::TileSize + Grid::HalfTile,
                              (float) state.gameHeight - 12 * Grid::TileSize,
                              false));

    platform.add(new Platform(4,
                              5,
                              141 * Grid::TileSize,
                              141 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              141 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              5,
                              145 * Grid::TileSize,
                              145 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              145 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              5,
                              149 * Grid::TileSize,
                              149 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              149 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              5,
                              153 * Grid::TileSize,
                              153 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              153 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              true));

    addSpring({38 * Grid::TileSize, 336});
    addSpring({116 * Grid::TileSize, 336});

    structGND2(167, 2, 1, 1);

    levelType = 4;

    structEnd(167, 3, 9);

    structCoins(28, 12, 2, 1);
    structCoins(43, 10, 7, 1);
    structCoins(73, 9, 2, 1);
    structCoins(85, 12, 3, 1);
    structCoins(100, 6, 4, 1);
    structCoins(128, 9, 2, 1);
    structCoins(145, 7, 2, 1);
    structCoins(154, 11, 2, 1);

    struckBlockQ(55, 11, 1);
    map[55][11]->setSpawnMushroom(true);

    // -- END

    levelType = 4;
}

void Map::loadLVL_6_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 180;
    mapHeight = 25;
    levelType = 3;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_6_4();

    platform.add(new Platform(4,
                              3,
                              136 * Grid::TileSize - Grid::HalfTile,
                              138 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              136 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize,
                              false));

    structGND(0, 0, 3, 8);
    structGND(3, 0, 1, 7);
    structGND(4, 0, 1, 6);
    structGND(5, 0, 8, 5);
    structGND(15, 0, 11, 5);
    structGND(29, 0, 3, 5);
    structGND(35, 0, 37, 6);
    structGND(72, 0, 32, 5);
    structGND(104, 0, 24, 2);
    structGND(116, 2, 4, 3);
    structGND(123, 2, 5, 3);
    structGND(141, 0, 3, 6);
    structGND(144, 0, 19, 2);

    structGND(0, 10, 24, 3);
    structGND(23, 9, 1, 4);
    structGND(24, 12, 13, 1);
    structGND(37, 9, 35, 4);
    structGND(72, 12, 91, 1);
    structGND(80, 11, 1, 1);
    structGND(88, 11, 1, 1);
    structGND(97, 10, 7, 2);
    structGND(123, 10, 5, 2);
    structGND(142, 9, 2, 3);

    structBridge(128, 4, 13);

    structLava(13, 0, 2, 3);
    structLava(26, 0, 3, 2);
    structLava(32, 0, 3, 2);
    structLava(128, 0, 13, 2);

    map[23][8]->setBlockID(56);
    map[37][8]->setBlockID(56);
    map[80][10]->setBlockID(56);
    map[92][5]->setBlockID(56);

    map[30][4]->setBlockID(56);
    map[49][8]->setBlockID(56);
    map[60][8]->setBlockID(56);
    map[67][8]->setBlockID(56);
    map[76][5]->setBlockID(56);
    map[84][5]->setBlockID(56);
    map[88][10]->setBlockID(56);

    struckBlockQ(30, 8, 1);
    map[30][8]->setSpawnMushroom(true);

    struckBlockQ2(106, 5, 1);
    struckBlockQ2(109, 5, 1);
    struckBlockQ2(112, 5, 1);
    struckBlockQ2(107, 9, 1);
    struckBlockQ2(110, 9, 1);
    struckBlockQ2(113, 9, 1);

    levelType = 3;
}

void Map::loadLVL_7_1()
{
    clearMap();

    mapWidth = 300;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_7_1();
    loadPipeEventsLVL_7_1();

    structBulletBill(19, 2, 0);
    structBulletBill(28, 1, 0);
    structBulletBill(28, 3, 0);
    structBulletBill(36, 2, 0);
    structBulletBill(46, 2, 1);
    structBulletBill(56, 1, 0);
    structBulletBill(56, 3, 0);
    structBulletBill(64, 6, 0);
    structBulletBill(68, 2, 0);
    structBulletBill(104, 2, 0);
    structBulletBill(122, 2, 0);
    structBulletBill(146, 1, 0);
    structBulletBill(146, 3, 0);

    structGND(0, 0, 73, 2);
    structGND(75, 0, 77, 2);
    structGND(153, 0, 46, 2);

    structGND2(64, 5, 1, 1);

    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);

    structCastleBig(-2, 2);

    structFence(14, 2, 4);
    structFence(38, 2, 2);
    structFence(41, 2, 1);
    structFence(62, 2, 4);
    structFence(86, 2, 2);
    structFence(89, 2, 1);
    structFence(111, 2, 3);
    structFence(134, 2, 2);
    structFence(137, 2, 1);
    structFence(159, 2, 3);
    structFence(182, 2, 1);

    levelType = 4;

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(24, 2, 1, false);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(139, 2, 1, true);

    structPipe(76, 2, 2);
    structPipe(93, 2, 2);
    structPipe(109, 2, 2);
    structPipe(115, 2, 1);
    structPipe(128, 2, 1);

    structGND2(179, 2, 1, 1);
    structEnd(179, 3, 9);

    levelType = 0;

    structBrick(27, 9, 3, 1);
    map[27][9]->setSpawnMushroom(true);
    structBrick(62, 5, 2, 1);
    structBrick(65, 5, 2, 1);
    map[65][5]->setNumOfUse(8);
    structBrick(82, 5, 7, 1);
    structBrick(82, 9, 7, 1);

    structBrick(134, 5, 5, 1);
    structBrick(134, 9, 5, 1);

    structBrick(149, 6, 2, 1);
    structBrick(153, 8, 2, 1);
    structBrick(151, 12, 1, 1);
    map[151][12]->setSpawnMushroom(true);

    struckBlockQ2(93, 9, 1);
    map[93][9]->setSpawnMushroom(true);
    map[93][9]->setPowerUP(false);

    struckBlockQ(39, 5, 4);

    structGND2(141, 2, 1, 3);
    structGND2(153, 2, 6, true);
    structGND2(162, 2, 8, true);
    structGND2(170, 2, 1, 8);

    addSpring({151 * Grid::TileSize, 336});

    structCastleSmall(183, 2);

    // -- MAP 7-1-2

    levelType = 1;

    structGND(210, 0, 17, 2);

    structBrick(210, 2, 1, 11);
    structBrick(214, 2, 7, 3);
    structBrick(214, 12, 7, 1);

    structPipeVertical(225, 2, 10);
    structPipeHorizontal(223, 2, 1);

    structCoins(214, 5, 7, 1);
    structCoins(214, 7, 7, 1);
    structCoins(215, 9, 5, 1);

    // -- END

    levelType = 0;
}

void Map::loadLVL_7_2()
{
    clearMap();

    mapWidth = 320;
    mapHeight = 25;
    levelType = 2;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_7_2();
    loadPipeEventsLVL_7_2();

    underWater = true;

    structWater(0, 0, 200, 13);

    structGND(0, 0, 66, 2);
    structGND(71, 0, 60, 2);
    structGND(140, 0, 17, 2);
    structGND(164, 0, 38, 2);

    structGND(64, 2, 1, 3);
    structGND(65, 2, 1, 5);
    structGND(71, 2, 1, 5);
    structGND(72, 2, 1, 3);

    structGND(78, 2, 2, 3);
    structGND(78, 10, 2, 3);
    structGND(82, 9, 3, 1);

    structGND(129, 2, 1, 4);
    structGND(130, 2, 1, 2);
    structGND(141, 2, 1, 4);
    structGND(140, 2, 1, 2);

    structGND(131, 10, 1, 3);
    structGND(132, 10, 8, 1);

    structGND(18, 5, 3, 1);
    structGND(42, 5, 2, 1);
    structGND(102, 5, 2, 1);
    structGND(115, 6, 2, 1);

    structGND(156, 2, 1, 8);
    structGND(157, 9, 2, 1);
    structGND(164, 2, 1, 8);
    structGND(162, 9, 2, 1);

    structGND(172, 5, 5, 1);
    structGND(172, 9, 5, 1);
    structGND(180, 5, 4, 1);
    structGND(180, 9, 4, 1);

    structCoins(14, 2, 2, 1);
    structCoins(27, 9, 3, 1);
    structCoins(36, 2, 3, 1);
    structCoins(67, 4, 3, 1);
    structCoins(101, 3, 3, 1);
    structCoins(113, 8, 3, 1);
    structCoins(133, 3, 1, 1);
    structCoins(134, 2, 3, 1);
    structCoins(137, 3, 1, 1);
    structCoins(159, 5, 3, 1);
    structCoins(159, 2, 3, 1);

    structUW1(11, 2, 1, 3);
    structUW1(33, 2, 1, 5);
    structUW1(42, 6, 1, 2);
    structUW1(50, 2, 1, 4);
    structUW1(83, 10, 1, 2);
    structUW1(89, 2, 1, 3);
    structUW1(102, 6, 1, 4);
    structUW1(120, 2, 1, 4);
    structUW1(147, 2, 1, 2);
    structUW1(149, 2, 1, 3);
    structUW1(173, 10, 1, 2);

    structPipeHorizontal(189, 6, 1);

    structGND(185, 2, 17, 1);
    structGND(186, 3, 16, 1);
    structGND(187, 4, 15, 1);
    structGND(188, 5, 14, 1);
    structGND(190, 6, 12, 3);
    structGND(188, 9, 14, 4);

    // -- MAP 2-2-2

    levelType = 0;

    structGND(220, 0, 24, 2);

    structCastleSmall(220, 2);

    structCloud(223, 10, 2);
    structCloud(229, 6, 1);
    structCloud(238, 11, 2);

    structPipe(232, 2, 3);
    structPipeHorizontal(230, 2, 1);

    // -- MAP 2-2-3

    structCloud(275, 11, 2);
    structCloud(295, 10, 1);
    structCloud(306, 11, 1);

    structGrass(300, 2, 1);
    structGrass(310, 2, 1);

    structBush(287, 2, 2);
    structBush(303, 2, 1);

    structGND(271, 0, 42, 2);

    structPipe(274, 2, 1);

    structGND2(276, 2, 8, true);
    structGND2(284, 2, 1, 8);

    structGND2(293, 2, 1, 1);
    structEnd(293, 3, 9);

    structCastleSmall(297, 2);

    // -- END

    levelType = 2;
}

void Map::loadLVL_7_3()
{
    clearMap();

    mapWidth = 250;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_7_3();

    structGND(0, 0, 7, 2);
    structGND(207, 0, 43, 2);

    structCloud(3, 10, 2);
    structCloud(9, 6, 1);
    structCloud(18, 11, 2);
    structCloud(28, 2, 1);
    structCloud(35, 6, 1);
    structCloud(38, 7, 1);
    structCloud(46, 2, 1);
    structCloud(51, 10, 2);
    structCloud(57, 6, 1);
    structCloud(66, 11, 2);
    structCloud(76, 2, 1);
    structCloud(83, 6, 1);
    structCloud(86, 7, 1);
    structCloud(94, 2, 1);
    structCloud(99, 10, 2);
    structCloud(105, 6, 1);
    structCloud(114, 11, 2);
    structCloud(124, 2, 1);
    structCloud(131, 6, 1);
    structCloud(134, 7, 1);
    structCloud(142, 2, 1);
    structCloud(147, 10, 2);
    structCloud(153, 6, 1);
    structCloud(162, 11, 2);
    structCloud(172, 2, 1);
    structCloud(179, 6, 1);
    structCloud(182, 7, 1);
    structCloud(190, 2, 1);
    structCloud(195, 10, 2);
    structCloud(201, 6, 1);
    structCloud(210, 11, 2);
    structCloud(220, 2, 1);
    structCloud(227, 6, 1);
    structCloud(239, 9, 2);

    structT(8, 0, 8, 2);
    structGND2(10, 2, 3, true);
    structGND2(13, 2, 2, 3);

    structBridge2(15, 4, 16);
    structBridge2(32, 4, 15);
    structBridge2(48, 4, 15);
    structBridge2(69, 4, 10);
    structBridge2(85, 4, 10);
    structBridge2(100, 5, 5);

    structT(112, 0, 8, 2);

    structBridge2(122, 4, 3);
    structBridge2(128, 4, 15);
    structBridge2(147, 2, 8);
    structBridge2(160, 4, 8);

    structBridge2(171, 4, 2);
    structBridge2(175, 4, 2);
    structBridge2(179, 4, 2);

    structBridge2(184, 4, 9);

    structGND2(31, 0, 1, 5);
    structGND2(47, 0, 1, 5);
    structGND2(63, 0, 1, 5);
    structGND2(68, 0, 1, 5);
    structGND2(79, 0, 1, 5);
    structGND2(84, 0, 1, 5);
    structGND2(95, 0, 1, 5);
    structGND2(99, 0, 1, 6);
    structGND2(105, 0, 1, 6);
    structGND2(127, 0, 1, 5);
    structGND2(143, 0, 1, 5);
    structGND2(146, 0, 1, 3);
    structGND2(155, 0, 1, 3);
    structGND2(159, 0, 1, 5);
    structGND2(168, 0, 1, 5);
    structGND2(183, 0, 1, 5);

    structT(192, 0, 13, 2);

    structGND2(193, 2, 1, 3);
    structGND2(194, 2, 3, false);

    structGND2(208, 2, 8, true);
    structGND2(216, 2, 1, 8);

    structCoins(36, 9, 4, 1);
    structCoins(55, 9, 1, 1);
    structCoins(57, 9, 1, 1);
    structCoins(59, 9, 1, 1);
    structCoins(56, 8, 1, 1);
    structCoins(58, 8, 1, 1);
    structCoins(72, 9, 1, 1);
    structCoins(73, 10, 2, 1);
    structCoins(75, 9, 1, 1);
    structCoins(97, 9, 3, 1);
    structCoins(108, 9, 3, 1);
    structCoins(133, 9, 6, 1);
    structCoins(149, 6, 4, 1);
    structCoins(173, 8, 6, 1);

    struckBlockQ(102, 9, 1);
    map[102][9]->setSpawnMushroom(true);

    structCastleSmall(0, 2);

    structGND2(225, 2, 1, 1);
    structEnd(225, 3, 9);

    structCastleBig(228, 2);
    structCastleWall(237, 2, 13, 6);

    // -- END

    levelType = 0;
}

void Map::loadLVL_7_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 300;
    mapHeight = 25;
    levelType = 3;
    mapTime = 400;

    // ---------- LOAD LISTS ----------
    createMap();

    loadMinionsLVL_7_4();

    structGND(0, 0, 16, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 7, 3, 1);

    structGND(27, 0, 5, 5);

    structGND(32, 0, 61, 2);
    structGND(93, 2, 3, 3);

    structGND(34, 5, 16, 1);
    structGND(36, 6, 14, 1);
    structGND(37, 7, 13, 1);
    structGND(38, 8, 12, 1);

    structGND(54, 4, 13, 1);
    structGND(55, 8, 11, 1);

    structGND(70, 5, 18, 1);
    structGND(70, 6, 19, 1);
    structGND(70, 7, 20, 1);
    structGND(70, 8, 22, 1);

    structGND(96, 0, 68, 2);
    structGND(157, 2, 3, 3);

    structGND(98, 5, 16, 1);
    structGND(100, 6, 14, 1);
    structGND(101, 7, 13, 1);
    structGND(102, 8, 12, 1);

    structGND(118, 4, 13, 1);
    structGND(119, 8, 11, 1);

    structGND(134, 5, 18, 1);
    structGND(134, 6, 19, 1);
    structGND(134, 7, 20, 1);
    structGND(134, 8, 22, 1);

    structGND(157, 2, 3, 3);
    structGND(163, 8, 2, 1);
    structGND(166, 8, 2, 1);

    structGND(93, 0, 3, 2);

    structGND(0, 10, 16, 3);
    structGND(16, 12, 180, 1);
    structGND(28, 10, 4, 2);

    structLava(164, 0, 3, 2);
    structLava(16, 0, 11, 2);

    platform.add(new Platform(4,
                              5,
                              18 * Grid::TileSize,
                              18 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              18 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 7 * Grid::TileSize,
                              true));
    platform.add(new Platform(4,
                              5,
                              22 * Grid::TileSize,
                              22 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              22 * Grid::TileSize,
                              (float) state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize,
                              true));

    map[167][7]->setBlockID(56);

    // -- TP

    for (int i = 0; i < 3; i++)
    {
        map[60][5 + i]->setBlockID(171);
        map[124][5 + i]->setBlockID(171);
    }

    for (int i = 0; i < 3; i++)
    {
        map[78][9 + i]->setBlockID(169);
    }

    for (int i = 0; i < 3; i++)
    {
        map[138][9 + i]->setBlockID(169);
    }

    for (int i = 0; i < 3; i++)
    {
        map[138][2 + i]->setBlockID(170);
    }

    // -- TP

    structGND(167, 0, 1, 2);
    structLava(168, 0, 3, 2);

    structGND(168, 8, 1, 1);
    structGND(170, 8, 4, 1);
    structGND(174, 5, 6, 4);

    structGND(171, 0, 85, 2);

    structGND(182, 8, 3, 1);
    structGND(183, 4, 3, 1);

    structGND(187, 8, 7, 1);
    structGND(188, 4, 7, 1);

    structGND(196, 8, 3, 1);
    structGND(197, 4, 3, 1);

    structGND(201, 5, 1, 4);
    structGND(203, 2, 1, 1);
    structGND(204, 2, 1, 2);
    structGND(205, 2, 19, 3);
    structGND(202, 8, 15, 1);

    structGND(227, 2, 3, 3);
    structGND(232, 2, 8, 3);
    structGND(242, 2, 2, 3);
    structGND(246, 2, 2, 3);
    structGND(250, 2, 6, 3);

    structGND(196, 12, 94, 1);

    structBridge(256, 4, 13);
    structLava(256, 0, 13, 2);

    structGND(269, 0, 3, 6);
    structGND(270, 9, 2, 3);
    structGND(272, 0, 18, 2);
}

void Map::loadLVL_8_1()
{
    clearMap();

    mapWidth = 440;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_8_1();
    loadPipeEventsLVL_8_1();

    structGND(0, 0, 46, 2);
    structGND(47, 0, 1, 2);
    structGND(49, 0, 2, 2);
    structGND(52, 0, 2, 2);
    structGND(55, 0, 2, 2);
    structGND(58, 0, 111, 2);
    structGND(170, 0, 1, 2);
    structGND(172, 0, 2, 2);
    structGND(175, 0, 1, 2);
    structGND(177, 0, 2, 2);
    structGND(180, 0, 17, 2);
    structGND(198, 0, 1, 2);
    structGND(200, 0, 1, 2);
    structGND(202, 0, 19, 2);
    structGND(227, 0, 10, 2);
    structGND(238, 0, 2, 2);
    structGND(242, 0, 2, 2);
    structGND(246, 0, 44, 2);
    structGND(293, 0, 2, 2);
    structGND(298, 0, 16, 2);
    structGND(319, 0, 1, 2);
    structGND(324, 0, 35, 2);
    structGND(360, 0, 1, 2);
    structGND(362, 0, 1, 2);
    structGND(364, 0, 1, 2);
    structGND(366, 0, 34, 2);

    structCastleBig(-2, 2);
    structCastleSmall(380, 2);

    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);
    structCloud(222, 10, 2);
    structCloud(237, 11, 1);
    structCloud(240, 10, 2);
    structCloud(258, 10, 1);
    structCloud(267, 11, 1);
    structCloud(270, 10, 2);
    structCloud(285, 11, 1);
    structCloud(288, 10, 2);
    structCloud(306, 10, 1);
    structCloud(315, 11, 1);
    structCloud(318, 10, 2);
    structCloud(333, 11, 1);
    structCloud(336, 10, 2);
    structCloud(354, 10, 1);
    structCloud(363, 11, 1);
    structCloud(366, 10, 2);
    structCloud(381, 11, 1);
    structCloud(384, 10, 2);

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(24, 2, 1, false);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(109, 2, 1, false);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(139, 2, 1, true);
    structTree(155, 2, 1, false);
    structTree(157, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(184, 2, 1, false);
    structTree(187, 2, 1, true);

    structTree(379, 2, 1, true);
    structTree(357, 2, 1, true);
    structTree(349, 2, 1, true);
    structTree(347, 2, 1, false);
    structTree(331, 2, 1, true);
    structTree(328, 2, 1, false);
    structTree(309, 2, 1, true);
    structTree(311, 2, 1, false);
    structTree(312, 2, 1, false);
    structTree(299, 2, 1, false);
    structTree(301, 2, 1, true);
    structTree(283, 2, 1, true);
    structTree(261, 2, 1, true);
    structTree(263, 2, 1, false);
    structTree(264, 2, 1, false);
    structTree(253, 2, 1, true);
    structTree(251, 2, 1, false);
    structTree(232, 2, 1, false);
    structTree(235, 2, 1, true);
    structTree(213, 2, 1, true);
    structTree(215, 2, 1, false);
    structTree(216, 2, 1, false);
    structTree(203, 2, 1, false);
    structTree(205, 2, 1, true);

    structFence(185, 2, 1);
    structFence(182, 2, 2);
    structFence(158, 2, 4);
    structFence(134, 2, 2);
    structFence(137, 2, 1);
    structFence(110, 2, 4);
    structFence(86, 2, 2);
    structFence(89, 2, 1);
    structFence(62, 2, 4);
    structFence(38, 2, 2);
    structFence(41, 2, 1);
    structFence(14, 2, 4);

    structFence(206, 2, 4);
    structFence(230, 2, 2);
    structFence(233, 2, 1);
    structFence(254, 2, 4);
    structFence(281, 2, 1);
    structFence(302, 2, 4);
    structFence(326, 2, 2);
    structFence(329, 2, 1);
    structFence(350, 2, 4);
    structFence(374, 2, 4);

    structPipe(35, 2, 3);
    structPipe(76, 2, 3);
    structPipe(82, 2, 2);
    structPipe(94, 2, 3);
    structPipe(104, 2, 3);
    structPipe(115, 2, 1);
    structPipe(140, 2, 2);

    struckBlockQ2(80, 6, 1);
    map[80][6]->setSpawnMushroom(true);
    struckBlockQ2(158, 5, 1);

    structCoins(64, 6, 1, 1);
    structCoins(89, 6, 1, 1);
    structCoins(98, 6, 1, 1);
    structCoins(109, 10, 2, 1);

    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(184, 6, 8, 1);
    structBrick(154, 9, 8, 1);
    map[158][9]->setNumOfUse(8);
    structBrick(184, 6, 8, 1);
    map[186][6]->setSpawnStar(true);

    structGND2(153, 2, 1, 4);
    structGND2(163, 2, 1, 4);

    structGND2(303, 2, 1, 2);
    structGND2(307, 2, 1, 2);

    structGND2(210, 2, 1, 2);
    structGND2(360, 2, 1, 2);
    structGND2(362, 2, 1, 4);
    structGND2(364, 2, 1, 6);
    structGND2(366, 2, 2, 8);
    structGND2(275, 2, 6, true);

    structPipe(344, 2, 2);
    structPipe(355, 2, 1);
    structPipe(246, 2, 4);
    structPipe(242, 2, 3);
    structPipe(238, 2, 2);

    structCoins(223, 6, 2, 1);
    structCoins(283, 6, 2, 1);
    structCoins(291, 6, 1, 1);
    structCoins(296, 6, 1, 1);
    structCoins(316, 6, 2, 1);
    structCoins(321, 6, 2, 1);

    structGND2(376, 2, 1, 1);
    structEnd(376, 3, 9);

    levelType = 1;

    structGND(410, 0, 17, 2);

    structBrick(410, 2, 1, 11);
    structBrick(413, 5, 10, 1);
    structBrick(413, 9, 10, 4);
    structBrick(423, 4, 2, 9);

    map[422][5]->setNumOfUse(10);

    structCoins(413, 2, 9, 1);
    structCoins(414, 6, 8, 1);

    structPipeVertical(425, 2, 10);
    structPipeHorizontal(423, 2, 1);

    levelType = 0;
}

void Map::loadLVL_8_2()
{
    clearMap();

    mapWidth = 400;
    mapHeight = 25;
    levelType = 0;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_8_2();
    loadPipeEventsLVL_8_2();

    structBulletBill(85, 2, 0);
    structBulletBill(93, 3, 0);
    structBulletBill(93, 1, 0);
    structBulletBill(105, 2, 0);
    structBulletBill(115, 1, 0);
    structBulletBill(119, 6, 0);
    structBulletBill(125, 2, 1);
    structBulletBill(175, 2, 0);
    structBulletBill(191, 1, 0);
    structBulletBill(191, 3, 0);

    structGND(0, 0, 15, 2);
    structGND(16, 0, 5, 2);
    structGND(22, 0, 14, 2);
    structGND(37, 0, 8, 2);
    structGND(46, 0, 4, 2);
    structGND(51, 0, 1, 2);
    structGND(53, 0, 3, 2);
    structGND(57, 0, 6, 2);
    structGND(64, 0, 14, 2);
    structGND(80, 0, 4, 2);
    structGND(85, 0, 53, 2);
    structGND(139, 0, 5, 2);
    structGND(145, 0, 1, 2);
    structGND(147, 0, 1, 2);
    structGND(154, 0, 20, 2);
    structGND(175, 0, 1, 2);
    structGND(179, 0, 23, 2);
    structGND(203, 0, 1, 2);
    structGND(206, 0, 31, 2);

    structCloud(0, 10, 2);
    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 1);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);
    structCloud(222, 10, 2);

    structFence(14, 2, 1);
    structFence(16, 2, 1);
    structFence(38, 2, 4);
    structFence(62, 2, 1);
    structFence(64, 2, 2);
    structFence(86, 2, 4);
    structFence(110, 2, 4);
    structFence(134, 2, 4);
    structFence(158, 2, 4);
    structFence(208, 2, 2);
    structFence(230, 2, 2);

    structCastleSmall(0, 2);
    structCastleSmall(220, 2);

    structTree(232, 2, 1, false);
    structTree(215, 2, 1, false);
    structTree(213, 2, 1, true);
    structTree(187, 2, 1, true);
    structTree(165, 2, 1, true);
    structTree(167, 2, 1, false);
    structTree(168, 2, 1, false);
    structTree(155, 2, 1, false);
    structTree(136, 2, 1, false);
    structTree(139, 2, 1, true);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(107, 2, 1, false);
    structTree(109, 2, 1, true);
    structTree(88, 2, 1, false);
    structTree(91, 2, 1, true);
    structTree(69, 2, 1, true);
    structTree(71, 2, 1, false);
    structTree(72, 2, 1, false);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(40, 2, 1, false);
    structTree(43, 2, 1, true);
    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);

    structGND2(206, 2, 2, 8);
    structGND2(203, 2, 1, 5);
    structGND2(199, 2, 3, true);
    structGND2(182, 2, 5, true);

    structPipe(163, 2, 1);
    structPipe(156, 2, 3);
    structPipe(142, 2, 1);
    structPipe(131, 2, 1);

    structBrick(118, 5, 1, 1);
    structBrick(120, 5, 1, 1);
    map[120][5]->setNumOfUse(8);
    structGND2(119, 5, 1, 1);
    structBrick(110, 5, 2, 1);
    structBrick(99, 5, 2, 1);
    map[100][5]->setSpawnMushroom(true);

    structBrick(77, 5, 2, 1);
    structBrick(43, 9, 33, 1);
    map[44][9]->setSpawnMushroom(true);
    map[44][9]->setPowerUP(false);

    addSpring({44 * Grid::TileSize, 336});

    struckBlockQ(29, 5, 4);

    structGND2(17, 2, 4, true);
    structGND2(22, 2, 1, 6);
    structGND2(23, 2, 1, 7);
    structGND2(24, 2, 2, 8);

    structGND2(216, 2, 1, 1);
    structEnd(216, 3, 9);

    // -- MAP 8-2-2

    levelType = 1;

    structGND(240, 0, 17, 2);

    structBrick(239, 2, 1, 18);
    structBrick(240, 2, 1, 11);
    structBrick(244, 7, 1, 2);
    structBrick(245, 7, 5, 1);
    structBrick(250, 7, 1, 6);
    structBrick(251, 8, 2, 1);
    structBrick(244, 12, 6, 1);

    structBrick(254, 7, 1, 1);
    map[254][7]->setNumOfUse(8);

    structCoins(245, 8, 5, 2);

    structPipeVertical(255, 2, 10);
    structPipeHorizontal(253, 2, 1);

    levelType = 0;
}

void Map::loadLVL_8_3()
{
    clearMap();

    mapWidth = 240;
    mapHeight = 25;
    levelType = 0;
    mapTime = 300;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_8_3();

    structGND(0, 0, 69, 2);
    structGND(71, 0, 4, 2);
    structGND(77, 0, 47, 2);
    structGND(126, 0, 2, 2);
    structGND(130, 0, 67, 2);
    structGND(208, 0, 31, 2);

    structBulletBill(18, 2, 0);
    structBulletBill(34, 2, 1);
    structBulletBill(86, 2, 0);
    structBulletBill(86, 2, 0);
    structBulletBill(86, 2, 0);
    structBulletBill(86, 2, 0);
    structBulletBill(86, 2, 0);

    structCloud(0, 10, 2);
    structCloud(18, 10, 1);
    structCloud(27, 11, 1);
    structCloud(30, 10, 2);
    structCloud(45, 11, 1);
    structCloud(48, 10, 2);
    structCloud(66, 10, 1);
    structCloud(75, 11, 1);
    structCloud(78, 10, 2);
    structCloud(93, 11, 1);
    structCloud(96, 10, 2);
    structCloud(114, 10, 1);
    structCloud(123, 11, 1);
    structCloud(126, 10, 2);
    structCloud(141, 11, 1);
    structCloud(144, 10, 2);
    structCloud(162, 10, 1);
    structCloud(171, 11, 1);
    structCloud(174, 10, 2);
    structCloud(189, 11, 1);
    structCloud(192, 10, 2);
    structCloud(210, 10, 1);
    structCloud(219, 11, 1);

    structCastleSmall(0, 2);

    structTree(11, 2, 1, false);
    structTree(13, 2, 1, true);
    structTree(21, 2, 1, true);
    structTree(23, 2, 1, false);
    structTree(59, 2, 1, false);
    structTree(61, 2, 1, true);
    structTree(107, 2, 1, false);
    structTree(117, 2, 1, true);
    structTree(119, 2, 1, false);
    structTree(120, 2, 1, false);
    structTree(167, 2, 1, false);
    structTree(213, 2, 1, true);
    structTree(215, 2, 1, false);
    structTree(216, 2, 1, false);

    structGND2(195, 2, 1, 2);
    structGND2(198, 3, 1, 1);
    structGND2(200, 5, 1, 1);
    structGND2(202, 7, 1, 1);
    structGND2(204, 9, 2, 1);

    structGND2(95, 2, 1, 3);
    structGND2(109, 2, 2, 4);
    structGND2(71, 2, 4, false);

    structBrick(115, 5, 8, 1);
    structBrick(115, 9, 8, 1);
    map[116][9]->setSpawnMushroom(true);
    structBrick(60, 5, 8, 1);
    structBrick(60, 9, 8, 1);
    map[66][9]->setSpawnMushroom(true);

    structFence(208, 2, 2);
    structFence(87, 2, 1);
    structFence(62, 2, 4);
    structFence(14, 2, 4);
    structFence(111, 2, 3);

    structPipe(53, 2, 3);
    structPipe(126, 2, 3);
    structPipe(168, 2, 2);

    structCastleWall(24, 2, 8, 6);
    structCastleWall(37, 2, 14, 6);
    structCastleWall(79, 2, 6, 6);
    structCastleWall(88, 2, 6, 6);
    structCastleWall(97, 2, 10, 6);
    structCastleWall(132, 2, 34, 6);
    structCastleWall(172, 2, 20, 6);

    structBrick(190, 5, 1, 1);
    map[190][5]->setNumOfUse(10);

    structCastleBig(220, 2);
    structCastleWall(229, 2, 10, 6);

    structGND2(214, 2, 1, 1);
    structEnd(214, 3, 9);
}

void Map::loadLVL_8_4()
{
    auto& state = Game::getGameState();
    clearMap();

    mapWidth = 480;
    mapHeight = 25;
    levelType = 3;
    mapTime = 400;

    // ---------- LOAD LISTS ----------

    createMap();

    loadMinionsLVL_8_4();
    loadPipeEventsLVL_8_4();

    structGND(0, 0, 369, 2);
    structGND(0, 12, 369, 1);

    structGND(0, 0, 6, 5);
    structGND(0, 5, 5, 1);
    structGND(0, 6, 4, 1);
    structGND(0, 7, 3, 1);

    structLava(6, 0, 5, 2);

    structGND(11, 0, 55, 2);

    structLava(66, 0, 9, 2);

    structGND(62, 2, 4, 3);

    structGND(75, 0, 21, 5);
    structGND(76, 8, 4, 1);

    structPipe(19, 0, 3);
    structPipe(51, 0, 3);
    structPipe(81, 0, 6);
    structPipe(90, 0, 7);
    structPipe(126, 0, 3);
    structPipe(133, 0, 4);
    structPipe(143, 0, 3);
    structPipe(153, 0, 4);
    structPipe(215, 0, 3);

    structLava(155, 0, 3, 2);

    struckBlockQ2(161, 5, 1);

    structGND(163, 5, 2, 1);
    structPipe(163, 6, 2);

    platform.add(new Platform(4,
                              3,
                              68 * Grid::TileSize - Grid::HalfTile,
                              71 * Grid::TileSize + Grid::HalfTile,
                              state.gameHeight - Grid::HalfTile - Grid::TileSize,
                              state.gameHeight - Grid::HalfTile - Grid::TileSize,
                              68 * Grid::TileSize - Grid::HalfTile,
                              (float) state.gameHeight - Grid::HalfTile - 30,
                              true));

    for (int i = 0; i < 10; i++)
    {
        map[110][2 + i]->setBlockID(169);
    }

    for (int i = 0; i < 10; i++)
    {
        map[191][2 + i]->setBlockID(170);
    }

    structGND(218, 2, 22, 3);
    structGND(244, 2, 16, 3);

    structLava(240, 0, 4, 2);

    for (int i = 0; i < 10; i++)
    {
        map[274][2 + i]->setBlockID(171);
    }

    structPipe(302, 0, 3);

    structPipe(224, 0, 6);
    structPipe(232, 0, 7);
    structPipe(248, 0, 6);

    structPipe(309, 0, 3);

    structLava(320, 0, 5, 2);

    structGND(325, 2, 6, 3);
    structGND(325, 10, 6, 2);

    structBridge(331, 4, 13);
    structLava(331, 0, 13, 2);

    structGND(344, 2, 3, 4);
    structGND(345, 9, 2, 3);

    levelType = 2;

    structWater(392, 2, 67, 11);
    structPipeHorizontal(458, 6, 1);

    levelType = 7;

    structGND(385, 0, 7, 13);
    structGND(392, 0, 79, 2);
    structGND(396, 2, 12, 3);
    structGND(401, 5, 7, 1);

    structGND(396, 10, 12, 3);
    structGND(401, 9, 7, 1);

    structGND(408, 12, 63, 1);

    structGND(429, 2, 3, 3);
    structGND(429, 9, 3, 3);

    structGND(457, 2, 14, 4);
    structGND(459, 6, 12, 3);
    structGND(457, 9, 14, 3);

    structPipe(393, 0, 3);

    levelType = 3;
}

// ----- POS 0 = TOP, 1 = BOT
void Map::spawnPowerUp(int nX, int nY)
{
    auto& state = Game::getGameState();
    auto& music = Game::getMusic();
    if (map[nX][nY]->getPowerUP() && player->getPowerLVL() != 0)
    {
        addMinion(Grid::TileSize * nX,
                  new Flower(Grid::TileSize * nX, state.gameHeight - Grid::HalfTile - Grid::TileSize * nY, nX, nY));
    }
    else
    {
        addMinion(Grid::TileSize * nX,
                  new Mushroom(Grid::TileSize * nX,
                               state.gameHeight - Grid::HalfTile - Grid::TileSize * nY,
                               map[nX][nY]->getPowerUP(),
                               nX,
                               nY));
    }

    music.playChunk(Music::eChunk::cMUSHROOMAPPER);
}

void Map::spawnBlockCoin(int nX, int nY)
{
    auto& music = Game::getMusic();
    coin.add(
        new Coin({nX * Grid::TileSize + 7, Game::getGameState().gameHeight - nY * Grid::TileSize - 48}));
    player->setScore(player->getScore() + 200);
    player->setCoins(player->getCoins() + 1);
    music.playChunk(Music::eChunk::cCOIN);
}

bool Map::blockUse(int nX, int nY, int blockID, BlockHitSide POS)
{
    auto& music = Game::getMusic();
    if (POS == BlockHitSide::Top)
    {
        switch (blockID)
        {
            case 8:
            case 55: // ----- BlockQ
                if (map[nX][nY]->getSpawnMushroom())
                {
                    spawnPowerUp(nX, nY);
                }
                else
                {
                    spawnBlockCoin(nX, nY);
                }

                if (map[nX][nY]->getNumOfUse() > 1)
                {
                    map[nX][nY]->setNumOfUse(map[nX][nY]->getNumOfUse() - 1);
                }
                else
                {
                    map[nX][nY]->setNumOfUse(0);
                    map[nX][nY]->setBlockID(getThemedBlockID(9, 56));
                }

                map[nX][nY]->startBlockAnimation();
                checkCollisionOnTopOfTheBlock(nX, nY);
                break;
            case 13:
            case 28:
            case 81: // ----- Brick
                if (map[nX][nY]->getSpawnStar())
                {
                    map[nX][nY]->setBlockID(getThemedBlockID(9, 56, 80));
                    addMinion(
                        Grid::TileSize * nX,
                        new Star(Grid::TileSize * nX,
                                 Game::getGameState().gameHeight - Grid::HalfTile - Grid::TileSize * nY,
                                 nX,
                                 nY));
                    map[nX][nY]->startBlockAnimation();
                    Game::getMusic().playChunk(Music::eChunk::cMUSHROOMAPPER);
                }
                else if (map[nX][nY]->getSpawnMushroom())
                {
                    map[nX][nY]->setBlockID(getThemedBlockID(9, 56, 80));
                    spawnPowerUp(nX, nY);
                    map[nX][nY]->startBlockAnimation();
                }
                else if (map[nX][nY]->getNumOfUse() > 0)
                {
                    spawnBlockCoin(nX, nY);

                    map[nX][nY]->setNumOfUse(map[nX][nY]->getNumOfUse() - 1);
                    if (map[nX][nY]->getNumOfUse() == 0)
                    {
                        map[nX][nY]->setBlockID(getThemedBlockID(9, 56, 80));
                    }

                    map[nX][nY]->startBlockAnimation();
                }
                else
                {
                    if (player->getPowerLVL() > 0)
                    {
                        map[nX][nY]->setBlockID(0);
                        blockDebris.add(new BlockDebris(
                            nX * Grid::TileSize,
                            Game::getGameState().gameHeight - 48 - nY * Grid::TileSize));
                        music.playChunk(Music::eChunk::cBLOCKBREAK);
                    }
                    else
                    {
                        map[nX][nY]->startBlockAnimation();
                        music.playChunk(Music::eChunk::cBLOCKHIT);
                    }
                }

                checkCollisionOnTopOfTheBlock(nX, nY);
                break;
            case 24: // ----- BlockQ2
                if (map[nX][nY]->getSpawnMushroom())
                {
                    spawnPowerUp(nX, nY);
                }
                else
                {
                    spawnBlockCoin(nX, nY);
                    map[nX][nY]->startBlockAnimation();
                }

                map[nX][nY]->setBlockID(getThemedBlockID(9, 56, 80));
                checkCollisionOnTopOfTheBlock(nX, nY);
                break;
            case 128:
            case 129:
                spawnVine(nX, nY, blockID);
                map[nX][nY]->setBlockID(blockID == 128 ? 9 : 56);
                map[nX][nY]->startBlockAnimation();
                break;
            default:
                break;
        }
    }
    else if (POS == BlockHitSide::Bottom)
    {
        switch (blockID)
        {
            case 21:
            case 23:
            case 31:
            case 33:
            case 98:
            case 100:
            case 113:
            case 115:
            case 137:
            case 139:
            case 177:
            case 179: // Pipe
                pipeUse();
                break;
            case 40:
            case 41:
            case 123:
            case 124:
            case 182: // End
                endUse();
                break;
            case 82:
                endBoss();
                break;
            default:
                break;
        }
    }

    switch (blockID)
    {
        case 29:
        case 71:
        case 72:
        case 73: // COIN
            map[nX][nY]->setBlockID(levelType == 2 ? 94 : 0);
            player->addCoin();
            music.playChunk(Music::eChunk::cCOIN);
            return false;
            break;
        case 36:
        case 38:
        case 60:
        case 62:
        case 103:
        case 105:
        case 118:
        case 120: // Pipe
            pipeUse();
            break;
        case 127: // BONUS END
            endBonus();
            break;
        case 169:
        case 170:
        case 171:
            tpUse(blockID - 169);
            break;
        default:
            break;
    }

    return true;
}

void Map::pipeUse()
{
    for (auto& p: pipe)
    {
        p->checkUse();
    }
}

void Map::endUse()
{
    auto& state = Game::getGameState();
    auto& music = Game::getMusic();
    inEvent = true;

    event->resetData();
    player->resetJump();
    player->stopMove();

    event->newUnderWater = false;

    music.stopMusic();
    music.playChunk(Music::eChunk::cLEVELEND);

    event->eventTypeID = Event::eventType::eEnd;

    if (player->getPos().y < (float)state.gameHeight - Grid::HalfTile - 10 * Grid::TileSize)
    {
        flag->points = 5000;
    }
    else if (player->getPos().y < (float)state.gameHeight - Grid::HalfTile - 8 * Grid::TileSize)
    {
        flag->points = 2000;
    }
    else if (player->getPos().y < (float)state.gameHeight - Grid::HalfTile - 6 * Grid::TileSize)
    {
        flag->points = 500;
    }
    else if (player->getPos().y < (float)state.gameHeight - Grid::HalfTile - 4 * Grid::TileSize)
    {
        flag->points = 200;
    }
    else
    {
        flag->points = 100;
    }

    event->oldDir.add(Event::animationType::eRIGHTEND);
    event->oldLength.add(player->getHitBoxX());

    event->oldDir.add(Event::animationType::eENDBOT1);
    event->oldLength.add((int) ((float)(state.gameHeight - Grid::HalfTile - Grid::TileSize * 2)
                            - player->getPos().y - (float)player->getHitBoxY() - 2));

    event->oldDir.add(Event::animationType::eENDBOT2);
    event->oldLength.add((int) ((float)(state.gameHeight - Grid::HalfTile - Grid::TileSize * 2)
                            - player->getPos().y - (float)player->getHitBoxY() - 2));

    event->oldDir.add(Event::animationType::eRIGHTEND);
    event->oldLength.add(player->getHitBoxX());

    event->oldDir.add(Event::animationType::eBOTRIGHTEND);
    event->oldLength.add(32);

    event->oldDir.add(Event::animationType::eRIGHTEND);
    event->oldLength.add(132);

    event->speed = 3;

    switch (currentLevelID)
    {
        case 0:
        {
            event->newLevelType = 100;

            event->delay = 1500;
            event->newCurrentLevel = 1;
            event->inEvent = true;

            event->newMapXPos = -210 * Grid::TileSize;
            event->newPlayerXPos = 64;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = false;

            player->setMoveDirection(true);

            event->reDrawX.add(204);
            event->reDrawY.add(2);
            event->reDrawX.add(204);
            event->reDrawY.add(3);
            event->reDrawX.add(205);
            event->reDrawY.add(2);
            event->reDrawX.add(205);
            event->reDrawY.add(3);
            break;
        }
        case 1:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = 2;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(309);
            event->reDrawY.add(2);
            event->reDrawX.add(309);
            event->reDrawY.add(3);
            event->reDrawX.add(310);
            event->reDrawY.add(2);
            event->reDrawX.add(310);
            event->reDrawY.add(3);
            break;
        }
        case 2:
        {
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = 3;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            event->reDrawX.add(159);
            event->reDrawY.add(2);
            event->reDrawX.add(159);
            event->reDrawY.add(3);
            event->reDrawX.add(160);
            event->reDrawY.add(2);
            event->reDrawX.add(160);
            event->reDrawY.add(3);
            break;
        }
        case 4:
        {
            event->newLevelType = 100;

            event->delay = 1500;
            event->newCurrentLevel = 5;
            event->inEvent = true;

            event->newMapXPos = -220 * Grid::TileSize;
            event->newPlayerXPos = 64;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = false;

            player->setMoveDirection(true);

            event->reDrawX.add(206);
            event->reDrawY.add(2);
            event->reDrawX.add(206);
            event->reDrawY.add(3);
            event->reDrawX.add(207);
            event->reDrawY.add(2);
            event->reDrawX.add(207);
            event->reDrawY.add(3);
            break;
        }
        case 5:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = 6;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            event->reDrawX.add(299);
            event->reDrawY.add(2);
            event->reDrawX.add(299);
            event->reDrawY.add(3);
            event->reDrawX.add(300);
            event->reDrawY.add(2);
            event->reDrawX.add(300);
            event->reDrawY.add(3);
            break;
        }
        case 6:
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            event->reDrawX.add(232);
            event->reDrawY.add(2);
            event->reDrawX.add(232);
            event->reDrawY.add(3);
            event->reDrawX.add(234);
            event->reDrawY.add(2);
            event->reDrawX.add(234);
            event->reDrawY.add(3);
            break;
        case 8:
            event->newLevelType = 4;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(206);
            event->reDrawY.add(2);
            event->reDrawX.add(206);
            event->reDrawY.add(3);
            event->reDrawX.add(207);
            event->reDrawY.add(2);
            event->reDrawX.add(207);
            event->reDrawY.add(3);
            break;
        case 9:
            event->newLevelType = 4;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(215);
            event->reDrawY.add(2);
            event->reDrawX.add(215);
            event->reDrawY.add(3);
            event->reDrawX.add(216);
            event->reDrawY.add(2);
            event->reDrawX.add(216);
            event->reDrawY.add(3);
            break;
        case 10:
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            player->setMoveDirection(true);

            event->reDrawX.add(158);
            event->reDrawY.add(2);
            event->reDrawX.add(158);
            event->reDrawY.add(3);
            event->reDrawX.add(159);
            event->reDrawY.add(2);
            event->reDrawX.add(159);
            event->reDrawY.add(3);
            break;
        case 12:
        {
            event->newLevelType = 100;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = true;

            event->newMapXPos = -240 * Grid::TileSize;
            event->newPlayerXPos = 64;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = false;

            player->setMoveDirection(true);

            event->reDrawX.add(231);
            event->reDrawY.add(2);
            event->reDrawX.add(231);
            event->reDrawY.add(3);
            event->reDrawX.add(232);
            event->reDrawY.add(2);
            event->reDrawX.add(232);
            event->reDrawY.add(3);
            break;
            case 13:
                event->newLevelType = 0;

                event->delay = 1500;
                event->newCurrentLevel = currentLevelID + 1;
                event->inEvent = false;

                event->newMapXPos = 0;
                event->newPlayerXPos = 84;
                event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
                event->newMoveMap = true;

                player->setMoveDirection(true);

                event->reDrawX.add(419);
                event->reDrawY.add(2);
                event->reDrawX.add(419);
                event->reDrawY.add(3);
                event->reDrawX.add(420);
                event->reDrawY.add(2);
                event->reDrawX.add(420);
                event->reDrawY.add(3);
                break;
            case 14:
                event->newLevelType = 3;

                event->delay = 1500;
                event->newCurrentLevel = currentLevelID + 1;
                event->inEvent = false;

                event->newMapXPos = 0;
                event->newPlayerXPos = 84;
                event->newPlayerYPos = 150;
                event->newMoveMap = true;

                event->oldDir.add(Event::animationType::eRIGHT);
                event->oldLength.add(32);

                flag->castleFlagExtraXPos = Grid::TileSize;

                player->setMoveDirection(true);

                event->reDrawX.add(154);
                event->reDrawY.add(2);
                event->reDrawX.add(154);
                event->reDrawY.add(3);
                event->reDrawX.add(155);
                event->reDrawY.add(2);
                event->reDrawX.add(155);
                event->reDrawY.add(3);
                break;
        }
        case 16:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = -80 * Grid::TileSize;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(205);
            event->reDrawY.add(2);
            event->reDrawX.add(205);
            event->reDrawY.add(3);
            event->reDrawX.add(206);
            event->reDrawY.add(2);
            event->reDrawX.add(206);
            event->reDrawY.add(3);
            break;
        }
        case 17:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(286);
            event->reDrawY.add(2);
            event->reDrawX.add(286);
            event->reDrawY.add(3);
            event->reDrawX.add(287);
            event->reDrawY.add(2);
            event->reDrawX.add(287);
            event->reDrawY.add(3);
            break;
        }
        case 18:
        {
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            player->setMoveDirection(true);

            event->reDrawX.add(159);
            event->reDrawY.add(2);
            event->reDrawX.add(159);
            event->reDrawY.add(3);
            event->reDrawX.add(160);
            event->reDrawY.add(2);
            event->reDrawX.add(160);
            event->reDrawY.add(3);
            break;
        }
        case 20:
        {
            event->newLevelType = 4;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = -85 * Grid::TileSize;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(96);

            flag->castleFlagExtraXPos = 96;

            player->setMoveDirection(true);

            event->reDrawX.add(194);
            event->reDrawY.add(2);
            event->reDrawX.add(194);
            event->reDrawY.add(3);
            event->reDrawX.add(195);
            event->reDrawY.add(2);
            event->reDrawX.add(195);
            event->reDrawY.add(3);
            break;
        }
        case 21:
        {
            event->newLevelType = 4;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            player->setMoveDirection(true);

            event->reDrawX.add(307);
            event->reDrawY.add(2);
            event->reDrawX.add(307);
            event->reDrawY.add(3);
            event->reDrawX.add(308);
            event->reDrawY.add(2);
            event->reDrawX.add(308);
            event->reDrawY.add(3);
            break;
        }
        case 22:
        {
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            player->setMoveDirection(true);

            event->reDrawX.add(174);
            event->reDrawY.add(2);
            event->reDrawX.add(174);
            event->reDrawY.add(3);
            event->reDrawX.add(175);
            event->reDrawY.add(2);
            event->reDrawX.add(175);
            event->reDrawY.add(3);
            break;
        }
        case 24:
        {
            event->newLevelType = 100;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = true;

            event->newMapXPos = -220 * Grid::TileSize;
            event->newPlayerXPos = 64;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = false;

            player->setMoveDirection(true);

            event->reDrawX.add(185);
            event->reDrawY.add(2);
            event->reDrawX.add(185);
            event->reDrawY.add(3);
            event->reDrawX.add(186);
            event->reDrawY.add(2);
            event->reDrawX.add(186);
            event->reDrawY.add(3);
            break;
        }
        case 25:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            event->reDrawX.add(299);
            event->reDrawY.add(2);
            event->reDrawX.add(299);
            event->reDrawY.add(3);
            event->reDrawX.add(300);
            event->reDrawY.add(2);
            event->reDrawX.add(300);
            event->reDrawY.add(3);
            break;
        }
        case 26:
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(32);

            flag->castleFlagExtraXPos = Grid::TileSize;

            event->reDrawX.add(232);
            event->reDrawY.add(2);
            event->reDrawX.add(232);
            event->reDrawY.add(3);
            event->reDrawX.add(233);
            event->reDrawY.add(2);
            event->reDrawX.add(233);
            event->reDrawY.add(3);
            break;
        case 28:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(382);
            event->reDrawY.add(2);
            event->reDrawX.add(382);
            event->reDrawY.add(3);
            event->reDrawX.add(383);
            event->reDrawY.add(2);
            event->reDrawX.add(383);
            event->reDrawY.add(3);
            break;
        }
        case 29:
        {
            event->newLevelType = 0;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->reDrawX.add(222);
            event->reDrawY.add(2);
            event->reDrawX.add(222);
            event->reDrawY.add(3);
            event->reDrawX.add(223);
            event->reDrawY.add(2);
            event->reDrawX.add(223);
            event->reDrawY.add(3);
            break;
        }
        case 30:
        {
            event->newLevelType = 3;

            event->delay = 1500;
            event->newCurrentLevel = currentLevelID + 1;
            event->inEvent = false;

            event->newMapXPos = 0;
            event->newPlayerXPos = 84;
            event->newPlayerYPos = 150;
            event->newMoveMap = true;

            player->setMoveDirection(true);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(128);

            flag->castleFlagExtraXPos = 128;

            event->reDrawX.add(224);
            event->reDrawY.add(2);
            event->reDrawX.add(224);
            event->reDrawY.add(3);
            event->reDrawX.add(225);
            event->reDrawY.add(2);
            event->reDrawX.add(225);
            event->reDrawY.add(3);
            break;
        }
    }

    event->oldDir.add(Event::animationType::eENDPOINTS);
    event->oldLength.add(mapTime);

    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(128);
}

void Map::endBoss()
{
    auto& state = Game::getGameState();
    auto& music = Game::getMusic();
    inEvent = true;

    event->resetData();
    player->resetJump();
    player->stopMove();

    event->endGame = false;

    switch (currentLevelID)
    {
        case 31:
            event->endGame = true;
            break;
        default:
            music.stopMusic();
            music.playChunk(Music::eChunk::cCASTLEEND);
            break;
    }

    event->eventTypeID = Event::eventType::eBossEnd;

    event->speed = 3;

    event->newLevelType = 0;
    event->newCurrentLevel = currentLevelID + 1;
    event->newMoveMap = true;
    event->delay = 500;
    event->inEvent = false;

    event->newMapXPos = 0;
    event->newPlayerXPos = 64;
    event->newPlayerYPos = state.gameHeight - 48 - player->getHitBoxY();
    event->newMoveMap = true;

    switch (currentLevelID)
    {
        case 7:
            event->newLevelType = 4;
            break;
        case 19:
            event->newLevelType = 4;
            break;
    }

    bool addOne = false;

    if (map[getBlockIDX((int) getPlayerCenterX())][6]->getBlockID() == 82)
    {
        event->oldDir.add(Event::animationType::eBOT);
        event->oldLength.add((int) ((float)(state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize)
                                    - (player->getPos().y + (float)player->getHitBoxY())));
    }
    else
    {
        event->oldDir.add(Event::animationType::eBOTRIGHTEND);
        event->oldLength.add((int) ((float)(state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize)
                                    - (player->getPos().y + (float)player->getHitBoxY())));

        event->oldDir.add(Event::animationType::eRIGHT);
        event->oldLength.add((int) ((float)(Grid::TileSize - state.gameHeight - Grid::HalfTile - 5 * Grid::TileSize)
                                    - (player->getPos().y + (float)player->getHitBoxY())));
        addOne = true;
    }

    event->oldDir.add(Event::animationType::eBOSSEND1);
    event->oldLength.add(1);
    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(10);

    event->oldDir.add(Event::animationType::eBOSSEND2);
    event->oldLength.add(1);
    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(3);

    for (int i = 0; i < 6; i++)
    {
        event->oldDir.add(Event::animationType::eBOSSEND3);
        event->oldLength.add(2 + i);
        event->oldDir.add(Event::animationType::eNOTHING);
        event->oldLength.add(3);
    }

    event->oldDir.add(Event::animationType::eBOSSEND4);
    event->oldLength.add(1);

    for (int i = 6; i < 12; i++)
    {
        event->oldDir.add(Event::animationType::eBOSSEND3);
        event->oldLength.add(2 + i);
        event->oldDir.add(Event::animationType::eNOTHING);
        event->oldLength.add(3);
    }

    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(90);

    if (currentLevelID == 31)
    {
        music.stopMusic();
        music.playChunk(Music::eChunk::cPRINCESSMUSIC);
    }

    event->oldDir.add(Event::animationType::eBOTRIGHTBOSS);
    event->oldLength.add(8 * Grid::TileSize);

    switch (currentLevelID)
    {
        case 31:
            event->oldDir.add(Event::animationType::eENDGAMEBOSSTEXT1);
            event->oldLength.add(getBlockIDX((int) getPlayerCenterX()) * Grid::TileSize + 7 * Grid::TileSize
                                 + (addOne ? 32 : 0));
            break;
        default:
            event->oldDir.add(Event::animationType::eBOSSTEXT1);
            event->oldLength.add(getBlockIDX((int) getPlayerCenterX()) * Grid::TileSize + 7 * Grid::TileSize
                                 + (addOne ? 32 : 0));
            break;
    }

    event->oldDir.add(Event::animationType::eRIGHT);
    event->oldLength.add(2 * Grid::TileSize + Grid::HalfTile);

    event->oldDir.add(Event::animationType::eMARIOSPRITE1);
    event->oldLength.add(1);

    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(90);

    switch (currentLevelID)
    {
        case 31:
            event->oldDir.add(Event::animationType::eENDGAMEBOSSTEXT2);
            event->oldLength.add(getBlockIDX((int) getPlayerCenterX()) * Grid::TileSize + 5 * Grid::TileSize
                                 + (addOne ? 32 : 0) + 28);
            break;
        default:
            event->oldDir.add(Event::animationType::eBOSSTEXT2);
            event->oldLength.add(getBlockIDX((int) getPlayerCenterX()) * Grid::TileSize + 5 * Grid::TileSize
                                 + (addOne ? 32 : 0));
            break;
    }

    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(300 + (currentLevelID == 31 ? 100 : 0));

    switch (currentLevelID)
    {
        case 31:
            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(90);
            break;
    }
}

void Map::endBonus()
{
    inEvent = true;

    event->resetData();
    player->resetJump();
    player->stopMove();

    event->eventTypeID = Event::eventType::eNormal;

    event->speed = 3;

    event->newLevelType = levelType;
    event->newCurrentLevel = currentLevelID;
    event->newMoveMap = true;
    event->delay = 0;
    event->inEvent = false;

    event->newMoveMap = true;

    switch (currentLevelID)
    {
        case 4:
        {
            event->newMapXPos = -158 * Grid::TileSize + Grid::HalfTile;
            event->newPlayerXPos = 128;
            event->newPlayerYPos = -player->getHitBoxY();

            break;
        }
        case 8:
        {
            event->newMapXPos = -158 * Grid::TileSize + Grid::HalfTile;
            event->newPlayerXPos = 128;
            event->newPlayerYPos = -player->getHitBoxY();
            break;
        }
        case 17:
        {
            event->newMapXPos = -207 * Grid::TileSize + Grid::HalfTile;
            event->newPlayerXPos = 128;
            event->newPlayerYPos = -player->getHitBoxY();
            break;
        }
        case 21:
        {
            event->newMapXPos = -243 * Grid::TileSize + Grid::HalfTile;
            event->newPlayerXPos = 128;
            event->newPlayerYPos = -player->getHitBoxY();
            break;
        }
    }

    event->oldDir.add(Event::animationType::eNOTHING);
    event->oldLength.add(1);
}

void Map::playerDeath(bool animation, bool instantDeath)
{
    auto& music = Game::getMusic();
    if ((player->getPowerLVL() == 0 && !player->getUnkillAble()) || instantDeath)
    {
        inEvent = true;

        event->resetData();
        player->resetJump();
        player->stopMove();

        event->delay = 150;
        event->newCurrentLevel = currentLevelID;

        event->newMoveMap = shouldMoveMap;

        event->eventTypeID = Event::eventType::eNormal;

        player->resetPowerLVL();

        if (animation)
        {
            event->speed = 4;
            event->newLevelType = levelType;

            player->setPos({player->getPos().x, player->getPos().y + 4.0f});

            event->oldDir.add(Event::animationType::eDEATHNOTHING);
            event->oldLength.add(30);

            event->oldDir.add(Event::animationType::eDEATHTOP);
            event->oldLength.add(64);

            event->oldDir.add(Event::animationType::eDEATHBOT);
            event->oldLength.add((int) ((float)Game::getGameState().gameHeight - player->getPos().y
                                        + 128));
        }
        else
        {
            event->speed = 4;
            event->newLevelType = levelType;

            event->oldDir.add(Event::animationType::eDEATHTOP);
            event->oldLength.add(1);
        }

        event->oldDir.add(Event::animationType::eNOTHING);
        event->oldLength.add(64);

        if (player->getNumOfLives() > 1)
        {
            event->oldDir.add(Event::animationType::eLOADINGMENU);
            event->oldLength.add(90);

            player->setNumOfLives(player->getNumOfLives() - 1);

            music.stopMusic();
            music.playChunk(Music::eChunk::cDEATH);
        }
        else
        {
            event->oldDir.add(Event::animationType::eGAMEOVER);
            event->oldLength.add(90);

            player->setNumOfLives(player->getNumOfLives() - 1);

            music.stopMusic();
            music.playChunk(Music::eChunk::cDEATH);
        }
    }
    else if (!player->getUnkillAble())
    {
        player->setPowerLVL(player->getPowerLVL() - 1);
    }
}

void Map::startLevelAnimation()
{
    event->newUnderWater = false;

    switch (currentLevelID)
    {
        case 0:

            break;
        case 1:
            event->resetData();
            player->resetJump();
            player->stopMove();

            event->speed = 2;
            event->newLevelType = 1;

            event->delay = 150;
            event->newCurrentLevel = 1;

            event->newMapXPos = 0;
            event->newPlayerXPos = 96;
            event->newPlayerYPos = 64;
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(7 * Grid::TileSize + 4);

            event->oldDir.add(Event::animationType::ePLAYPIPERIGHT);
            event->oldLength.add(1);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(1 * Grid::TileSize - 2);

            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(75);

            event->reDrawX.add(220);
            event->reDrawY.add(2);
            event->reDrawX.add(220);
            event->reDrawY.add(3);
            break;
        case 5:
            event->resetData();
            player->resetJump();
            player->stopMove();

            event->speed = 2;
            event->newLevelType = 2;

            event->delay = 150;
            event->newCurrentLevel = 5;

            event->newMapXPos = 0;
            event->newPlayerXPos = 96;
            event->newPlayerYPos = 64;
            event->newMoveMap = true;
            event->newUnderWater = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(7 * Grid::TileSize + 4);

            event->oldDir.add(Event::animationType::ePLAYPIPERIGHT);
            event->oldLength.add(1);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(1 * Grid::TileSize - 2);

            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(75);

            event->reDrawX.add(230);
            event->reDrawY.add(2);
            event->reDrawX.add(230);
            event->reDrawY.add(3);
            break;
        case 13:
            event->resetData();
            player->resetJump();
            player->stopMove();

            event->speed = 2;
            event->newLevelType = 1;

            event->delay = 150;
            event->newCurrentLevel = currentLevelID;

            event->newMapXPos = 0;
            event->newPlayerXPos = 96;
            event->newPlayerYPos = 64;
            event->newMoveMap = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(7 * Grid::TileSize + 4);

            event->oldDir.add(Event::animationType::ePLAYPIPERIGHT);
            event->oldLength.add(1);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(1 * Grid::TileSize - 2);

            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(75);

            event->reDrawX.add(250);
            event->reDrawY.add(2);
            event->reDrawX.add(250);
            event->reDrawY.add(3);
            break;
        case 25:
            event->resetData();
            player->resetJump();
            player->stopMove();

            event->speed = 2;
            event->newLevelType = 2;

            event->delay = 150;
            event->newCurrentLevel = 25;

            event->newMapXPos = 0;
            event->newPlayerXPos = 96;
            event->newPlayerYPos = 64;
            event->newMoveMap = true;
            event->newUnderWater = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(7 * Grid::TileSize + 4);

            event->oldDir.add(Event::animationType::ePLAYPIPERIGHT);
            event->oldLength.add(1);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(1 * Grid::TileSize - 2);

            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(75);

            event->reDrawX.add(230);
            event->reDrawY.add(2);
            event->reDrawX.add(230);
            event->reDrawY.add(3);
            break;
        case 26:
            event->resetData();
            player->resetJump();
            player->stopMove();

            event->speed = 2;
            event->newLevelType = 2;

            event->delay = 150;
            event->newCurrentLevel = 26;

            event->newMapXPos = 0;
            event->newPlayerXPos = 96;
            event->newPlayerYPos = 64;
            event->newMoveMap = true;
            event->newUnderWater = true;

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(7 * Grid::TileSize + 4);

            event->oldDir.add(Event::animationType::ePLAYPIPERIGHT);
            event->oldLength.add(1);

            event->oldDir.add(Event::animationType::eRIGHT);
            event->oldLength.add(1 * Grid::TileSize - 2);

            event->oldDir.add(Event::animationType::eNOTHING);
            event->oldLength.add(75);

            event->reDrawX.add(230);
            event->reDrawY.add(2);
            event->reDrawX.add(230);
            event->reDrawY.add(3);
            break;
    }
}

void Map::spawnVine(int nX, int nY, int)
{
    if (levelType == 0 || levelType == 4)
    {
        addVine({nX, nY}, 0, 34);
    }
    else
    {
        addVine({nX, nY}, 0, 36);
    }
}

void Map::tpUse(int tpID)
{
    if (currentLevelID == 27)
    {
        switch (tpID)
        {
            case 0:
                if (tp)
                {
                    if (!(-pos.x > 90 * Grid::TileSize))
                    {
                        pos.x -= 64 * Grid::TileSize;
                        tp = false;
                    }
                }
                else
                {
                    if (!(-pos.x < 90 * Grid::TileSize))
                    {
                        pos.x += 64 * Grid::TileSize;
                    }
                }
                break;
            case 1:
                pos.x += 64 * Grid::TileSize;
                tp = false;
                break;
            case 2:
                tp = true;
                break;
        }
    }
    else if (currentLevelID == 31)
    {
        switch (tpID)
        {
            case 0:
                pos.x += 75 * Grid::TileSize;
                break;
            case 1:
                pos.x += 12 * Grid::TileSize;
                break;
            case 2:
                pos.x += 79 * Grid::TileSize;
                break;
        }
    }
}

void Map::structBush(int X, int Y, int size)
{
    // ----- LEFT & RIGHT
    for (int i = 0; i < size; i++)
    {
        map[X + i][Y + i]->setBlockID(5);
        map[X + size + 1 + i][Y + size - 1 - i]->setBlockID(6);
    }

    // ----- CENTER LEFT & RIGHT
    for (int i = 0, k = 1; i < size - 1; i++)
    {
        for (int j = 0; j < k; j++)
        {
            map[X + 1 + i][Y + j]->setBlockID((i % 2 == 0 ? 3 : 4));
            map[X + size * 2 - 1 - i][Y + j]->setBlockID((i % 2 == 0 ? 3 : 4));
        }
        ++k;
    }

    // ----- CENTER
    for (int i = 0; i < size; i++)
    {
        map[X + size][Y + i]->setBlockID((i % 2 == 0 && size != 1 ? 4 : 3));
    }

    // ----- TOP
    map[X + size][Y + size]->setBlockID(7);
}

void Map::structGrass(int X, int Y, int size)
{
    map[X][Y]->setBlockID(10);
    for (int i = 0; i < size; i++)
    {
        map[X + 1 + i][Y]->setBlockID(11);
    }
    map[X + size + 1][Y]->setBlockID(12);
}

void Map::structCloud(int X, int Y, int size)
{
    // ----- LEFT
    map[X][Y]->setBlockID(levelType == 3 ? 148 : 14);
    map[X][Y + 1]->setBlockID(15);

    for (int i = 0; i < size; i++)
    {
        map[X + 1 + i][Y]->setBlockID(levelType == 3 ? 149 : 16);
        map[X + 1 + i][Y + 1]->setBlockID(levelType == 3 ? 150 : 17);
    }

    map[X + size + 1][Y]->setBlockID(18);
    map[X + size + 1][Y + 1]->setBlockID(19);
}

void Map::structGND(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            map[X + i][Y + j]->setBlockID(levelType == 0 || levelType == 4 ? 1
                                          : levelType == 1                 ? 26
                                          : levelType == 2                 ? 92
                                          : levelType == 6                 ? 166
                                          : levelType == 7                 ? 181
                                                                           : 75);
        }
    }
}

void Map::structBonus(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(125);
    }
}

void Map::structBonusEnd(int X)
{
    for (int i = 0; i < 20; i++)
    {
        map[X + i][0]->setBlockID(127);
    }
}

void Map::structUW1(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            map[X + i][Y + j]->setBlockID(93);
        }
    }
}

// ----- true = LEFT, false = RIGHT -----
void Map::structGND2(int X, int Y, int size, bool dir)
{
    int blockID = levelType == 0 || levelType == 4 ? 25 : levelType == 3 ? 167 : 27;

    for (int i = 0, k = 1; i < size; i++)
    {
        for (int j = 0; j < k; j++)
        {
            map[dir ? X + i : X + size - 1 - i][Y + j]->setBlockID(blockID);
        }
        ++k;
    }
}

void Map::structGND2(int X, int Y, int width, int height)
{
    int blockID = levelType == 0 || levelType == 4 ? 25 : levelType == 3 ? 167 : 27;

    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            map[X + i][Y + j]->setBlockID(blockID);
        }
    }
}

void Map::structPipe(int X, int Y, int height)
{
    for (int i = 0; i < height; i++)
    {
        map[X][Y + i]->setBlockID(levelType == 0   ? 20
                                  : levelType == 2 ? 97
                                  : levelType == 4 ? 112
                                  : levelType == 5 ? 136
                                  : levelType == 3 ? 176
                                  : levelType == 7 ? 172
                                                   : 30);
        map[X + 1][Y + i]->setBlockID(levelType == 0   ? 22
                                      : levelType == 2 ? 99
                                      : levelType == 4 ? 114
                                      : levelType == 5 ? 138
                                      : levelType == 3 ? 178
                                      : levelType == 7 ? 174
                                                       : 32);
    }

    map[X][Y + height]->setBlockID(levelType == 0   ? 21
                                   : levelType == 2 ? 98
                                   : levelType == 4 ? 113
                                   : levelType == 5 ? 137
                                   : levelType == 3 ? 177
                                   : levelType == 7 ? 173
                                                    : 31);
    map[X + 1][Y + height]->setBlockID(levelType == 0   ? 23
                                       : levelType == 2 ? 100
                                       : levelType == 4 ? 115
                                       : levelType == 5 ? 139
                                       : levelType == 3 ? 179
                                       : levelType == 7 ? 175
                                                        : 33);
}

void Map::structPipeVertical(int X, int Y, int height)
{
    for (int i = 0; i < height + 1; i++)
    {
        map[X][Y + i]->setBlockID(levelType == 0   ? 20
                                  : levelType == 2 ? 97
                                  : levelType == 4 ? 112
                                                   : 30);
        map[X + 1][Y + i]->setBlockID(levelType == 0   ? 22
                                      : levelType == 2 ? 99
                                      : levelType == 4 ? 114
                                                       : 32);
    }
}

void Map::structPipeHorizontal(int X, int Y, int width)
{
    map[X][Y]->setBlockID(levelType == 0   ? 62
                          : levelType == 2 ? 105
                          : levelType == 4 ? 120
                                           : 38);
    map[X][Y + 1]->setBlockID(levelType == 0   ? 60
                              : levelType == 2 ? 103
                              : levelType == 4 ? 118
                                               : 36);

    for (int i = 0; i < width; i++)
    {
        map[X + 1 + i][Y]->setBlockID(levelType == 0   ? 61
                                      : levelType == 2 ? 104
                                      : levelType == 4 ? 119
                                                       : 37);
        map[X + 1 + i][Y + 1]->setBlockID(levelType == 0   ? 59
                                          : levelType == 2 ? 102
                                          : levelType == 4 ? 117
                                                           : 35);
    }

    map[X + 1 + width][Y]->setBlockID(levelType == 0   ? 58
                                      : levelType == 2 ? 101
                                      : levelType == 4 ? 116
                                                       : 34);
    map[X + 1 + width][Y + 1]->setBlockID(levelType == 0   ? 63
                                          : levelType == 2 ? 106
                                          : levelType == 4 ? 121
                                                           : 39);
}

void Map::structBrick(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            map[X + i][Y + j]->setBlockID(levelType == 0 || levelType == 4 ? 13
                                          : levelType == 3                 ? 81
                                                                           : 28);
        }
    }
}

void Map::struckBlockQ(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(getThemedBlockID(8, 55));
    }
}

void Map::struckBlockQ2(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(24);
    }
}

void Map::structCoins(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j++)
        {
            map[X + i][Y + j]->setBlockID(levelType == 0 || levelType == 4 ? 71
                                          : levelType == 1                 ? 29
                                          : levelType == 2                 ? 73
                                                                           : 29);
        }
    }
}

void Map::structEnd(int X, int Y, int height)
{
    for (int i = 0; i < height; i++)
    {
        map[X][Y + i]->setBlockID(levelType == 4 ? 123 : 40);
    }

    flag = new Flag({X * Grid::TileSize - Grid::HalfTile, Y + height + 72});

    map[X][Y + height]->setBlockID(levelType == 4 ? 124 : 41);

    for (int i = Y + height + 1; i < Y + height + 4; i++)
    {
        map[X][i]->setBlockID(182);
    }
}

void Map::structCastleSmall(int X, int Y)
{
    for (int i = 0; i < 2; i++)
    {
        map[X][Y + i]->setBlockID(levelType == 3 ? 155 : 43);
        map[X + 1][Y + i]->setBlockID(levelType == 3 ? 155 : 43);
        map[X + 3][Y + i]->setBlockID(levelType == 3 ? 155 : 43);
        map[X + 4][Y + i]->setBlockID(levelType == 3 ? 155 : 43);

        map[X + 2][Y + i]->setBlockID(levelType == 3 ? 159 : 47);
    }

    map[X + 2][Y + 1]->setBlockID(levelType == 3 ? 158 : 46);

    for (int i = 0; i < 5; i++)
    {
        map[X + i][Y + 2]->setBlockID(i == 0 || i == 4 ? levelType == 3 ? 157 : 45
                                      : levelType == 3 ? 156
                                                       : 44);
    }

    map[X + 1][Y + 3]->setBlockID(levelType == 3 ? 160 : 48);
    map[X + 2][Y + 3]->setBlockID(levelType == 3 ? 155 : 43);
    map[X + 3][Y + 3]->setBlockID(levelType == 3 ? 161 : 49);

    for (int i = 0; i < 3; i++)
    {
        map[X + i + 1][Y + 4]->setBlockID(levelType == 3 ? 157 : 45);
    }
}

void Map::structCastleBig(int X, int Y)
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            setBlockID(X + i, Y + j, levelType == 3 ? 155 : 43);
            setBlockID(X + i + 7, Y + j, levelType == 3 ? 155 : 43);
        }
    }

    for (int i = 0; i < 3; i++)
    {
        setBlockID(X + 2 + i * 2, Y, levelType == 3 ? 159 : 47);
        setBlockID(X + 2 + i * 2, Y + 1, levelType == 3 ? 158 : 46);
    }

    for (int i = 0; i < 9; i++)
    {
        setBlockID(X + i, Y + 2, levelType == 3 ? 155 : 43);
    }

    for (int i = 0; i < 9; i++)
    {
        if (i < 2 || i > 6)
        {
            setBlockID(X + i, Y + 5, levelType == 3 ? 157 : 45);
        }
        else
        {
            setBlockID(X + i, Y + 5, levelType == 3 ? 156 : 44);
        }
    }

    for (int i = 0; i < 2; i++)
    {
        setBlockID(X + 3 + i * 2, Y, levelType == 3 ? 155 : 43);
        setBlockID(X + 3 + i * 2, Y + 1, levelType == 3 ? 155 : 43);
    }

    for (int i = 0; i < 2; i++)
    {
        setBlockID(X + 3 + i * 2, Y + 3, levelType == 3 ? 159 : 47);
        setBlockID(X + 3 + i * 2, Y + 4, levelType == 3 ? 158 : 46);
    }

    for (int i = 0; i < 3; i++)
    {
        setBlockID(X + 2 + i * 2, Y + 3, levelType == 3 ? 155 : 43);
        setBlockID(X + 2 + i * 2, Y + 4, levelType == 3 ? 155 : 43);
    }

    for (int i = 0; i < 2; i++)
    {
        setBlockID(X + 2, Y + 6 + i, levelType == 3 ? 155 : 43);
        setBlockID(X + 3, Y + 6 + i, levelType == 3 ? 155 : 43);
        setBlockID(X + 5, Y + 6 + i, levelType == 3 ? 155 : 43);
        setBlockID(X + 6, Y + 6 + i, levelType == 3 ? 155 : 43);
    }

    setBlockID(X + 4, Y + 6, levelType == 3 ? 159 : 47);
    setBlockID(X + 4, Y + 7, levelType == 3 ? 158 : 46);

    for (int i = 0; i < 3; i++)
    {
        setBlockID(X + 3 + i, Y + 8, levelType == 3 ? 156 : 44);
    }

    setBlockID(X + 2, Y + 8, levelType == 3 ? 157 : 45);
    setBlockID(X + 6, Y + 8, levelType == 3 ? 157 : 45);

    setBlockID(X + 2, Y + 8, levelType == 3 ? 157 : 45);

    setBlockID(X + 3, Y + 9, levelType == 3 ? 160 : 48);
    setBlockID(X + 4, Y + 9, levelType == 3 ? 155 : 43);
    setBlockID(X + 5, Y + 9, levelType == 3 ? 161 : 49);

    for (int i = 0; i < 3; i++)
    {
        setBlockID(X + 3 + i, Y + 10, levelType == 3 ? 157 : 45);
    }
}

void Map::structCastleWall(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height - 1; j++)
        {
            map[X + i][Y + j]->setBlockID(levelType == 3 ? 155 : 43);
        }
    }

    for (int i = 0; i < width; i++)
    {
        map[X + i][Y + height - 1]->setBlockID(levelType == 3 ? 157 : 45);
    }
}

void Map::structT(int X, int Y, int width, int height)
{
    for (int i = 0; i < height - 1; i++)
    {
        for (int j = 1; j < width - 1; j++)
        {
            map[X + j][Y + i]->setBlockID(levelType == 3 ? 154 : 70);
        }
    }

    for (int i = 1; i < width - 1; i++)
    {
        map[X + i][Y + height - 1]->setBlockID(levelType == 3 ? 152 : 68);
    }

    map[X][Y + height - 1]->setBlockID(levelType == 3 ? 151 : 67);
    map[X + width - 1][Y + height - 1]->setBlockID(levelType == 3 ? 153 : 69);
}

void Map::structTMush(int X, int Y, int width, int height)
{
    for (int i = 0; i < height - 2; i++)
    {
        map[X + width / 2][Y + i]->setBlockID(144);
    }

    map[X + width / 2][Y + height - 2]->setBlockID(143);

    for (int i = 1; i < width - 1; i++)
    {
        map[X + i][Y + height - 1]->setBlockID(141);
    }

    map[X][Y + height - 1]->setBlockID(140);
    map[X + width - 1][Y + height - 1]->setBlockID(142);
}

void Map::structWater(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height - 1; j++)
        {
            map[X + i][Y + j]->setBlockID(levelType == 2 ? 94 : 110);
        }
        map[X + i][Y + height - 1]->setBlockID(levelType == 2 ? 95 : 111);
    }
}

void Map::structLava(int X, int Y, int width, int height)
{
    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height - 1; j++)
        {
            map[X + i][Y + j]->setBlockID(77);
        }
        map[X + i][Y + height - 1]->setBlockID(78);
    }
}

void Map::structBridge(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(76);
    }

    map[X + width - 1][Y + 1]->setBlockID(79);

    map[X + width][6]->setBlockID(82);
    map[X + width + 1][6]->setBlockID(83);
    map[X + width + 1][7]->setBlockID(83);
    map[X + width + 1][8]->setBlockID(83);
}

void Map::structBridge2(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(107);
        map[X + i][Y + 1]->setBlockID(levelType == 4 ? 122 : 108);
    }
}

void Map::structTree(int X, int Y, int height, bool BIG)
{
    for (int i = 0; i < height; i++)
    {
        map[X][Y + i]->setBlockID(91);
    }

    if (BIG)
    {
        map[X][Y + height]->setBlockID(levelType == 4 ? 88 : 85);
        map[X][Y + height + 1]->setBlockID(levelType == 4 ? 89 : 86);
    }
    else
    {
        map[X][Y + height]->setBlockID(levelType == 4 ? 87 : 84);
    }
}

void Map::structFence(int X, int Y, int width)
{
    for (int i = 0; i < width; i++)
    {
        map[X + i][Y]->setBlockID(90);
    }
}

void Map::structPlatformLine(int X)
{
    for (int i = 0; i < mapHeight; i++)
    {
        map[X][i]->setBlockID(109);
    }
}

void Map::structSeeSaw(int X, int Y, int width)
{
    map[X][Y]->setBlockID(levelType == 3 ? 162 : 132);
    map[X + width - 1][Y]->setBlockID(levelType == 3 ? 163 : 133);

    for (int i = 1; i < width - 1; i++)
    {
        map[X + i][Y]->setBlockID(levelType == 3 ? 164 : 134);
    }
}

void Map::structBulletBill(int X, int Y, int hieght)
{
    map[X][Y + hieght + 1]->setBlockID(145);
    map[X][Y + hieght]->setBlockID(146);

    for (int i = 0; i < hieght; i++)
    {
        map[X][Y + i]->setBlockID(147);
    }

    addBulletBillSpawner({X, Y + hieght + 1}, 0);
}

void Map::setBlockID(int X, int Y, int blockID)
{
    if (X >= 0 && X < mapWidth)
    {
        map[X][Y]->setBlockID(blockID);
    }
}

Player& Map::getPlayer()
{
    return *player;
}

Platform* Map::getPlatform(int id)
{
    return platform[id];
}

float Map::getPlayerCenterX()
{
    return (float) player->getHitBox().centerX() - pos.x;
}

int Map::getLevelType()
{
    return levelType;
}

void Map::setLevelType(int levelTypeToUse)
{
    levelType = levelTypeToUse;
}

int Map::getThemedBlockID(int overworldID, int otherID)
{
    return levelType == 0 || levelType == 4 ? overworldID : otherID;
}

int Map::getThemedBlockID(int overworldID, int undergroundID, int otherID)
{
    return levelType == 0 || levelType == 4 ? overworldID
           : levelType == 1                 ? undergroundID
                                            : otherID;
}

int Map::getCurrentLevelID()
{
    return currentLevelID;
}

void Map::setCurrentLevelID(int currentLevelIDToUse)
{
    if (currentLevelID != currentLevelIDToUse)
    {
        currentLevelID = currentLevelIDToUse;
        event->resetRedraw();
        loadLVL();
        spawnPointID = 0;
    }

    currentLevelID = currentLevelIDToUse;
}

bool Map::getUnderWater()
{
    return underWater;
}

void Map::setUnderWater(bool underWaterToUse)
{
    underWater = underWaterToUse;
}

void Map::setSpawnPointID(int spawnPointIDToUse)
{
    spawnPointID = spawnPointIDToUse;
}

int Map::getMapTime()
{
    return mapTime;
}

void Map::setMapTime(int mapTimeToUse)
{
    mapTime = mapTimeToUse;
}

int Map::getMapWidth()
{
    return mapWidth;
}

bool Map::getMoveMap()
{
    return shouldMoveMap;
}

void Map::setMoveMap(bool moveMapToUse)
{
    shouldMoveMap = moveMapToUse;
}

bool Map::getDrawLines()
{
    return shouldDrawLines;
}

void Map::setDrawLines(bool drawLinesToUse)
{
    shouldDrawLines = drawLinesToUse;
}

Event& Map::getEvent()
{
    return *event;
}

bool Map::getInEvent()
{
    return inEvent;
}

void Map::setInEvent(bool inEventToUse)
{
    inEvent = inEventToUse;
}

Block* Map::getBlock(int id)
{
    return block[id];
}

Block* Map::getMinionBlock(int id)
{
    return minionBlocks[id];
}

MapLevel* Map::getMapBlock(int x, int y)
{
    return map[x][y];
}

Block* Map::getBlockAt(int x, int y)
{
    return block[map[x][y]->getBlockID()];
}

bool Map::blockUse(Vector2 t, BlockHitSide POS)
{
    return blockUse(t.x, t.y, map[t.x][t.y]->getBlockID(), POS);
}

Flag* Map::getFlag()
{
    return flag;
}