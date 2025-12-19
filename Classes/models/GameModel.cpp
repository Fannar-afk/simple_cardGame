#include "GameModel.h"

GameModel::GameModel()
    : _trayTopCard(nullptr)
    , _currentStackIndex(0)
{
}

GameModel::~GameModel()
{
    clear();
}

CardModel* GameModel::getCardById(int cardId)
{
    // 在主牌区查找
    for (auto* card : _playfieldCards)
    {
        if (card && card->_cardId == cardId)
        {
            return card;
        }
    }
    
    // 在备用牌堆查找
    for (auto* card : _stackCards)
    {
        if (card && card->_cardId == cardId)
        {
            return card;
        }
    }
    
    // 检查手牌区顶部牌
    if (_trayTopCard && _trayTopCard->_cardId == cardId)
    {
        return _trayTopCard;
    }
    
    return nullptr;
}

void GameModel::clear()
{
    // 清理主牌区
    for (auto* card : _playfieldCards)
    {
        if (card)
        {
            delete card;
        }
    }
    _playfieldCards.clear();
    
    // 清理备用牌堆
    for (auto* card : _stackCards)
    {
        if (card)
        {
            delete card;
        }
    }
    _stackCards.clear();
    
    // 清理手牌区顶部牌
    if (_trayTopCard)
    {
        delete _trayTopCard;
        _trayTopCard = nullptr;
    }
    
    _currentStackIndex = 0;
}








