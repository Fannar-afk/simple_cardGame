#include "GameView.h"
#include "cocos2d.h"

bool GameView::init()
{
    if (!Node::init())
    {
        return false;
    }
    
    // 按照需求文档：设计分辨率1080*2080
    // 主牌区：1080*1500，位置在上方（y从580到2080）
    _playFieldView = PlayFieldView::create();
    _playFieldView->setContentSize(cocos2d::Size(1080, 1500));
    _playFieldView->setPosition(540, 1330); // 中心点：(540, 1330) = (1080/2, 580+1500/2)
    addChild(_playFieldView);
    
    // 备用牌堆：540*580，位置在下方左侧（x从0到540，y从0到580）
    _stackView = StackView::create();
    _stackView->setContentSize(cocos2d::Size(540, 580));
    _stackView->setPosition(270, 290); // 中心点：(270, 290) = (540/2, 580/2)
    addChild(_stackView);
    
    // 底牌堆（手牌区）：540*580，位置在下方右侧（x从540到1080，y从0到580）
    _trayView = TrayView::create();
    _trayView->setContentSize(cocos2d::Size(540, 580));
    _trayView->setPosition(810, 290); // 中心点：(810, 290) = (540+540/2, 580/2)
    addChild(_trayView);
    
    initLayout();
    
    return true;
}

void GameView::initLayout()
{
    // 可以在这里添加背景、边框等UI元素
}








