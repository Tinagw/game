/****************************************************************************!
 * @brief 游戏数据模型
 *
 * 游戏运行时核心数据模型，管理所有卡牌和游戏状态
 */
#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "CardModel.h"
#include "UndoModel.h"
#include "utils/CardGameConstants.h"
#include <vector>
#include <map>

class GameModel {
public:
    GameModel();
    ~GameModel();
    
    //! 初始化游戏
    void initWithConfig(const LevelConfig& config);
    
    //! 获取主牌区卡牌列表
    const std::vector<CardModel*>& getPlayfieldCards() const { return _playfieldCards; }
    std::vector<CardModel*>& getPlayfieldCards() { return _playfieldCards; }
    
    //! 获取底牌区（手牌区）卡牌列表
    const std::vector<CardModel*>& getTrayCards() const { return _trayCards; }
    std::vector<CardModel*>& getTrayCards() { return _trayCards; }
    
    //! 获取备用牌堆卡牌列表
    const std::vector<CardModel*>& getStackCards() const { return _stackCards; }
    std::vector<CardModel*>& getStackCards() { return _stackCards; }
    
    //! 获取底牌区顶部牌
    CardModel* getTrayTopCard() const;
    
    //! 根据ID查找卡牌
    CardModel* findCardById(int cardId) const;
    
    //! 检查是否游戏结束
    bool isGameOver() const;
    
    //! 获取回退模型
    UndoModel* getUndoModel() const { return _undoModel; }
    
    //! 交换主牌区卡牌和底牌区顶部牌
    bool swapPlayfieldCardWithTray(int playfieldCardId);
    
    //! 从备用牌堆抽取一张牌
    bool drawFromStackToTray();
    
    //! 回退操作
    bool undo();
    
    //! 检查匹配是否有效
    bool isMatchValid(CardModel* playfieldCard) const;
    
    //! 是否可以回退
    bool canUndo() const { return _undoModel->canUndo(); }
    
    //! 获取卡牌映射
    std::map<int, CardModel*>& getCardMap() { return _cardMap; }
    
    //! 获取下一个卡牌ID
    int getNextCardId() const { return _nextCardId; }
    void setNextCardId(int id) { _nextCardId = id; }

private:
    int _nextCardId;                          //! 下一个卡牌ID
    std::vector<CardModel*> _playfieldCards;   //! 主牌区卡牌列表
    std::vector<CardModel*> _trayCards;        //! 底牌区（手牌区）卡牌列表
    std::vector<CardModel*> _stackCards;      //! 备用牌堆卡牌列表
    std::map<int, CardModel*> _cardMap;       //! ID到卡牌的映射
    UndoModel* _undoModel;                    //! 回退记录
    
    int generateCardId() { return _nextCardId++; }
};

#endif // __GAME_MODEL_H__