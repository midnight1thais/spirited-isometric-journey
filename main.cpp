// #define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "gl_utils.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define GL_LOG_FILE "gl.log"
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include "TileMap.h"
#include "DiamondView.h"

using namespace std;

enum TileIds
{
    TILE_STONE = 0,
    TILE_GRASS = 1,
    TILE_WATER = 2,
    TILE_BRIDGE = 3,
    TILE_LAVA = 4,
    TILE_VISITED = 5,
    TILE_EXIT = 6
};

enum Objects
{
    CHARACTER = 0,
    COIN_OBJECT = 1,
    LAVA_OBJECT = 2,
    EXIT_OBJECT = 3,
    GAMEOVER_OBJECT = 4,
    WIN_OBJECT = 5
};

struct TileMapWithVAO
{
    TileMap *tileMap;
    GLuint vao;
};

struct ObjectConfig
{
    string type;
    int col;
    int row;
};

int g_gl_width = 980;
int g_gl_height = 780;
float xi = -1.0f;
float xf = 1.0f;
float yi = -1.0f;
float yf = 1.0f;
float w = xf - xi;
float h = yf - yi;

int tileSetCols = 7;
int tileSetRows = 1;
float mapTileWidth, mapTileHeight, tw2, th2;
int totalCoins = 0;
int collectedCoins = 0;
bool win = false;
bool gameOver = false;
string mapTileSetFile = "resources/tilesetIso.png";
vector<ObjectConfig> objectConfigs;
TilemapView *tview = new DiamondView();
GLFWwindow *g_window = NULL;
GameObject *gameOverObject = nullptr;
GameObject *winObject = nullptr;

string upperText(string text)
{
    transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return toupper(c); });
    return text;
}

void updateWindowTitle()
{
    stringstream title;
    title << "Entrega GB - Programacao Grafica | selos: " << collectedCoins << "/" << totalCoins;
    if (win)
        title << " | VITORIA";
    if (gameOver)
        title << " | GAME OVER";
    glfwSetWindowTitle(g_window, title.str().c_str());
}

void loadTexture(unsigned int &texture, const string filename, GLint param = GL_NEAREST)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    GLint mipmap = param == GL_LINEAR ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, param);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmap);

    if (GLEW_EXT_texture_filter_anisotropic)
    {
        GLfloat max_aniso = 0.0f;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &max_aniso);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, max_aniso);
    }

    int width, height, nrChannels;
    unsigned char *data = stbi_load(filename.c_str(), &width, &height, &nrChannels, STBI_rgb_alpha);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        cout << "Falha ao carregar textura: " << filename << endl;
    }
    stbi_image_free(data);
}

TileMap *readMap(const string filename)
{
    ifstream arq(filename.c_str());
    if (!arq.is_open())
    {
        cout << "Nao foi possivel abrir o mapa: " << filename << endl;
        return nullptr;
    }

    int tileSetTotal, tilePixelW, tilePixelH;
    int fileW, fileH;
    string label;

    arq >> mapTileSetFile >> tileSetTotal >> tilePixelW >> tilePixelH;
    tileSetCols = tileSetTotal;
    tileSetRows = 1;

    arq >> fileW >> fileH;
    TileMap *tmap = new TileMap(fileW, fileH, 0, tileSetCols, tileSetRows);

    mapTileWidth = w / (float)tmap->getWidth();
    mapTileHeight = mapTileWidth / 2.0f;

    arq >> label; // TILES
    if (upperText(label) != "TILES")
    {
        cout << "Secao TILES nao encontrada no map.txt" << endl;
    }

    for (int r = fileH - 1; r >= 0; r--)
    {
        for (int c = 0; c < fileW; c++)
        {
            int tileId;
            arq >> tileId;
            int targetRow = fileH - r - 1;
            bool isLava = tileId == TILE_LAVA;
            bool isExit = tileId == TILE_EXIT;
            tmap->setTile(c, targetRow, tileId, true, isLava, isExit);
        }
    }

    arq >> label; // WALKABLE
    if (upperText(label) != "WALKABLE")
    {
        cout << "Secao WALKABLE nao encontrada no map.txt" << endl;
    }

    for (int r = fileH - 1; r >= 0; r--)
    {
        for (int c = 0; c < fileW; c++)
        {
            int walk;
            arq >> walk;
            int targetRow = fileH - r - 1;
            tmap->setWalkable(c, targetRow, walk == 1);
        }
    }

    int qtdObjects = 0;
    arq >> label >> qtdObjects; // OBJECTS n
    if (upperText(label) != "OBJECTS")
    {
        cout << "Secao OBJECTS nao encontrada no map.txt" << endl;
    }

    objectConfigs.clear();
    totalCoins = 0;
    for (int i = 0; i < qtdObjects; i++)
    {
        ObjectConfig cfg;
        arq >> cfg.type >> cfg.col >> cfg.row;
        cfg.type = upperText(cfg.type);
        objectConfigs.push_back(cfg);
        if (cfg.type == "COIN")
            totalCoins++;
    }

    arq.close();
    return tmap;
}

