#ifndef PLAY_FIELD_CONTROLLER_H
#define PLAY_FIELD_CONTROLLER_H

#include "../models/GameModel.h"
#include "../views/PlayFieldView.h"
#include "../views/CardView.h"
#include "../models/UndoModel.h"
#include "../managers/UndoManager.h"

/**
 * 主牌区控制器
 * 职责：处理主牌区的业务逻辑，协调PlayFieldView和GameModel
 */
class PlayFieldController
{
public:
    PlayFieldController();
    ~PlayFieldController();
    
    /**
     * 初始化控制器
     * @param gameModel 游戏数据模型
     * @param undoManager 回退管理器
     */
    void init(GameModel* gameModel, UndoManager* undoManager);
    
    /**
     * 初始化视图
     * @param playFieldView 主牌区视图
     * @param onCardMatchedCallback 卡牌匹配后的回调函数
     */
    void initView(PlayFieldView* playFieldView, 
                  const std::function<void(int, const cocos2d::Vec2&)>& onCardMatchedCallback = nullptr);
    
    /**
     * 处理卡牌点击事件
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
     * 检查卡牌是否可以匹配
     * @param cardId 卡牌ID
     * @param trayTopCard 手牌区顶部牌
     * @return 是否匹配
     */
    bool canMatch(int cardId, const CardModel* trayTopCard) const;
    
private:
    GameModel* _gameModel;           // 游戏数据模型
    PlayFieldView* _playFieldView;   // 主牌区视图
    UndoManager* _undoManager;       // 回退管理器
    std::function<void(int, const cocos2d::Vec2&)> _onCardMatchedCallback; // 卡牌匹配回调
    
    /**
     * 用桌面牌替换手牌区顶部牌
     * @param playFieldCardId 桌面牌ID
     * @param trayTopCardId 手牌区顶部牌ID
     */
    void replaceTrayWithPlayFieldCard(int playFieldCardId, int trayTopCardId);
};

#endif // PLAY_FIELD_CONTROLLER_H

