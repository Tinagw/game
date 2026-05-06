/****************************************************************************!
 * @brief 回退功能管理器
 *
 * 负责记录和执行撤销操作，作为Controller的成员使用
 */
#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "../models/UndoModel.h"
#include "../models/GameModel.h"

class UndoManager {
public:
    UndoManager();
    ~UndoManager();
    
    //! 初始化
    void init(GameModel* gameModel);
    
    //! 记录替换操作（主牌区牌替换底牌区顶部牌）
    void recordReplaceTrayWithPlayfield(int playfieldCardId, int trayCardId);
    
    //! 记录从备用牌堆抽取操作
    void recordDrawFromStack(int stackCardId, int trayCardId);
    
    //! 执行回退
    bool undo();
    
    //! 是否可以回退
    bool canUndo() const { return _undoModel->canUndo(); }
    
    //! 清空回退记录
    void clear() { _undoModel->clear(); }

private:
    GameModel* _gameModel;           //! 游戏数据模型（用于反向操作）
    UndoModel* _undoModel;           //! 回退数据模型
};

#endif // __UNDO_MANAGER_H__