GLuint createShaderProgramme()
{
    char vertex_shader[1024 * 256];
    char fragment_shader[1024 * 256];
    parse_file_into_str("shaders/vertex_shader.glsl", vertex_shader, 1024 * 256);
    parse_file_into_str("shaders/fragment_shader.glsl", fragment_shader, 1024 * 256);

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    const GLchar *p = (const GLchar *)vertex_shader;
    glShaderSource(vs, 1, &p, NULL);
    glCompileShader(vs);

    int params = -1;
    glGetShaderiv(vs, GL_COMPILE_STATUS, &params);
    if (GL_TRUE != params)
    {
        fprintf(stderr, "ERROR: GL shader index %i did not compile\n", vs);
        print_shader_info_log(vs);
        return 1;
    }

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    p = (const GLchar *)fragment_shader;
    glShaderSource(fs, 1, &p, NULL);
    glCompileShader(fs);

    glGetShaderiv(fs, GL_COMPILE_STATUS, &params);
    if (GL_TRUE != params)
    {
        fprintf(stderr, "ERROR: GL shader index %i did not compile\n", fs);
        print_shader_info_log(fs);
        return 1;
    }

    GLuint shader_programme = glCreateProgram();
    glAttachShader(shader_programme, fs);
    glAttachShader(shader_programme, vs);
    glLinkProgram(shader_programme);

    glGetProgramiv(shader_programme, GL_LINK_STATUS, &params);
    if (GL_TRUE != params)
    {
        fprintf(stderr, "ERROR: could not link shader programme GL index %i\n", shader_programme);
        return false;
    }

    return shader_programme;
}

TileMapWithVAO loadTileMap(const string mapFile)
{
    float tileW2, tileH2;

    TileMapWithVAO result;
    result.tileMap = readMap(mapFile.c_str());

    tw2 = mapTileHeight;
    th2 = mapTileHeight / 2.0f;
    tileW2 = result.tileMap->getTileW() / 2.0f;
    tileH2 = result.tileMap->getTileH() / 2.0f;

    GLuint textureId;
    loadTexture(textureId, mapTileSetFile);
    result.tileMap->setTid(textureId);

    float vertices[] = {
        // positions                                      // texture coords
        xi,                yi + th2,       0.0f,                        tileH2,
        xi + tw2,          yi,             tileW2,                       0.0f,
        xi + mapTileWidth, yi + th2,       result.tileMap->getTileW(),   tileH2,
        xi + tw2,          yi + mapTileHeight, tileW2,                   result.tileMap->getTileH(),
    };

    unsigned int indices[] = {
        0, 1, 3,
        3, 1, 2
    };

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));

    result.vao = VAO;
    return result;
}

