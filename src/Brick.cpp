#include "Brick.h"
#include <cstdio>

Brick::Brick(float x, float y, float width, float height, BrickType t, Color c) {
    rect = { x, y, width, height };
    type = t;
    color = c;
    active = true;
    
    // 根据类型设置属性
    switch (type) {
        case BrickType::NORMAL:
            hitPoints = 1;
            maxHitPoints = 1;
            printf("创建普通砖块 at (%.0f, %.0f)\n", x, y);
            break;
        case BrickType::HARD:
            hitPoints = 3;
            maxHitPoints = 3;
            printf("创建硬砖块 at (%.0f, %.0f) 生命值: %d\n", x, y, hitPoints);
            break;
        case BrickType::UNBREAKABLE:
            hitPoints = -1;
            maxHitPoints = -1;
            printf("创建不可破坏砖块 at (%.0f, %.0f)\n", x, y);
            break;
        case BrickType::SCORE_BOOST:
            hitPoints = 1;
            maxHitPoints = 1;
            printf("创建双倍分数砖块 at (%.0f, %.0f)\n", x, y);
            break;
        case BrickType::LIFE_BOOST:
            hitPoints = 1;
            maxHitPoints = 1;
            printf("创建加命砖块 at (%.0f, %.0f)\n", x, y);
            break;
    }
}

void Brick::Hit() {
    if (type == BrickType::UNBREAKABLE) {
        printf("击中不可破坏砖块！\n");
        return;
    }
    
    hitPoints--;
    printf("砖块被击中，剩余生命: %d\n", hitPoints);
    
    if (hitPoints <= 0) {
        active = false;
        printf("砖块被摧毁！类型: %d\n", (int)type);
    }
}

void Brick::Draw() {
    if (!active) return;
    
    // 基础绘制
    DrawRectangleRec(rect, color);
    
    // 根据类型添加额外效果
    switch (type) {
        case BrickType::HARD: {
            // 硬砖块显示生命值条
            if (hitPoints > 0) {
                int barWidth = (int)(rect.width * ((float)hitPoints / maxHitPoints));
                DrawRectangle(rect.x, rect.y + rect.height - 4, barWidth, 3, WHITE);
                // 添加边框效果
                DrawRectangleLinesEx(rect, 2, Color{255, 200, 100, 255});
            }
            break;
        }
            
        case BrickType::UNBREAKABLE: {
            // 不可破坏砖块 - 金属质感
            DrawRectangleLinesEx(rect, 3, LIGHTGRAY);
            for (int i = 0; i < 3; i++) {
                DrawLine(rect.x + 5 + i*25, rect.y + 5, rect.x + 15 + i*25, rect.y + rect.height - 5, Fade(WHITE, 0.3f));
            }
            break;
        }
            
        case BrickType::SCORE_BOOST: {
            // 双倍分数砖块 - 星星效果
            Vector2 center = { rect.x + rect.width/2, rect.y + rect.height/2 };
            DrawCircleV(center, rect.height/3, Fade(YELLOW, 0.6f));
            DrawText("x2", rect.x + rect.width/2 - 12, rect.y + rect.height/2 - 8, 14, YELLOW);
            break;
        }
            
        case BrickType::LIFE_BOOST: {
            // 加命砖块 - 爱心效果
            DrawText("❤", rect.x + rect.width/2 - 10, rect.y + rect.height/2 - 10, 20, RED);
            break;
        }
            
        default:
            break;
    }
    
    // 所有砖块都有的边框
    DrawRectangleLinesEx(rect, 1, WHITE);
}