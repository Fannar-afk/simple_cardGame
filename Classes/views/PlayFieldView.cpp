#include "PlayFieldView.h"
#include "CardView.h"
#include "cocos2d.h"

void PlayFieldView::setCardClickCallback(const std::function<void(int)>& callback)
{
    _cardClickCallback = callback;
}

void PlayFieldView::addCardView(cocos2d::Node* cardView)
{
    if (!cardView)
    {
        return;
    }
    
    CardView* cv = dynamic_cast<CardView*>(cardView);
    if (cv)
    {
        int cardId = cv->getCardId();
        _cardViews[cardId] = cardView;
        addChild(cardView);
        
        // 添加触摸监听
        auto listener = cocos2d::EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [this, cardView](cocos2d::Touch* touch, cocos2d::Event* event) -> bool
        {
            cocos2d::Vec2 locationInNode = cardView->convertToNodeSpace(touch->getLocation());
            cocos2d::Size size = cardView->getContentSize();
            // 创建以节点中心为原点的矩形（Node的坐标系统）
            cocos2d::Rect rect(-size.width/2, -size.height/2, size.width, size.height);
            
            if (rect.containsPoint(locationInNode))
            {
                return true;
            }
            return false;
        };
        
        listener->onTouchEnded = [this, cardView](cocos2d::Touch* touch, cocos2d::Event* event)
        {
            onCardClicked(cardView);
        };
        
        cocos2d::Director::getInstance()->getEventDispatcher()
            ->addEventListenerWithSceneGraphPriority(listener, cardView);
    }
}

void PlayFieldView::removeCardView(int cardId)
{
    auto it = _cardViews.find(cardId);
    if (it != _cardViews.end())
    {
        it->second->removeFromParent();
        _cardViews.erase(it);
    }
}

cocos2d::Node* PlayFieldView::getCardView(int cardId)
{
    auto it = _cardViews.find(cardId);
    if (it != _cardViews.end())
    {
        return it->second;
    }
    return nullptr;
}

void PlayFieldView::playMatchAnimation(int cardId, const cocos2d::Vec2& targetPos,
                                      const std::function<void()>& callback)
{
    auto* cardView = getCardView(cardId);
    if (cardView)
    {
        CardView* cv = dynamic_cast<CardView*>(cardView);
        if (cv)
        {
            cv->playMoveAnimation(targetPos, 0.3f, callback);
        }
    }
}

void PlayFieldView::onCardClicked(cocos2d::Node* cardView)
{
    CardView* cv = dynamic_cast<CardView*>(cardView);
    if (cv && _cardClickCallback)
    {
        _cardClickCallback(cv->getCardId());
    }
}








