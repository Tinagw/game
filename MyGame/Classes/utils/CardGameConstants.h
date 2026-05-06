/****************************************************************************!
 * @brief 卡牌游戏常量定义
 *
 * 包含花色类型、牌面类型等枚举定义
 */
#ifndef __CARD_GAME_CONSTANTS_H__
#define __CARD_GAME_CONSTANTS_H__

//! 花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS = 0,      // 梅花
    CST_DIAMONDS,       // 方块
    CST_HEARTS,         // 红桃
    CST_SPADES,         // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

//! 正面类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE = 0,       // A
    CFT_TWO,            // 2
    CFT_THREE,          // 3
    CFT_FOUR,           // 4
    CFT_FIVE,           // 5
    CFT_SIX,            // 6
    CFT_SEVEN,          // 7
    CFT_EIGHT,          // 8
    CFT_NINE,           // 9
    CFT_TEN,            // 10
    CFT_JACK,           // J
    CFT_QUEEN,          // Q
    CFT_KING,           // K
    CFT_NUM_CARD_FACE_TYPES
};

//! 区域尺寸
const float PLAYFIELD_WIDTH = 1080.0f;
const float PLAYFIELD_HEIGHT = 1500.0f;
const float STACK_REGION_HEIGHT = 580.0f;

//! 设计分辨率
const float DESIGN_WIDTH = 1080.0f;
const float DESIGN_HEIGHT = 2080.0f;

//! 卡牌尺寸
const float CARD_WIDTH = 120.0f;
const float CARD_HEIGHT = 180.0f;

//! 无效卡牌ID
const int INVALID_CARD_ID = -1;

#endif // __CARD_GAME_CONSTANTS_H__