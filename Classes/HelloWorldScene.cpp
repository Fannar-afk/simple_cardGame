#include "HelloWorldScene.h"
#include "controllers/GameController.h"
#include "cocos2d.h"
#include "ui/CocosGUI.h" // UI 按钮等控件头文件

USING_NS_CC;
using namespace cocos2d::ui; // 使用 cocos2d::ui 命名空间，方便直接写 Button

Scene* HelloWorldScene::createScene()
{
    return HelloWorldScene::create();
}

bool HelloWorldScene::init()
{
    if (!Scene::init())
    {
        return false;
    }
    
    // 创建游戏控制器并开始游戏
    _gameController = new GameController();
    if (!_gameController->startGame(1)) // 使用关卡1
    {
        cocos2d::log("Failed to start game");
        return false;
    }
    
    // 添加游戏视图到场景
    GameView* gameView = _gameController->getGameView();
    if (gameView)
    {
        addChild(gameView);
    }
    
    // 创建回退按钮
    createUndoButton();
    
    return true;
}

void HelloWorldScene::createUndoButton()
{
    auto undoButton = Button::create();
    undoButton->setTitleText("Undo");
    undoButton->setTitleFontSize(40);
    undoButton->setPosition(cocos2d::Vec2(100, 1950)); // 右上角位置
    undoButton->addClickEventListener([this](cocos2d::Ref* sender) {
        onUndoButtonClicked(sender);
    });
    addChild(undoButton);
}

void HelloWorldScene::onUndoButtonClicked(cocos2d::Ref* sender)
{
    if (_gameController)
    {
        _gameController->handleUndo();
    }
}