GameObject *getCharObject(unsigned int playerTexture)
{
    float tileHeight = (1.0f / 3.0f);
    float tileWidth = (1.0f / 8.0f);
    float objHeight = (18.0f * mapTileHeight) / 8.0f;
    float objWidth = (10.0f * mapTileWidth) / 15.0f;

    auto object = new GameObject(
        Objects::CHARACTER,
        objWidth,
        objHeight,
        tileWidth,
        tileHeight,
        playerTexture,
        CHAR);

    object->z = -0.4f;
    object->u = 4;
    object->v = 0;
    return object;
}

GameObject *getMapObject(int id, ObjectType type, int u, int v, unsigned int texture)
{
    float tileHeight = 1.0f;
    float tileWidth = 1.0f / 4.0f;
    float objHeight = mapTileHeight * 1.45f;
    float objWidth = mapTileWidth * 0.48f;

    auto object = new GameObject(id, objWidth, objHeight, tileWidth, tileHeight, texture, type);
    object->u = u;
    object->v = v;
    object->z = -0.3f;
    return object;
}

GameObject *getFullscreenObject(const int id, const string filename)
{
    GLuint textureId;
    loadTexture(textureId, filename, GL_LINEAR);

    auto object = new GameObject(
        id,
        2.0f,
        2.0f,
        1.0f,
        1.0f,
        textureId,
        SCREEN);

    object->z = -0.9f;
    return object;
}

void addObjectsFromConfig(TileMap *tileMap, GameObject *charObject, unsigned int objectTexture)
{
    int nextId = 10;

    for (ObjectConfig cfg : objectConfigs)
    {
        if (cfg.type == "PLAYER")
        {
            charObject->column = cfg.col;
            charObject->row = cfg.row;
        }
        else if (cfg.type == "COIN")
        {
            GameObject *coin = getMapObject(nextId++, COLLECTABLE, 0, 0, objectTexture);
            tileMap->addObject(coin, cfg.col, cfg.row);
        }
        else if (cfg.type == "LAVA")
        {
            GameObject *lava = getMapObject(nextId++, AVOID, 1, 0, objectTexture);
            tileMap->addObject(lava, cfg.col, cfg.row);
        }
        else if (cfg.type == "EXIT")
        {
            GameObject *exitObj = getMapObject(nextId++, OBJECTIVE, 2, 0, objectTexture);
            tileMap->addObject(exitObj, cfg.col, cfg.row);
        }
    }
}

int getDirectionFromKeys(bool up, bool left, bool down, bool right)
{
    if (up)
    {
        if (left)
            return DIRECTION_NORTHWEST;
        if (right)
            return DIRECTION_NORTHEAST;
        return DIRECTION_NORTH;
    }

    if (down)
    {
        if (left)
            return DIRECTION_SOUTHWEST;
        if (right)
            return DIRECTION_SOUTHEAST;
        return DIRECTION_SOUTH;
    }

    if (left)
        return DIRECTION_WEST;
    if (right)
        return DIRECTION_EAST;

    return 0;
}

void setCharacterDirection(GameObject *charObject, int direction)
{
    if (direction == DIRECTION_NORTH)
        charObject->u = 1;
    else if (direction == DIRECTION_NORTHEAST)
        charObject->u = 2;
    else if (direction == DIRECTION_EAST)
        charObject->u = 3;
    else if (direction == DIRECTION_SOUTHEAST)
        charObject->u = 4;
    else if (direction == DIRECTION_SOUTH)
        charObject->u = 5;
    else if (direction == DIRECTION_SOUTHWEST)
        charObject->u = 6;
    else if (direction == DIRECTION_WEST)
        charObject->u = 7;
    else if (direction == DIRECTION_NORTHWEST)
        charObject->u = 0;
}

void applyTileChange(TileMap *tileMap, int col, int row)
{
    Tile currentTile = tileMap->getTile(col, row);
    if (currentTile.id == TILE_STONE || currentTile.id == TILE_GRASS || currentTile.id == TILE_BRIDGE)
    {
        tileMap->setTile(col, row, TILE_VISITED, true, false, false);
    }
}

