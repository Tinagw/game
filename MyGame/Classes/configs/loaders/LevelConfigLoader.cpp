/****************************************************************************!
 * @brief 关卡配置文件加载器实现
 */
#include "LevelConfigLoader.h"
#include "cocos2d.h"

USING_NS_CC;

std::string LevelConfigLoader::getLevelFilePath(int levelId) {
    return StringUtils::format("level_%d.json", levelId);
}

LevelConfig LevelConfigLoader::loadLevelConfig(int levelId) {
    std::string filePath = getLevelFilePath(levelId);
    return loadLevelConfigFromFile(filePath);
}

LevelConfig LevelConfigLoader::loadLevelConfigFromFile(const std::string& filePath) {
    LevelConfig config;
    config.levelId = 0;
    
    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(filePath);
    CCLOG("LevelConfigLoader: Loading from path: %s", fullPath.c_str());
    
    // 使用Fileutils直接解析JSON
    ValueMap valueMap = FileUtils::getInstance()->getValueMapFromFile(fullPath);
    
    if (valueMap.empty()) {
        CCLOG("LevelConfigLoader: JSON parse error or empty file");
        return config;
    }
    
    CCLOG("LevelConfigLoader: JSON parsed successfully, keys: %d", (int)valueMap.size());
    parseLevelConfig(Value(valueMap), config);
    
    CCLOG("LevelConfigLoader: playfield cards: %d, stack cards: %d", 
          (int)config.playfield.size(), (int)config.stack.size());
    
    return config;
}

bool LevelConfigLoader::parseLevelConfig(const Value& jsonData, LevelConfig& outConfig) {
    if (jsonData.getType() != Value::Type::MAP) {
        return false;
    }
    
    const ValueMap& dict = jsonData.asValueMap();
    
    if (dict.find("levelId") != dict.end()) {
        outConfig.levelId = dict.at("levelId").asInt();
    }
    
    if (dict.find("playfield") != dict.end()) {
        outConfig.playfield = dict.at("playfield").asValueVector();
    }
    
    if (dict.find("stack") != dict.end()) {
        outConfig.stack = dict.at("stack").asValueVector();
    }
    
    return true;
}