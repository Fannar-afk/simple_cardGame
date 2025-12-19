#ifndef CARD_VIEW_H
#define CARD_VIEW_H

#include "cocos2d.h"
#include "../models/CardModel.h"

/**
 * 卡牌视图
 * 职责：负责卡牌的UI展示和用户交互
 * 注意：由于资源是分离的（背景、数字、花色），使用Node组合显示
 */
class CardView : public cocos2d::Node
{
public:
    /**
     * 默认初始化（不带参数）
     * 为了兼容引擎内部可能调用的 init() 接口，简单调用父类 Node::init()
     */
    virtual bool init() override;

    /**
     * 创建卡牌视图
     * @param cardModel 卡牌数据模型（const指针，只读）
     * @return 卡牌视图实例
     */
    static CardView* create(const CardModel* cardModel);
    
    /**
     * 初始化卡牌视图（带模型参数）
     * @param cardModel 卡牌数据模型
     * @return 是否初始化成功
     */
    bool init(const CardModel* cardModel);
    
    /**
     * 更新卡牌显示（根据模型数据更新视图）
     * @param cardModel 卡牌数据模型
     */
    void updateCard(const CardModel* cardModel);
    
    /**
     * 播放平移动画
     * @param targetPos 目标位置
     * @param duration 动画时长
     * @param callback 动画完成回调
     */
    void playMoveAnimation(const cocos2d::Vec2& targetPos, float duration, 
                          const std::function<void()>& callback = nullptr);
    
    /**
     * 获取卡牌ID
     * @return 卡牌ID
     */
    int getCardId() const { return _cardId; }
    
private:
    int _cardId; // 卡牌ID
    const CardModel* _cardModel; // 卡牌模型指针（const，只读）
    
    /**
     * 更新卡牌正面/背面显示
     */
    void updateCardDisplay();
};

#endif // CARD_VIEW_H

