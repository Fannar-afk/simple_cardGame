#include "PlayFieldController.h"
#include "../views/TrayView.h"
#include "../views/GameView.h"
#include "../models/UndoModel.h"
#include "cocos2d.h"

PlayFieldController::PlayFieldController()
    : _gameModel(nullptr)
    , _playFieldView(nullptr)
    , _undoManager(nullptr)
{
}

PlayFieldController::~PlayFieldController()
{
}

void PlayFieldController::init(GameModel* gameModel, UndoManager* undoManager)
{
    _gameModel = gameModel;
    _undoManager = undoManager;
}

void PlayFieldController::initView(PlayFieldView* playFieldView,
                                   const std::function<void(int, const cocos2d::Vec2&)>& onCardMatchedCallback)
{
    _playFieldView = playFieldView;
    _onCardMatchedCallback = onCardMatchedCallback;
    
    if (_playFieldView)
    {
        // 注册卡牌点击回调
        _playFieldView->setCardClickCallback([this](int cardId) {
            handleCardClick(cardId);
        });
        
        // 创建并添加所有主牌区的卡牌视图
        if (_gameModel)
        {
            for (auto* cardModel : _gameModel->_playfieldCards)
            {
                if (cardModel && cardModel->_isFlipped)
                {
                    CardView* cardView = CardView::create(cardModel);
                    _playFieldView->addCardView(cardView);
                }
            }
        }
    }
}

bool PlayFieldController::handleCardClick(int cardId)
{
    if (!_gameModel || !_playFieldView)
    {
        return false;
    }
    
    CardModel* clickedCard = _gameModel->getCardById(cardId);
    if (!clickedCard)
    {
        return false;
    }
    
    // 检查卡牌是否在主牌区
    bool isInPlayField = false;
    for (auto* card : _gameModel->_playfieldCards)
    {
        if (card && card->_cardId == cardId)
        {
            isInPlayField = true;
            break;
        }
    }
    
    if (!isInPlayField)
    {
        return false;
    }
    
    // 检查是否可以匹配
    if (!_gameModel->_trayTopCard)
    {
        return false;
    }
    
    if (!canMatch(cardId, _gameModel->_trayTopCard))
    {
        return false;
    }
    
    // 执行匹配操作
    int trayTopCardId = _gameModel->_trayTopCard->_cardId;
    replaceTrayWithPlayFieldCard(cardId, trayTopCardId);
    
    return true;
}

bool PlayFieldController::handleUndo(const UndoModel& undoModel)
{
    // 注意：回退逻辑已经在GameController中处理，这里不需要重复处理
    // 这个方法保留是为了兼容性，但实际不会被调用
    return true;
}

bool PlayFieldController::canMatch(int cardId, const CardModel* trayTopCard) const
{
    if (!_gameModel || !trayTopCard)
    {
        return false;
    }
    
    CardModel* card = _gameModel->getCardById(cardId);
    if (!card)
    {
        return false;
    }
    
    return card->isMatch(*trayTopCard);
}

void PlayFieldController::replaceTrayWithPlayFieldCard(int playFieldCardId, int trayTopCardId)
{
    if (!_gameModel || !_playFieldView)
    {
        return;
    }
    
    CardModel* playFieldCard = _gameModel->getCardById(playFieldCardId);
    CardModel* trayTopCard = _gameModel->getCardById(trayTopCardId);
    
    if (!playFieldCard || !trayTopCard)
    {
        return;
    }
    
    // 记录回退信息
    cocos2d::Vec2 originalPos = playFieldCard->_position;
    cocos2d::Vec2 targetPos = trayTopCard->_position;
    
    UndoModel undoModel(UAT_PLAYFIELD_MATCH, playFieldCardId, trayTopCardId, originalPos, targetPos);
    if (_undoManager)
    {
        _undoManager->pushUndoRecord(undoModel);
    }
    
    // 更新模型：从主牌区移除，设置为新的手牌区顶部牌
    for (auto it = _gameModel->_playfieldCards.begin(); 
         it != _gameModel->_playfieldCards.end(); ++it)
    {
        if (*it && (*it)->_cardId == playFieldCardId)
        {
            _gameModel->_playfieldCards.erase(it);
            break;
        }
    }
    
    _gameModel->_trayTopCard = playFieldCard;
    playFieldCard->_position = targetPos;
    
    // 需求2：播放匹配动画（卡牌从桌面平移到手牌区顶部）
    // 先播放动画，动画完成后再从视图移除并更新手牌区
    _playFieldView->playMatchAnimation(playFieldCardId, targetPos, [this, playFieldCardId, targetPos]() {
        // 动画完成后，从主牌区视图移除
        _playFieldView->removeCardView(playFieldCardId);
        
        // 通知外部更新手牌区视图
        if (_onCardMatchedCallback)
        {
            _onCardMatchedCallback(playFieldCardId, targetPos);
        }
    });
}

