#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

#include "cocos2d.h"
#include <vector>

/**
 * 卡牌位置配置
 */
struct CardPositionConfig
{
    int CardFace;           // 卡牌点数
    int CardSuit;           // 卡牌花色
    cocos2d::Vec2 Position; // 卡牌位置
};

/**
 * 关卡配置类
 * 职责：存储关卡静态配置数据
 */
class LevelConfig
{
public:
    std::vector<CardPositionConfig> Playfield; // 主牌区配置
    std::vector<CardPositionConfig> Stack;     // 备用牌堆配置
    
    LevelConfig() {}
    ~LevelConfig() {}
};

#endif // LEVEL_CONFIG_H

