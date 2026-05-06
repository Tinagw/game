/****************************************************************************!
 * @brief 游戏主场景实现
 */
#include "GameScene.h"
#include "../controllers/GameController.h"
#include "GameView.h"

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }
    
    // 创建游戏控制器
    _gameController = new GameController();
    _gameController->startGame(1);
    
    // 将游戏视图添加到场景
    GameView* gameView = _gameController->getView();
    if (gameView) {
        gameView->setPosition(cocos2d::Vec2::ZERO);
        addChild(gameView);
    }
    
    return true;
}