void renderTileMap(GLuint shader, unsigned int tileVAO, TileMap *tileMap, TilemapView *tileView)
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tileMap->getTileSet());
    glBindVertexArray(tileVAO);

    float x, y;
    for (int r = 0; r < tileMap->getHeight(); r++)
    {
        for (int c = 0; c < tileMap->getWidth(); c++)
        {
            int t_id = (int)tileMap->getTile(c, r).id;
            int u = t_id % tileMap->getTileSetCols();
            int v = t_id / tileMap->getTileSetCols();

            tileView->computeDrawPosition(c, r, mapTileWidth, mapTileHeight, x, y);

            glUniform1f(glGetUniformLocation(shader, "offsetx"), u * tileMap->getTileW());
            glUniform1f(glGetUniformLocation(shader, "offsety"), v * tileMap->getTileH());
            glUniform1f(glGetUniformLocation(shader, "tx"), x);
            glUniform1f(glGetUniformLocation(shader, "ty"), y + 1.0f);
            glUniform1f(glGetUniformLocation(shader, "layer_z"), tileMap->getZ());
            glUniform1f(glGetUniformLocation(shader, "weight"), 0.0f);
            glUniform1i(glGetUniformLocation(shader, "sprite"), 0);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
    }
}

void CenterObjectInTile(GameObject *object, float &x, float &y)
{
    if (object->getWidth() > mapTileWidth)
        x -= (object->getWidth() / 2.0f) - tw2;
    else
        x += (tw2 / 4.0f);

    if (object->getHeight() > mapTileHeight)
        y -= (object->getHeight() / 4.0f) - th2;
    else
        y += (th2 / 4.0f);

    y += 1.0f;
}

