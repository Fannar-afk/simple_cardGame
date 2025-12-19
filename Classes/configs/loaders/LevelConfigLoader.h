#ifndef LEVEL_CONFIG_LOADER_H
#define LEVEL_CONFIG_LOADER_H

#include "../models/LevelConfig.h"

/**
 * 关卡配置加载器
 * 职责：负责从JSON文件加载关卡配置数据
 */
class LevelConfigLoader
{
public:
    /**
     * 加载关卡配置
     * @param levelId 关卡ID
     * @return 关卡配置对象，失败返回nullptr
     */
    static LevelConfig* loadLevelConfig(int levelId);
    
    /**
     * 从JSON字符串加载配置
     * @param jsonStr JSON字符串
     * @return 关卡配置对象，失败返回nullptr
     */
    static LevelConfig* loadFromJsonString(const std::string& jsonStr);
    
private:
};

#endif // LEVEL_CONFIG_LOADER_H

