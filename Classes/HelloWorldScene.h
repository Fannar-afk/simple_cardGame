#ifndef HELLO_WORLD_SCENE_H
#define HELLO_WORLD_SCENE_H

#include "cocos2d.h"
#include "controllers/GameController.h"

/**
 * 游戏主场景
 * 职责：游戏场景的初始化和UI布局
 */
class HelloWorldScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    
    virtual bool init() override;
    
    CREATE_FUNC(HelloWorldScene);
    
private:
    GameController* _gameController; // 游戏控制器
    
    /**
     * 创建回退按钮
     */
    void createUndoButton();
    
    /**
     * 回退按钮点击回调
     */
    void onUndoButtonClicked(cocos2d::Ref* sender);
};

#endif // HELLO_WORLD_SCENE_H

