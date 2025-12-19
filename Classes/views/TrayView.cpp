#include "TrayView.h"
#include "CardView.h"
#include "cocos2d.h"

bool TrayView::init()
{
    if (!Node::init())
    {
        return false;
    }
    
    _topCardView = nullptr;
    return true;
}

void TrayView::updateTopCard(const CardModel* cardModel)
{
    if (!cardModel)
    {
        removeTopCard();
        return;
    }
    
    // 移除旧卡牌
    removeTopCard();
    
    // 创建新卡牌视图
    _topCardView = CardView::create(cardModel);
    if (_topCardView)
    {
        _topCardView->setPosition(getTopCardPosition());
        addChild(_topCardView);
    }
}

void TrayView::playReplaceAnimation(cocos2d::Node* newCardView,
                                    const std::function<void()>& callback)
{
    if (!newCardView)
    {
        return;
    }
    
    // 移除旧卡牌
    removeTopCard();
    
    // 添加新卡牌并播放动画
    _topCardView = newCardView;
    cocos2d::Vec2 targetPos = getTopCardPosition();
    _topCardView->setPosition(newCardView->getPosition());
    addChild(_topCardView);
    
    CardView* cv = dynamic_cast<CardView*>(_topCardView);
    if (cv)
    {
        cv->playMoveAnimation(targetPos, 0.3f, callback);
    }
}

void TrayView::playUndoAnimation(cocos2d::Node* cardView, const cocos2d::Vec2& originalPos,
                                 const std::function<void()>& callback)
{
    if (!cardView)
    {
        return;
    }
    
    CardView* cv = dynamic_cast<CardView*>(cardView);
    if (cv)
    {
        // 需求3：回退功能 - 卡牌需要反方向平移（MoveTo）回原位置
        // 先播放动画，动画完成后再移除卡牌
        cv->playMoveAnimation(originalPos, 0.3f, [this, cardView, callback]() {
            // 动画完成后，如果这是顶部卡牌，则移除
            if (cardView == _topCardView)
            {
                removeTopCard();
            }
            // 执行回调
            if (callback)
            {
                callback();
            }
        });
    }
}

cocos2d::Vec2 TrayView::getTopCardPosition() const
{
    // 手牌区顶部牌位置（底牌堆中心）
    // 底牌堆区域：540*580，中心点在(810, 290)
    // 但相对于TrayView节点本身，中心点是(270, 290)
    return cocos2d::Vec2(270, 290); // 540*580的中心点（相对于TrayView节点）
}

void TrayView::removeTopCard()
{
    if (_topCardView)
    {
        _topCardView->removeFromParent();
        _topCardView = nullptr;
    }
}








