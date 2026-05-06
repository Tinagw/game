/****************************************************************************!
 * @brief 卡牌数据模型
 *
 * 运行时卡牌数据结构，包含卡牌的各种状态信息
 */
#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include "configs/models/CardConfig.h"
#include "utils/CardGameConstants.h"
#include <vector>

class CardModel {
public:
    CardModel();
    CardModel(int id, CardSuitType suit, CardFaceType face);
    
    //! 获取卡牌ID
    int getId() const { return _id; }
    
    //! 获取花色
    CardSuitType getSuit() const { return _suit; }
    
    //! 获取牌面
    CardFaceType getFace() const { return _face; }
    
    //! 获取数字值（用于匹配计算）
    int getValue() const { return static_cast<int>(_face); }
    
    //! 是否翻开
    bool isRevealed() const { return _isRevealed; }
    void setRevealed(bool revealed) { _isRevealed = revealed; }
    
    //! 位置坐标
    const cocos2d::Vec2& getPosition() const { return _position; }
    void setPosition(const cocos2d::Vec2& pos) { _position = pos; }
    
    //! 所属区域
    enum class Area {
        PLAYFIELD,   //! 主牌区
        TRAY,        //! 底牌区（手牌区）
        STACK        //! 备用牌堆
    };
    Area getArea() const { return _area; }
    void setArea(Area area) { _area = area; }
    
    //! 是否可以被操作（翻开状态且在主牌区）
    bool isOperable() const;
    
    //! 检查是否可与另一张牌匹配（差值为1）
    bool canMatchWith(const CardModel* other) const;
    
private:
    int _id;                      //! 唯一标识
    CardSuitType _suit;           //! 花色
    CardFaceType _face;           //! 牌面
    bool _isRevealed;             //! 是否翻开
    cocos2d::Vec2 _position;       //! 位置
    Area _area;                   //! 所属区域
};

#endif // __CARD_MODEL_H__