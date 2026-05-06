/****************************************************************************!
 * @brief 游戏模型生成服务
 *
 * 将静态关卡配置转换为运行时游戏数据
 */
#ifndef __GAME_MODEL_GENERATOR_SERVICE_H__
#define __GAME_MODEL_GENERATOR_SERVICE_H__

#include "../models/GameModel.h"
#include "../configs/models/CardConfig.h"

class GameModelGeneratorService {
public:
    //! 根据关卡配置生成游戏模型
    static GameModel* generateGameModel(const LevelConfig& levelConfig);
    
    //! 创建卡牌模型
    static CardModel* createCardModel(int id, int face, int suit, bool isRevealed);
    
    //! 复制卡牌模型
    static CardModel* cloneCardModel(CardModel* original, int newId);
};

#endif // __GAME_MODEL_GENERATOR_SERVICE_H__