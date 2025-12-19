#ifndef TRAY_VIEW_H
#define TRAY_VIEW_H

#include "cocos2d.h"
#include "../models/CardModel.h"
#include <functional>

/**
 * 手牌区（底牌堆）视图
 * 职责：负责手牌区顶部牌的UI展示
 */
class TrayView : public cocos2d::Node
{
public:
    CREATE_FUNC(TrayView);

    // 重写 Node 的 init 方法（在 TrayView.cpp 中有对应实现）
    virtual bool init() override;

    /**
     * 更新顶部卡牌显示
     * @param cardModel 卡牌数据模型
     */
    void updateTopCard(const CardModel* cardModel);
    
    /**
     * 播放卡牌替换动画
     * @param newCardView 新卡牌视图
     * @param callback 动画完成回调
     */
    void playReplaceAnimation(cocos2d::Node* newCardView,
                              const std::function<void()>& callback = nullptr);
    
    /**
     * 播放回退动画
     * @param cardView 卡牌视图
     * @param originalPos 原始位置
     * @param callback 动画完成回调
     */
    void playUndoAnimation(cocos2d::Node* cardView, const cocos2d::Vec2& originalPos,
                          const std::function<void()>& callback = nullptr);
    
    /**
     * 获取顶部卡牌位置
     * @return 位置坐标
     */
    cocos2d::Vec2 getTopCardPosition() const;
    
    /**
     * 获取顶部卡牌视图
     * @return 顶部卡牌视图指针
     */
    cocos2d::Node* getTopCardView() const { return _topCardView; }
    
private:
    cocos2d::Node* _topCardView; // 顶部卡牌视图
    
    /**
     * 移除当前顶部卡牌
     */
    void removeTopCard();
};

#endif // TRAY_VIEW_H

