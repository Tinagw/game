/****************************************************************************!
 * @brief 游戏数据模型实现
 */
#include "GameModel.h"
#include "services/GameModelGeneratorService.h"
#include "utils/CardGameConstants.h"

GameModel::GameModel()
    : _nextCardId(0)
    , _undoModel(new UndoModel()) {
}

GameModel::~GameModel() {
    for (auto card : _playfieldCards) {
        delete card;
    }
    for (auto card : _trayCards) {
        delete card;
    }
    for (auto card : _stackCards) {
        delete card;
    }
    delete _undoModel;
}

void GameModel::initWithConfig(const LevelConfig& config) {
    GameModel* generated = GameModelGeneratorService::generateGameModel(config);
    if (generated) {
        // transfer ownership
        _playfieldCards = generated->_playfieldCards;
        _trayCards = generated->_trayCards;
        _stackCards = generated->_stackCards;
        _nextCardId = generated->_nextCardId;
        
        for (auto card : _playfieldCards) {
            _cardMap[card->getId()] = card;
        }
        for (auto card : _trayCards) {
            _cardMap[card->getId()] = card;
        }
        for (auto card : _stackCards) {
            _cardMap[card->getId()] = card;
        }
        
        delete generated;
    }
}

CardModel* GameModel::getTrayTopCard() const {
    if (_trayCards.empty()) return nullptr;
    return _trayCards.back();
}

CardModel* GameModel::findCardById(int cardId) const {
    auto it = _cardMap.find(cardId);
    if (it != _cardMap.end()) {
        return it->second;
    }
    return nullptr;
}

bool GameModel::isGameOver() const {
    // 当主牌区和备用牌堆都为空时游戏结束
    return _playfieldCards.empty() && _stackCards.empty();
}

bool GameModel::isMatchValid(CardModel* playfieldCard) const {
    if (!playfieldCard || !playfieldCard->isRevealed()) {
        return false;
    }
    
    CardModel* trayTop = getTrayTopCard();
    if (!trayTop) return false;
    
    return playfieldCard->canMatchWith(trayTop);
}

bool GameModel::swapPlayfieldCardWithTray(int playfieldCardId) {
    CardModel* playfieldCard = findCardById(playfieldCardId);
    if (!playfieldCard || !playfieldCard->isRevealed()) {
        return false;
    }
    
    if (!isMatchValid(playfieldCard)) {
        return false;
    }
    
    // 记录回退
    UndoRecord record(
        UndoRecord::OperationType::REPLACE_TRAY_WITH_PLAYFIELD,
        playfieldCardId, -1,
        getTrayTopCard() ? getTrayTopCard()->getId() : INVALID_CARD_ID, -1
    );
    _undoModel->addRecord(record);
    
    // 交换操作
    CardModel* trayTop = getTrayTopCard();
    trayTop->setArea(CardModel::Area::PLAYFIELD);
    playfieldCard->setArea(CardModel::Area::TRAY);
    
    return true;
}

bool GameModel::drawFromStackToTray() {
    if (_stackCards.empty()) {
        return false;
    }
    
    // 记录回退
    UndoRecord record(
        UndoRecord::OperationType::REPLACE_PLAYFIELD_WITH_STACK,
        INVALID_CARD_ID, -1,
        _trayCards.empty() ? INVALID_CARD_ID : _trayCards.back()->getId(), -1,
        _stackCards.back()->getId(), _stackCards.size() - 1
    );
    _undoModel->addRecord(record);
    
    // 移动卡牌
    CardModel* card = _stackCards.back();
    _stackCards.pop_back();
    card->setArea(CardModel::Area::TRAY);
    card->setRevealed(true);
    _trayCards.push_back(card);
    
    return true;
}

bool GameModel::undo() {
    if (!canUndo()) {
        return false;
    }
    
    return true; // TODO: 实现回退逻辑
}