/****************************************************************************!
 * @brief 卡牌数据模型实现
 */
#include "CardModel.h"
#include "utils/CardGameConstants.h"

CardModel::CardModel()
    : _id(INVALID_CARD_ID)
    , _suit(CST_NONE)
    , _face(CFT_NONE)
    , _isRevealed(false)
    , _area(Area::PLAYFIELD) {
}

CardModel::CardModel(int id, CardSuitType suit, CardFaceType face)
    : _id(id)
    , _suit(suit)
    , _face(face)
    , _isRevealed(false)
    , _area(Area::PLAYFIELD) {
}

bool CardModel::isOperable() const {
    return _isRevealed && _area == Area::PLAYFIELD;
}

bool CardModel::canMatchWith(const CardModel* other) const {
    if (!other) return false;
    
    int value1 = this->getValue();
    int value2 = other->getValue();
    
    // 差值为1可以匹配
    int diff = abs(value1 - value2);
    return diff == 1;
}