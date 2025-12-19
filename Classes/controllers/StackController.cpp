#include "StackController.h"
#include "../views/TrayView.h"
#include "../models/UndoModel.h"
#include "cocos2d.h"

StackController::StackController()
    : _gameModel(nullptr)
    , _stackView(nullptr)
    , _undoManager(nullptr)
{
}

StackController::~StackController()
{
}

void StackController::init(GameModel* gameModel, UndoManager* undoManager)
{
    _gameModel = gameModel;
    _undoManager = undoManager;
}

void StackController::initView(StackView* stackView,
                               const std::function<void(int, const cocos2d::Vec2&)>& onCardReplacedCallback)
{
    _stackView = stackView;
    _onCardReplacedCallback = onCardReplacedCallback;
    
    if (_stackView)
    {
        // 注册卡牌点击回调
        _stackView->setCardClickCallback([this](int cardId) {
            handleCardClick(cardId);
        });
        
        // 创建并添加所有备用牌堆的卡牌视图
        // 注意：初始手牌区顶部牌来自备用牌堆第一张，所以备用牌堆视图不显示第一张
        if (_gameModel)
        {
            for (size_t i = 0; i < _gameModel->_stackCards.size(); i++)
            {
                CardModel* cardModel = _gameModel->_stackCards[i];
                if (cardModel)
                {
                    // 跳过第一张卡牌（如果它是当前手牌区顶部牌）
                    if (i == 0 && _gameModel->_trayTopCard && 
                        _gameModel->_trayTopCard->_cardId == cardModel->_cardId)
                    {
                        continue; // 第一张已经在手牌区，不在备用牌堆显示
                    }
                    
                    CardView* cardView = CardView::create(cardModel);
                    _stackView->addCardView(cardView);
                }
            }
        }
    }
}

bool StackController::handleCardClick(int cardId)
{
    if (!_gameModel || !_stackView)
    {
        return false;
    }
    
    CardModel* clickedCard = _gameModel->getCardById(cardId);
    if (!clickedCard)
    {
        return false;
    }
    
    // 检查卡牌是否在备用牌堆
    bool isInStack = false;
    for (auto* card : _gameModel->_stackCards)
    {
        if (card && card->_cardId == cardId)
        {
            isInStack = true;
            break;
        }
    }
    
    if (!isInStack)
    {
        return false;
    }
    
    // 执行替换操作
    if (!_gameModel->_trayTopCard)
    {
        return false;
    }
    
    int trayTopCardId = _gameModel->_trayTopCard->_cardId;
    replaceTrayWithStackCard(cardId, trayTopCardId);
    
    return true;
}

bool StackController::handleUndo(const UndoModel& undoModel)
{
    // 注意：回退逻辑已经在GameController中处理，这里不需要重复处理
    // 这个方法保留是为了兼容性，但实际不会被调用
    return true;
}

int StackController::getCurrentTopCardId() const
{
    if (!_gameModel || _gameModel->_stackCards.empty())
    {
        return -1;
    }
    
    if (_gameModel->_currentStackIndex >= 0 && 
        _gameModel->_currentStackIndex < (int)_gameModel->_stackCards.size())
    {
        CardModel* card = _gameModel->_stackCards[_gameModel->_currentStackIndex];
        return card ? card->_cardId : -1;
    }
    
    return -1;
}

void StackController::replaceTrayWithStackCard(int stackCardId, int trayTopCardId)
{
    if (!_gameModel || !_stackView)
    {
        return;
    }
    
    CardModel* stackCard = _gameModel->getCardById(stackCardId);
    CardModel* trayTopCard = _gameModel->getCardById(trayTopCardId);
    
    if (!stackCard || !trayTopCard)
    {
        return;
    }
    
    // 记录回退信息
    cocos2d::Vec2 originalPos = stackCard->_position;
    cocos2d::Vec2 targetPos = trayTopCard->_position;
    
    UndoModel undoModel(UAT_STACK_REPLACE, stackCardId, trayTopCardId, originalPos, targetPos);
    if (_undoManager)
    {
        _undoManager->pushUndoRecord(undoModel);
    }
    
    // 更新模型：设置为新的手牌区顶部牌
    _gameModel->_trayTopCard = stackCard;
    stackCard->_position = targetPos;
    
    // 更新备用牌堆索引：找到被抽取的卡牌在备用牌堆中的位置
    for (size_t i = 0; i < _gameModel->_stackCards.size(); i++)
    {
        if (_gameModel->_stackCards[i] && _gameModel->_stackCards[i]->_cardId == stackCardId)
        {
            _gameModel->_currentStackIndex = (int)i;
            break;
        }
    }
    
    // 需求1：播放替换动画（卡牌从备用牌堆平移到手牌区顶部）
    // 先播放动画，动画完成后再从视图移除并更新手牌区
    _stackView->playReplaceAnimation(stackCardId, targetPos, [this, stackCardId, targetPos]() {
        // 动画完成后，从备用牌堆视图移除
        _stackView->removeCardView(stackCardId);
        
        // 通知外部更新手牌区视图
        if (_onCardReplacedCallback)
        {
            _onCardReplacedCallback(stackCardId, targetPos);
        }
    });
}

