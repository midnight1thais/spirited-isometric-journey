#ifndef TileMap_h
#define TileMap_h

#include <vector>
#include "GameObject.h"

using namespace std;

struct Tile {
    unsigned char id;
    bool walkable;
    bool gameOver;
    bool win;
};

class TileMap {
    float z;
    unsigned int tid;
    int width, height;
    int tileSetCols, tileSetRows;
    Tile *map;
    vector<GameObject*> gameObjects;
    float tileH, tileW;

public:
    TileMap(int w, int h, unsigned char initWith, int tileSetCols, int tileSetRows) {
        this->map = new Tile [w*h];
        this->gameObjects = vector<GameObject*>();
        this->width = w;
        this->height = h;
        this->z = 0.0f;
        this->tileSetCols = tileSetCols;
        this->tileSetRows = tileSetRows;
        this->tid = 0;
        this->tileW = 1.0f / (float)tileSetCols;
        this->tileH = 1.0f / (float)tileSetRows;

        for (int i = 0; i < w*h; i++) {
            this->map[i].id = initWith;
            this->map[i].walkable = true;
            this->map[i].gameOver = false;
            this->map[i].win = false;
        }
    }

    ~TileMap() {
        delete [] this->map;
        for (GameObject *object : this->gameObjects) {
            delete object;
        }
    }

    int getWidth() { return this->width; }
    int getHeight() { return this->height; }

    bool isInside(int col, int row) {
        return col >= 0 && row >= 0 && col < this->width && row < this->height;
    }

    Tile getTile(int col, int row) {
        return this->map[col + row * this->width];
    }

    void setTile(int col, int row, unsigned char tile, bool walkable = true, bool gameOver = false, bool win = false) {
        this->map[col + row * this->width].id = tile;
        this->map[col + row * this->width].walkable = walkable;
        this->map[col + row * this->width].gameOver = gameOver;
        this->map[col + row * this->width].win = win;
    }

    bool isWalkable(int col, int row) {
        return this->map[col + row * this->width].walkable;
    }

    void setWalkable(int col, int row, bool walkable) {
        this->map[col + row * this->width].walkable = walkable;
    }

    bool isGameOverTile(int col, int row) {
        return this->map[col + row * this->width].gameOver;
    }

    bool isWinTile(int col, int row) {
        return this->map[col + row * this->width].win;
    }

    void addObject(GameObject *object, int col, int row) {
        object->column = col;
        object->row = row;
        this->gameObjects.push_back(object);
    }

    vector<GameObject*> getObjects() {
        return this->gameObjects;
    }

    GameObject* checkIsObjectColliding(int col, int row) {
        for (GameObject *object : this->gameObjects) {
            if (object->Collides(col, row)) {
                return object;
            }
        }
        return nullptr;
    }

    int getTileSet() { return this->tid; }
    float getZ() { return this->z; }
    void setZ(float z) { this->z = z; }
    void setTid(int tid) { this->tid = tid; }
    int getTileSetCols() { return this->tileSetCols; }
    int getTileSetRows() { return this->tileSetRows; }
    float getTileW() { return this->tileW; }
    float getTileH() { return this->tileH; }
};

#endif
