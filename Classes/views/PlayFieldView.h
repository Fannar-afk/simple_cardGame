#ifndef PLAY_FIELD_VIEW_H
#define PLAY_FIELD_VIEW_H

#include "cocos2d.h"
#include <functional>
#include <map>

/**
 * 主牌区视图
 * 职责：负责主牌区的UI展示和用户交互
 */
class PlayFieldView : public cocos2d::Node
{
public:
    CREATE_FUNC(PlayFieldView);
    
    /**
     * 设置卡牌点击回调
     * @param callback 回调函数，参数为卡牌ID
     */
    void setCardClickCallback(const std::function<void(int)>& callback);
    
    /**
     * 添加卡牌视图
     * @param cardView 卡牌视图
     */
    void addCardView(cocos2d::Node* cardView);
    
    /**
     * 移除卡牌视图
     * @param cardId 卡牌ID
     */
    void removeCardView(int cardId);
    
    /**
     * 获取卡牌视图
     * @param cardId 卡牌ID
     * @return 卡牌视图，不存在返回nullptr
     */
    cocos2d::Node* getCardView(int cardId);
    
    /**
     * 播放卡牌匹配动画
     * @param cardId 卡牌ID
     * @param targetPos 目标位置
     * @param callback 动画完成回调
     */
    void playMatchAnimation(int cardId, const cocos2d::Vec2& targetPos,
                           const std::function<void()>& callback = nullptr);
    
private:
    std::function<void(int)> _cardClickCallback;
    std::map<int, cocos2d::Node*> _cardViews; // 卡牌ID到视图的映射
    
    /**
     * 处理卡牌点击事件
     * @param cardView 被点击的卡牌视图
     */
    void onCardClicked(cocos2d::Node* cardView);
};

#endif // PLAY_FIELD_VIEW_H

