/****************************************************************************!
 * @brief 游戏主场景
 *
 * 作为游戏入口场景，组织所有游戏元素
 */
#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "controllers/GameController.h"

class GameScene : public cocos2d::Scene {
public:
    CREATE_FUNC(GameScene);
    
    virtual bool init() override;
    
    //! 获取游戏控制器
    GameController* getGameController() const { return _gameController; }

private:
    GameController* _gameController;
};

#endif // __GAME_SCENE_H__