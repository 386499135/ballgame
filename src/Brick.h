#ifndef BRICK_H
#define BRICK_H
#include "raylib.h"

// 砖块类型枚举
enum class BrickType {
    NORMAL,      // 普通砖块，一击即碎
    HARD,        // 硬砖块，需要多次击打
    UNBREAKABLE, // 不可破坏砖块
    SCORE_BOOST, // 双倍分数砖块
    LIFE_BOOST   // 加命砖块
};

class Brick {
private:
    Rectangle rect;
    bool active;
    Color color;
    BrickType type;
    int hitPoints;      // 剩余生命值
    int maxHitPoints;   // 最大生命值
    
public:
    Brick(float x, float y, float width, float height, BrickType t, Color c);
    void Draw();
    bool IsActive() { return active; }
    void SetActive(bool a) { active = a; }
    Rectangle GetRect() { return rect; }
    BrickType GetType() { return type; }
    int GetHitPoints() { return hitPoints; }
    void Hit();  // 被击中时的处理
    bool IsDestroyed() { return hitPoints <= 0; }
};

#endif