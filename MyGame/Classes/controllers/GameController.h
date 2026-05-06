/****************************************************************************!
 * @brief 游戏主控制器
 *
 * 协调游戏视图和数据模型，处理游戏流程控制
 */
#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../managers/UndoManager.h"

class GameController {
public:
    GameController();
    ~GameController();
    
    //! 开始游戏
    void startGame(int levelId);
    
    //! 获取游戏视图
    GameView* getView() const { return _gameView; }
    
    //! 处理主牌区卡牌点击
    void handlePlayfieldCardClick(int cardId);
    
    //! 处理回退
    void handleUndo();
    
    //! 获取数据模型
    GameModel* getModel() const { return _gameModel; }
    
    //! 获取撤销管理器
    UndoManager* getUndoManager() const { return _undoManager; }

private:
    void initControllers();
    void initViews();
    
    GameModel* _gameModel;           //! 游戏数据模型
    GameView* _gameView;             //! 游戏视图
    UndoManager* _undoManager;        //! 撤销管理器
    
    bool _isAnimating;               //! 是否正在播放动画
};

#endif // __GAME_CONTROLLER_H__