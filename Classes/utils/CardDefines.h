#ifndef __CARD_DEFINES_H__
#define __CARD_DEFINES_H__

/**
 * @brief 卡牌基础定义
 * 包含卡牌花色和点数类型枚举
 */

// 卡牌花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,              // 梅花 ♣
    CST_DIAMONDS,           // 方块 ♦
    CST_HEARTS,             // 红桃 ♥
    CST_SPADES,             // 黑桃 ♠
    CST_NUM_CARD_SUIT_TYPES
};

// 卡牌点数类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,                // A
    CFT_TWO,                // 2
    CFT_THREE,              // 3
    CFT_FOUR,               // 4
    CFT_FIVE,               // 5
    CFT_SIX,                // 6
    CFT_SEVEN,              // 7
    CFT_EIGHT,              // 8
    CFT_NINE,               // 9
    CFT_TEN,                // 10
    CFT_JACK,               // J
    CFT_QUEEN,              // Q
    CFT_KING,               // K
    CFT_NUM_CARD_FACE_TYPES
};

// 游戏常量
namespace GameConstants
{
    // 设计分辨率
    const float DESIGN_WIDTH = 1080.0f;
    const float DESIGN_HEIGHT = 2080.0f;

    // 区域尺寸
    const float PLAYFIELD_HEIGHT = 1500.0f;     // 主牌区高度
    const float STACK_HEIGHT = 580.0f;          // 手牌区高度

    // 卡牌尺寸（默认值，可后续调整）
    const float CARD_WIDTH = 120.0f;
    const float CARD_HEIGHT = 160.0f;

    // 动画时长
    const float MOVE_DURATION = 0.3f;           // 移动动画时长
}

#endif // __CARD_DEFINES_H__
