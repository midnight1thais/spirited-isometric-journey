#pragma once
#include <GL/glew.h>

enum ObjectType
{
    AVOID,
    COLLECTABLE,
    OBJECTIVE,
    CHAR,
    SCREEN
};

class GameObject
{
    const float xi = -1.0f;
    const float yi = -1.0f;

    int id;
    unsigned int tid;
    float width, height;
    float tileWidth, tileHeight;
    GLuint VAO;
    ObjectType type;
    bool active;

    GLuint genVAO()
    {
        float vertices[] = {
            // positions              // texture coords
            xi,         yi + height,  0.0f,      0.0f,
            xi + width, yi,           tileWidth, tileHeight,
            xi,         yi,           0.0f,      tileHeight,
            xi + width, yi + height,  tileWidth, 0.0f,
        };

        unsigned int indices[] = {
            0, 1, 3,
            0, 1, 2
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

        return VAO;
    }

public:
    virtual ~GameObject() = default;
    int row, column, u, v;
    float z;

    GameObject(int id, float width, float height, float tileWidth, float tileHeight, unsigned int tid, ObjectType type)
    {
        this->id = id;
        this->width = width;
        this->height = height;
        this->tileWidth = tileWidth;
        this->tileHeight = tileHeight;
        this->type = type;
        this->tid = tid;
        this->row = -1;
        this->column = -1;
        this->u = 0;
        this->v = 0;
        this->z = -0.2f;
        this->active = true;

        VAO = genVAO();
    }

    bool Collides(int column, int row)
    {
        return this->active && this->column == column && this->row == row;
    }

    int getId() { return this->id; }
    float getWidth() { return this->width; }
    float getHeight() { return this->height; }
    float getTileHeight() { return this->tileHeight; }
    float getTileWidth() { return this->tileWidth; }
    GLuint getVAO() { return this->VAO; }
    GLuint getTid() { return this->tid; }
    ObjectType getType() { return this->type; }
    bool isActive() { return this->active; }
    void setActive(bool active) { this->active = active; }
};
