#include "CardView.h"
#include "../configs/models/CardResConfig.h"
#include "../models/CardModel.h"

CardView* CardView::create(const CardModel* cardModel)
{
    CardView* view = new CardView();
    if (view && view->init(cardModel))
    {
        view->autorelease();
        return view;
    }
    delete view;
    return nullptr;
}

bool CardView::init()
{
    // 调用父类默认初始化
    return Node::init();
}

bool CardView::init(const CardModel* cardModel)
{
    if (!Node::init())
    {
        return false;
    }
    
    _cardModel = cardModel;
    _cardId = cardModel ? cardModel->_cardId : -1;
    
    // 设置内容大小（用于触摸检测）
    setContentSize(cocos2d::Size(140, 200));  // 标准卡牌尺寸
    
    updateCardDisplay();
    
    if (cardModel)
    {
        setPosition(cardModel->_position);
    }
    
    return true;
}

void CardView::updateCard(const CardModel* cardModel)
{
    _cardModel = cardModel;
    if (cardModel)
    {
        _cardId = cardModel->_cardId;
        updateCardDisplay();
        setPosition(cardModel->_position);
    }
}

void CardView::playMoveAnimation(const cocos2d::Vec2& targetPos, float duration,
                                 const std::function<void()>& callback)
{
    auto moveAction = cocos2d::MoveTo::create(duration, targetPos);
    
    if (callback)
    {
        auto callbackAction = cocos2d::CallFunc::create(callback);
        auto sequence = cocos2d::Sequence::create(moveAction, callbackAction, nullptr);
        runAction(sequence);
    }
    else
    {
        runAction(moveAction);
    }
}

void CardView::updateCardDisplay()
{
    if (!_cardModel)
    {
        return;
    }
    
    // 清除所有子节点
    removeAllChildren();
    
    if (!_cardModel->_isFlipped)
    {
        // 卡牌背面：只显示背景
        auto backSprite = cocos2d::Sprite::create(CardResConfig::kCardBackPath);
        if (backSprite)
        {
            backSprite->setPosition(0, 0);
            addChild(backSprite);
        }
    }
    else
    {
        // 卡牌正面：组合显示背景、数字、花色
        // 1. 背景
        auto bgSprite = cocos2d::Sprite::create(CardResConfig::kCardBackPath);
        if (bgSprite)
        {
            bgSprite->setPosition(0, 0);
            addChild(bgSprite);
        }
        
        // 判断是否为红色（方块=CST_DIAMONDS, 红桃=CST_HEARTS）
        bool isRed = (_cardModel->_suit == CST_DIAMONDS || _cardModel->_suit == CST_HEARTS);
        
        // 2. 左上角小号数字
        std::string smallNumberPath = CardResConfig::getNumberImagePath(
            _cardModel->_face, false, isRed);
        auto smallNumberSprite = cocos2d::Sprite::create(smallNumberPath);
        if (smallNumberSprite)
        {
            // 左上角位置（相对于卡牌中心，卡牌尺寸140x200）
            smallNumberSprite->setPosition(-50, 70);
            addChild(smallNumberSprite);
        }
        
        // 3. 左上角花色
        std::string suitPath = CardResConfig::getSuitImagePath(_cardModel->_suit);
        auto smallSuitSprite = cocos2d::Sprite::create(suitPath);
        if (smallSuitSprite)
        {
            // 左上角花色位置（在数字下方）
            smallSuitSprite->setPosition(-50, 40);
            smallSuitSprite->setScale(0.4f);  // 缩小花色图标
            addChild(smallSuitSprite);
        }
        
        // 4. 右下角小号数字（倒过来显示）
        auto smallNumberSprite2 = cocos2d::Sprite::create(smallNumberPath);
        if (smallNumberSprite2)
        {
            smallNumberSprite2->setPosition(50, -70);
            smallNumberSprite2->setRotation(180);  // 旋转180度
            addChild(smallNumberSprite2);
        }
        
        // 5. 右下角花色（倒过来显示）
        auto smallSuitSprite2 = cocos2d::Sprite::create(suitPath);
        if (smallSuitSprite2)
        {
            smallSuitSprite2->setPosition(50, -40);
            smallSuitSprite2->setScale(0.4f);
            smallSuitSprite2->setRotation(180);  // 旋转180度
            addChild(smallSuitSprite2);
        }
        
        // 6. 中间大号数字和花色
        std::string bigNumberPath = CardResConfig::getNumberImagePath(
            _cardModel->_face, true, isRed);
        auto bigNumberSprite = cocos2d::Sprite::create(bigNumberPath);
        if (bigNumberSprite)
        {
            bigNumberSprite->setPosition(0, 10);  // 居中偏上
            addChild(bigNumberSprite);
        }
        
        auto bigSuitSprite = cocos2d::Sprite::create(suitPath);
        if (bigSuitSprite)
        {
            bigSuitSprite->setPosition(0, -30);  // 在数字下方
            bigSuitSprite->setScale(0.8f);  // 稍微缩小
            addChild(bigSuitSprite);
        }
    }
}

