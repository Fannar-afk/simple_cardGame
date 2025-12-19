#ifndef GAME_MODEL_FROM_LEVEL_GENERATOR_H
#define GAME_MODEL_FROM_LEVEL_GENERATOR_H

#include "../configs/models/LevelConfig.h"
#include "../models/GameModel.h"

/**
 * 游戏模型生成服务
 * 职责：将静态配置（LevelConfig）转换为动态运行时数据（GameModel）
 * 这是一个无状态服务，不持有数据，只负责数据转换
 */
class GameModelFromLevelGenerator
{
public:
    /**
     * 从关卡配置生成游戏模型
     * @param levelConfig 关卡配置
     * @return 生成的游戏模型，调用者负责释放
     */
    static GameModel* generateGameModel(const LevelConfig& levelConfig);
    
private:
    /**
     * 生成唯一卡牌ID
     * @return 卡牌ID
     */
    static int generateCardId();
    
    static int s_nextCardId;
};

#endif // GAME_MODEL_FROM_LEVEL_GENERATOR_H








