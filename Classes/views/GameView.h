#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include "cocos2d.h"
#include "PlayFieldView.h"
#include "StackView.h"
#include "TrayView.h"

/**
 * 游戏主视图
 * 职责：负责整个游戏界面的布局和展示
 */
class GameView : public cocos2d::Node
{
public:
    CREATE_FUNC(GameView);
    
    /**
     * 初始化游戏视图
     * @return 是否初始化成功
     */
    virtual bool init() override;
    
    /**
     * 获取主牌区视图
     * @return 主牌区视图指针
     */
    PlayFieldView* getPlayFieldView() const { return _playFieldView; }
    
    /**
     * 获取备用牌堆视图
     * @return 备用牌堆视图指针
     */
    StackView* getStackView() const { return _stackView; }
    
    /**
     * 获取手牌区视图
     * @return 手牌区视图指针
     */
    TrayView* getTrayView() const { return _trayView; }
    
private:
    PlayFieldView* _playFieldView; // 主牌区视图
    StackView* _stackView;         // 备用牌堆视图
    TrayView* _trayView;           // 手牌区视图
    
    /**
     * 初始化UI布局
     */
    void initLayout();
};

#endif // GAME_VIEW_H








