/****************************************************************************!
 * @brief 游戏模型生成服务实现
 */
#include "GameModelGeneratorService.h"
#include "models/CardModel.h"
#include "models/GameModel.h"
#include "utils/CardGameConstants.h"
#include "cocos2d.h"

USING_NS_CC;

GameModel* GameModelGeneratorService::generateGameModel(const LevelConfig& levelConfig) {
    GameModel* model = new GameModel();
    
    int cardId = 0;
    
    // 解析主牌区配置
    for (const auto& cardData : levelConfig.playfield) {
        if (cardData.getType() == cocos2d::Value::Type::MAP) {
            cocos2d::ValueMap cardMap = cardData.asValueMap();
            
            int face = cardMap["face"].asInt();
            int suit = cardMap["suit"].asInt();
            float x = cardMap["position"].asValueMap()["x"].asFloat();
            float y = cardMap["position"].asValueMap()["y"].asFloat();
            
            CardModel* card = new CardModel(
                cardId++,
                (CardSuitType)suit,
                (CardFaceType)face
            );
            card->setArea(CardModel::Area::PLAYFIELD);
            card->setRevealed(true);
            card->setPosition(cocos2d::Vec2(x, y));
            
            model->getPlayfieldCards().push_back(card);
            model->getCardMap()[card->getId()] = card;
        }
    }
    
    // 解析备用牌堆配置
    for (const auto& cardData : levelConfig.stack) {
        if (cardData.getType() == cocos2d::Value::Type::MAP) {
            cocos2d::ValueMap cardMap = cardData.asValueMap();
            
            int face = cardMap["face"].asInt();
            int suit = cardMap["suit"].asInt();
            float x = cardMap["position"].asValueMap()["x"].asFloat();
            float y = cardMap["position"].asValueMap()["y"].asFloat();
            
            CardModel* card = new CardModel(
                cardId++,
                (CardSuitType)suit,
                (CardFaceType)face
            );
            card->setArea(CardModel::Area::STACK);
            card->setRevealed(false);
            card->setPosition(cocos2d::Vec2(x, y));
            
            model->getStackCards().push_back(card);
            model->getCardMap()[card->getId()] = card;
        }
    }
    
    // 初始底牌区放置第一张备用牌
    if (!model->getStackCards().empty()) {
        CardModel* firstCard = model->getStackCards().back();
        model->getStackCards().pop_back();
        firstCard->setArea(CardModel::Area::TRAY);
        firstCard->setRevealed(true);
        model->getTrayCards().push_back(firstCard);
    }
    
    model->setNextCardId(cardId);
    
    return model;
}

CardModel* GameModelGeneratorService::createCardModel(int id, int face, int suit, bool isRevealed) {
    CardModel* card = new CardModel(
        id,
        (CardSuitType)suit,
        (CardFaceType)face
    );
    card->setRevealed(isRevealed);
    return card;
}

CardModel* GameModelGeneratorService::cloneCardModel(CardModel* original, int newId) {
    if (!original) return nullptr;
    
    CardModel* clone = new CardModel(
        newId,
        original->getSuit(),
        original->getFace()
    );
    clone->setArea(original->getArea());
    clone->setRevealed(original->isRevealed());
    clone->setPosition(original->getPosition());
    
    return clone;
}