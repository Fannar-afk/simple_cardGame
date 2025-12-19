#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../controllers/PlayFieldController.h"
#include "../controllers/StackController.h"
#include "../managers/UndoManager.h"
#include "../configs/models/LevelConfig.h"

/**
 * 游戏主控制器
 * 职责：管理整个游戏流程，协调各个子控制器和视图
 */
class GameController
{
public:
    GameController();
    ~GameController();
    
    /**
     * 开始游戏
     * @param levelId 关卡ID
     * @return 是否成功
     */
    bool startGame(int levelId);
    
    /**
     * 获取游戏视图
     * @return 游戏视图指针
     */
    GameView* getGameView() const { return _gameView; }
    
    /**
     * 处理回退操作
     * @return 是否处理成功
     */
    bool handleUndo();
    
private:
    GameModel* _gameModel;                 // 游戏数据模型
    GameView* _gameView;                   // 游戏视图
    PlayFieldController* _playFieldController; // 主牌区控制器
    StackController* _stackController;     // 备用牌堆控制器
    UndoManager* _undoManager;             // 回退管理器
    
    /**
     * 初始化游戏数据
     * @param levelConfig 关卡配置
     * @return 是否成功
     */
    bool initGameModel(const LevelConfig& levelConfig);
    
    /**
     * 初始化游戏视图
     * @return 是否成功
     */
    bool initGameView();
    
    /**
     * 更新手牌区视图
     */
    void updateTrayView();
    
    /**
     * 处理主牌区卡牌匹配后的视图更新
     * @param cardId 卡牌ID
     * @param targetPos 目标位置
     */
    void onPlayFieldCardMatched(int cardId, const cocos2d::Vec2& targetPos);
    
    /**
     * 处理备用牌堆卡牌替换后的视图更新
     * @param cardId 卡牌ID
     * @param targetPos 目标位置
     */
    void onStackCardReplaced(int cardId, const cocos2d::Vec2& targetPos);
};

#endif // GAME_CONTROLLER_H