void drawObject(GLuint shader, GameObject *object)
{
    if (!object || !object->isActive())
        return;

    float x, y;
    glBindVertexArray(object->getVAO());

    if (object->row < 0 && object->column < 0)
    {
        x = 0.0f;
        y = 0.0f;
    }
    else
    {
        tview->computeDrawPosition(object->column, object->row, mapTileWidth, mapTileHeight, x, y);
        CenterObjectInTile(object, x, y);
    }

    float offsetX = object->u * object->getTileWidth();
    float offsetY = object->v * object->getTileHeight();

    glBindTexture(GL_TEXTURE_2D, object->getTid());
    glUniform1f(glGetUniformLocation(shader, "offsetx"), offsetX);
    glUniform1f(glGetUniformLocation(shader, "offsety"), offsetY);
    glUniform1f(glGetUniformLocation(shader, "tx"), x);
    glUniform1f(glGetUniformLocation(shader, "ty"), y);
    glUniform1f(glGetUniformLocation(shader, "layer_z"), object->z);
    glUniform1f(glGetUniformLocation(shader, "weight"), 0.0f);
    glUniform1i(glGetUniformLocation(shader, "sprite"), 0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

int main()
{
    restart_gl_log();
    start_gl();
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    GLuint shader_programme = createShaderProgramme();
    float previous = glfwGetTime();

    TileMapWithVAO tileMap = loadTileMap("maps/map.txt");
    if (!tileMap.tileMap)
        return 1;

    GLuint playerTexture;
    GLuint objectTexture;
    loadTexture(playerTexture, "resources/player.png", GL_NEAREST);
    loadTexture(objectTexture, "resources/objects.png", GL_NEAREST);

    GameObject *charObject = getCharObject(playerTexture);
    addObjectsFromConfig(tileMap.tileMap, charObject, objectTexture);
    applyTileChange(tileMap.tileMap, charObject->column, charObject->row);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    updateWindowTitle();

    cout << "Controles: WASD ou setas. Diagonais com duas teclas ao mesmo tempo." << endl;
    cout << "Objetivo: coletar todos os selos dourados e chegar no portao/ponte final." << endl;
    cout << "Agua nao e caminhavel. Lava termina o jogo." << endl;

    while (!glfwWindowShouldClose(g_window))
    {
        _update_fps_counter(g_window);
        double current_seconds = glfwGetTime();

        glClearColor(0.05f, 0.08f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glViewport(0, 0, g_gl_width, g_gl_height);
        glUseProgram(shader_programme);

        renderTileMap(shader_programme, tileMap.vao, tileMap.tileMap, tview);
        for (GameObject *object : tileMap.tileMap->getObjects())
        {
            drawObject(shader_programme, object);
        }
        drawObject(shader_programme, charObject);

        glfwPollEvents();
        if (GLFW_PRESS == glfwGetKey(g_window, GLFW_KEY_ESCAPE))
        {
            glfwSetWindowShouldClose(g_window, 1);
        }

        if (gameOver)
        {
            if (!gameOverObject)
                gameOverObject = getFullscreenObject(Objects::GAMEOVER_OBJECT, "resources/gameOver.png");
            drawObject(shader_programme, gameOverObject);
            glfwSwapBuffers(g_window);
            continue;
        }

        if (win)
        {
            if (!winObject)
                winObject = getFullscreenObject(Objects::WIN_OBJECT, "resources/win.png");
            drawObject(shader_programme, winObject);
            glfwSwapBuffers(g_window);
            continue;
        }

        const bool up = glfwGetKey(g_window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(g_window, GLFW_KEY_UP) == GLFW_PRESS;
        const bool left = glfwGetKey(g_window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(g_window, GLFW_KEY_LEFT) == GLFW_PRESS;
        const bool down = glfwGetKey(g_window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(g_window, GLFW_KEY_DOWN) == GLFW_PRESS;
        const bool right = glfwGetKey(g_window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(g_window, GLFW_KEY_RIGHT) == GLFW_PRESS;

        if ((current_seconds - previous) > 0.22f)
        {
            previous = current_seconds;
            int direction = getDirectionFromKeys(up, left, down, right);

            if (direction > 0)
            {
                int nextColumn = charObject->column;
                int nextRow = charObject->row;
                tview->computeTileWalking(nextColumn, nextRow, direction);
                setCharacterDirection(charObject, direction);

                bool outsideMapLimits = !tileMap.tileMap->isInside(nextColumn, nextRow);
                if (outsideMapLimits || !tileMap.tileMap->isWalkable(nextColumn, nextRow))
                {
                    charObject->v = 0;
                    glfwSwapBuffers(g_window);
                    continue;
                }

                GameObject *object = tileMap.tileMap->checkIsObjectColliding(nextColumn, nextRow);
                if (object && object->getType() == COLLECTABLE)
                {
                    object->setActive(false);
                    collectedCoins++;
                    cout << "Selo coletado: " << collectedCoins << "/" << totalCoins << endl;
                    updateWindowTitle();
                }
                else if (object && object->getType() == AVOID)
                {
                    gameOver = true;
                    updateWindowTitle();
                }
                else if (object && object->getType() == OBJECTIVE && collectedCoins >= totalCoins)
                {
                    win = true;
                    updateWindowTitle();
                }
                else if (object && object->getType() == OBJECTIVE)
                {
                    cout << "Ainda faltam selos para abrir o portao: "
                         << (totalCoins - collectedCoins) << endl;
                }

                if (tileMap.tileMap->isGameOverTile(nextColumn, nextRow))
                {
                    gameOver = true;
                    updateWindowTitle();
                }

                if (tileMap.tileMap->isWinTile(nextColumn, nextRow) && collectedCoins >= totalCoins)
                {
                    win = true;
                    updateWindowTitle();
                }

                charObject->column = nextColumn;
                charObject->row = nextRow;
                applyTileChange(tileMap.tileMap, charObject->column, charObject->row);

                if (charObject->v < 2)
                    charObject->v = 2;
                else
                    charObject->v = 1;
            }
            else
            {
                charObject->v = 0;
            }
        }

        glfwSwapBuffers(g_window);
    }

    glfwTerminate();
    delete tileMap.tileMap;
    delete charObject;
    delete tview;
    return 0;
}
