#ifndef STACK_CONTROLLER_H
#define STACK_CONTROLLER_H

#include "../models/GameModel.h"
#include "../views/StackView.h"
#include "../views/CardView.h"
#include "../models/UndoModel.h"
#include "../managers/UndoManager.h"

/**
 * 备用牌堆控制器
 * 职责：处理备用牌堆的业务逻辑，协调StackView和GameModel
 */
class StackController
{
public:
    StackController();
    ~StackController();
    
    /**
     * 初始化控制器
     * @param gameModel 游戏数据模型
     * @param undoManager 回退管理器
     */
    void init(GameModel* gameModel, UndoManager* undoManager);
    
    /**
     * 初始化视图
     * @param stackView 备用牌堆视图
     * @param onCardReplacedCallback 卡牌替换后的回调函数
     */
    void initView(StackView* stackView,
                  const std::function<void(int, const cocos2d::Vec2&)>& onCardReplacedCallback = nullptr);
    
    /**
     * 处理卡牌点击事件（手牌区翻牌替换）
     * @param cardId 卡牌ID
     * @return 是否处理成功
     */
    bool handleCardClick(int cardId);
    
    /**
     * 处理回退操作
     * @param undoModel 回退数据模型
     * @return 是否处理成功
     */
    bool handleUndo(const UndoModel& undoModel);
    
    /**
     * 获取当前顶部卡牌ID
     * @return 卡牌ID，如果没有返回-1
     */
    int getCurrentTopCardId() const;
    
private:
    GameModel* _gameModel;       // 游戏数据模型
    StackView* _stackView;       // 备用牌堆视图
    UndoManager* _undoManager;   // 回退管理器
    std::function<void(int, const cocos2d::Vec2&)> _onCardReplacedCallback; // 卡牌替换回调
    
    /**
     * 用备用牌堆的牌替换手牌区顶部牌
     * @param stackCardId 备用牌堆卡牌ID
     * @param trayTopCardId 手牌区顶部牌ID
     */
    void replaceTrayWithStackCard(int stackCardId, int trayTopCardId);
};

#endif // STACK_CONTROLLER_H

