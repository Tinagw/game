/****************************************************************************!
 * @brief 单张卡牌的配置信息
 *
 * 存储单张卡牌的静态配置数据，如花色、牌面等
 */
#ifndef __CARD_CONFIG_H__
#define __CARD_CONFIG_H__

#include "cocos2d.h"
#include "utils/CardGameConstants.h"

//! 卡牌配置结构
struct CardConfig {
    CardSuitType suit;   //! 花色类型
    CardFaceType face;    //! 牌面类型

    CardConfig() : suit(CST_NONE), face(CFT_NONE) {}
    CardConfig(CardSuitType s, CardFaceType f) : suit(s), face(f) {}
};

//! 卡牌位置配置
struct CardPositionConfig {
    int face;           //! 牌面数字
    int suit;           //! 花色数字
    cocos2d::Vec2 position;  //! 位置

    CardPositionConfig() : face(0), suit(0), position(cocos2d::Vec2::ZERO) {}
    CardPositionConfig(int f, int s, const cocos2d::Vec2& pos) : face(f), suit(s), position(pos) {}
};

//! 关卡配置
struct LevelConfig {
    int levelId;                           //! 关卡ID
    cocos2d::ValueVector playfield;        //! 主牌区配置
    cocos2d::ValueVector stack;            //! 堆牌区配置

    LevelConfig() : levelId(0) {}
};

#endif // __CARD_CONFIG_H__