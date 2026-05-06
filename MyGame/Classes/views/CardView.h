/****************************************************************************!
 * @brief 卡牌视图层
 *
 * 负责卡牌的显示和用户交互
 */
#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "configs/models/CardConfig.h"
#include "utils/CardGameConstants.h"

class CardModel;

class CardView : public cocos2d::Sprite {
public:
    static CardView* create(CardModel* model);
    
    CardView();
    virtual ~CardView();
    
    //! 初始化卡牌视图
    bool initWithModel(CardModel* model);
    
    //! 更新卡牌显示
    void updateView();
    
    //! 设置卡牌点击回调
    void setClickCallback(const std::function<void(int cardId)>& callback) {
        _clickCallback = callback;
    }
    
    //! 获取卡牌ID
    int getCardId() const { return _cardId; }
    
    //! 设置是否高亮
    void setHighlight(bool highlight);
    
    //! 获取模型
    CardModel* getModel() const { return _model; }

protected:
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);

private:
    int _cardId;                      //! 卡牌ID
    CardModel* _model;               //! 数据模型
    bool _isHighlighted;              //! 是否高亮
    cocos2d::Label* _faceLabel;       //! 牌面文字
    std::function<void(int)> _clickCallback;  //! 点击回调
    
    cocos2d::EventListenerTouchOneByOne* _touchListener;
};

#endif // __CARD_VIEW_H__