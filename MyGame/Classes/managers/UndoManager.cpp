/****************************************************************************!
 * @brief 回退功能管理器实现
 */
#include "UndoManager.h"
#include "../models/CardModel.h"

UndoManager::UndoManager()
    : _gameModel(nullptr)
    , _undoModel(nullptr) {
    _undoModel = new UndoModel();
}

UndoManager::~UndoManager() {
    delete _undoModel;
}

void UndoManager::init(GameModel* gameModel) {
    _gameModel = gameModel;
    _undoModel->clear();
}

void UndoManager::recordReplaceTrayWithPlayfield(int playfieldCardId, int trayCardId) {
    UndoRecord record(
        UndoRecord::OperationType::REPLACE_TRAY_WITH_PLAYFIELD,
        playfieldCardId, -1,
        trayCardId, -1
    );
    _undoModel->addRecord(record);
}

void UndoManager::recordDrawFromStack(int stackCardId, int trayCardId) {
    UndoRecord record(
        UndoRecord::OperationType::REPLACE_PLAYFIELD_WITH_STACK,
        -1, -1,
        trayCardId, -1,
        stackCardId, -1
    );
    _undoModel->addRecord(record);
}

bool UndoManager::undo() {
    if (!canUndo() || !_gameModel) {
        return false;
    }
    
    const UndoRecord* record = _undoModel->getLastRecord();
    if (!record) {
        return false;
    }
    
    bool success = false;
    
    switch (record->type) {
        case UndoRecord::OperationType::REPLACE_TRAY_WITH_PLAYFIELD: {
            // 逆向操作：将主牌区牌放回底牌区，底牌区顶部牌放回主牌区
            CardModel* playfieldCard = _gameModel->findCardById(record->playfieldCardId);
            CardModel* trayCard = _gameModel->findCardById(record->trayCardId);
            
            if (playfieldCard && trayCard) {
                playfieldCard->setArea(CardModel::Area::TRAY);
                trayCard->setArea(CardModel::Area::PLAYFIELD);
                success = true;
            }
            break;
        }
        
        case UndoRecord::OperationType::REPLACE_PLAYFIELD_WITH_STACK: {
            // 逆向操作：将底牌区顶部牌放回备用牌堆
            auto& trayCards = _gameModel->getTrayCards();
            if (!trayCards.empty()) {
                CardModel* trayCard = trayCards.back();
                trayCard->setArea(CardModel::Area::STACK);
                trayCard->setRevealed(false);
                _gameModel->getStackCards().push_back(trayCard);
                trayCards.pop_back();
                success = true;
            }
            break;
        }
        
        default:
            break;
    }
    
    if (success) {
        _undoModel->removeLastRecord();
    }
    
    return success;
}