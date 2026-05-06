/****************************************************************************!
 * @brief 关卡配置文件加载器
 *
 * 负责从JSON文件加载关卡配置
 */
#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "configs/models/CardConfig.h"
#include <string>

class LevelConfigLoader {
public:
    //! 加载关卡配置
    static LevelConfig loadLevelConfig(int levelId);
    
    //! 从文件路径加载
    static LevelConfig loadLevelConfigFromFile(const std::string& filePath);
    
    //! 解析JSON到LevelConfig
    static bool parseLevelConfig(const cocos2d::Value& jsonData, LevelConfig& outConfig);

private:
    static std::string getLevelFilePath(int levelId);
};

#endif // __LEVEL_CONFIG_LOADER_H__