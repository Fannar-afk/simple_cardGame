#include "GameModelFromLevelGenerator.h"
#include "../models/CardModel.h"
#include "cocos2d.h"

int GameModelFromLevelGenerator::s_nextCardId = 1;

GameModel* GameModelFromLevelGenerator::generateGameModel(const LevelConfig& levelConfig)
{
    GameModel* gameModel = new GameModel();
    
    // 生成主牌区的卡牌
    // 主牌区中心点在(540, 1330)，JSON中的位置是绝对坐标，需要转换为相对于PlayFieldView的坐标
    // PlayFieldView的anchorPoint是(0.5, 0.5)，所以位置是相对于中心点的
    // 相对于PlayFieldView的位置 = JSON位置 - PlayFieldView中心点
    const float playFieldCenterX = 540.0f;
    const float playFieldCenterY = 1330.0f;
    for (const auto& cardConfig : levelConfig.Playfield)
    {
        int cardId = generateCardId();
        CardModel* card = new CardModel(cardId, cardConfig.CardFace, cardConfig.CardSuit, true);
        // 转换坐标：从绝对坐标转换为相对于PlayFieldView中心点的坐标
        card->_position = cocos2d::Vec2(
            cardConfig.Position.x - playFieldCenterX,
            cardConfig.Position.y - playFieldCenterY
        );
        gameModel->_playfieldCards.push_back(card);
    }
    
    // 生成备用牌堆的卡牌
    // 备用牌堆在下方左侧（540*580区域），卡牌应该堆叠显示
    int stackIndex = 0;
    for (const auto& cardConfig : levelConfig.Stack)
    {
        int cardId = generateCardId();
        CardModel* card = new CardModel(cardId, cardConfig.CardFace, cardConfig.CardSuit, true);
        // 备用牌堆卡牌位置：在540*580区域内，从左到右堆叠
        // 相对于StackView节点（中心点在270,290），每张卡牌稍微偏移
        card->_position = cocos2d::Vec2(100 + stackIndex * 20, 290 - stackIndex * 5);
        gameModel->_stackCards.push_back(card);
        stackIndex++;
    }
    
    // 设置初始手牌区顶部牌（使用备用牌堆的第一张）
    // 按照需求文档：初始有一张底牌，来自备用牌堆第一张
    if (!gameModel->_stackCards.empty())
    {
        gameModel->_trayTopCard = gameModel->_stackCards[0];
        gameModel->_currentStackIndex = 0;
        // 设置底牌位置：底牌堆中心（相对于TrayView节点，中心点在270,290）
        gameModel->_trayTopCard->_position = cocos2d::Vec2(270, 290);
    }
    
    return gameModel;
}

int GameModelFromLevelGenerator::generateCardId()
{
    return s_nextCardId++;
}








