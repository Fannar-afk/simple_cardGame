#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "CardModel.h"
#include <vector>
#include <map>

/**
 * 游戏数据模型
 * 职责：存储游戏运行时的所有数据状态
 */
class GameModel
{
public:
    std::vector<CardModel*> _playfieldCards;  // 主牌区的卡牌列表
    std::vector<CardModel*> _stackCards;      // 备用牌堆的卡牌列表
    CardModel* _trayTopCard;                  // 手牌区顶部卡牌（底牌堆）
    int _currentStackIndex;                   // 当前备用牌堆索引
    
    GameModel();
    ~GameModel();
    
    /**
     * 根据ID获取卡牌
     * @param cardId 卡牌ID
     * @return 卡牌模型指针，不存在返回nullptr
     */
    CardModel* getCardById(int cardId);
    
    /**
     * 清理所有卡牌数据
     */
    void clear();
};

#endif // GAME_MODEL_H








