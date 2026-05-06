/****************************************************************************!
 * @brief 卡牌视图实现
 */
#include "CardView.h"
#include "../models/CardModel.h"
#include "../utils/CardGameConstants.h"
#include "cocos2d.h"

USING_NS_CC;

CardView* CardView::create(CardModel* model) {
    CardView* sprite = new CardView();
    if (sprite && sprite->initWithModel(model)) {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

CardView::CardView()
    : _cardId(INVALID_CARD_ID)
    , _model(nullptr)
    , _isHighlighted(false)
    , _faceLabel(nullptr)
    , _touchListener(nullptr) {
}

CardView::~CardView() {
    if (_touchListener) {
        Director::getInstance()->getEventDispatcher()->removeEventListener(_touchListener);
    }
}

bool CardView::initWithModel(CardModel* model) {
    // 使用卡牌背景图片初始化
    if (!Sprite::initWithFile("card_general.png")) {
        CCLOG("CardView: Failed to load card_general.png");
        return false;
    }
    
    Size imgSize = getContentSize();
    CCLOG("CardView: Created card %d with face %d, image size (%.1f, %.1f)", 
          model->getId(), model->getFace(), imgSize.width, imgSize.height);
    
    // 缩放卡牌图片到标准尺寸 (使用统一setScale)
    float scaleX = CARD_WIDTH / imgSize.width;
    float scaleY = CARD_HEIGHT / imgSize.height;
    float scale = MIN(scaleX, scaleY);  // 统一缩放比例
    setScale(scale);
    
    CCLOG("CardView: Card scaled by %.3f to fit CARD_SIZE (%.1f, %.1f)", scale, CARD_WIDTH, CARD_HEIGHT);
    
    // 设置锚点为中心，确保以中心为基准缩放
    setAnchorPoint(Vec2(0.5f, 0.5f));
    
    _model = model;
    _cardId = model->getId();
    
    return true;
}

void CardView::updateView() {
    // 空实现，不再修改颜色
}

void CardView::setHighlight(bool highlight) {
    _isHighlighted = highlight;
    // 不再修改颜色
}

void CardView::onTouchEnded(Touch* touch, Event* event) {
    if (_clickCallback && _model && _model->isOperable()) {
        _clickCallback(_cardId);
    }
}