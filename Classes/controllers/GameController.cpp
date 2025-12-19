#include "GameController.h"
#include "../services/GameModelFromLevelGenerator.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../views/TrayView.h"
#include "../views/CardView.h"
#include "../models/UndoModel.h"
#include "cocos2d.h"

GameController::GameController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
    , _playFieldController(nullptr)
    , _stackController(nullptr)
    , _undoManager(nullptr)
{
}

GameController::~GameController()
{
    if (_gameModel)
    {
        delete _gameModel;
        _gameModel = nullptr;
    }
    
    if (_playFieldController)
    {
        delete _playFieldController;
        _playFieldController = nullptr;
    }
    
    if (_stackController)
    {
        delete _stackController;
        _stackController = nullptr;
    }
    
    if (_undoManager)
    {
        delete _undoManager;
        _undoManager = nullptr;
    }
}

bool GameController::startGame(int levelId)
{
    // 加载关卡配置
    LevelConfig* levelConfig = LevelConfigLoader::loadLevelConfig(levelId);
    if (!levelConfig)
    {
        cocos2d::log("GameController: Failed to load level config %d", levelId);
        return false;
    }
    
    // 初始化游戏数据
    if (!initGameModel(*levelConfig))
    {
        delete levelConfig;
        return false;
    }
    
    delete levelConfig;
    
    // 初始化游戏视图
    if (!initGameView())
    {
        return false;
    }
    
    return true;
}

bool GameController::initGameModel(const LevelConfig& levelConfig)
{
    // 生成游戏模型
    _gameModel = GameModelFromLevelGenerator::generateGameModel(levelConfig);
    if (!_gameModel)
    {
        cocos2d::log("GameController: Failed to generate game model");
        return false;
    }
    
    // 创建回退管理器
    _undoManager = new UndoManager();
    _undoManager->init();
    
    // 创建子控制器
    _playFieldController = new PlayFieldController();
    _playFieldController->init(_gameModel, _undoManager);
    
    _stackController = new StackController();
    _stackController->init(_gameModel, _undoManager);
    
    return true;
}

bool GameController::initGameView()
{
    // 创建游戏视图
    _gameView = GameView::create();
    if (!_gameView)
    {
        return false;
    }
    
    // 初始化子控制器的视图
    _playFieldController->initView(_gameView->getPlayFieldView(),
        [this](int cardId, const cocos2d::Vec2& targetPos) {
            onPlayFieldCardMatched(cardId, targetPos);
        });
    _stackController->initView(_gameView->getStackView(),
        [this](int cardId, const cocos2d::Vec2& targetPos) {
            onStackCardReplaced(cardId, targetPos);
        });
    
    // 初始化手牌区视图
    updateTrayView();
    
    return true;
}

void GameController::updateTrayView()
{
    if (!_gameView || !_gameModel)
    {
        return;
    }
    
    TrayView* trayView = _gameView->getTrayView();
    if (trayView)
    {
        trayView->updateTopCard(_gameModel->_trayTopCard);
    }
}

bool GameController::handleUndo()
{
    if (!_undoManager || !_undoManager->hasUndoRecord())
    {
        return false;
    }
    
    UndoModel* undoModel = _undoManager->popUndoRecord();
    if (!undoModel)
    {
        return false;
    }
    
    bool success = false;
    
    // 根据操作类型处理回退
    if (undoModel->_actionType == UAT_PLAYFIELD_MATCH)
    {
        // 需求3：回退功能 - 桌面牌匹配的回退
        // 当前手牌区的卡牌（就是之前匹配过来的桌面牌）需要反着平移回主牌区
        
        CardModel* currentTrayCard = _gameModel->_trayTopCard;
        if (currentTrayCard && currentTrayCard->_cardId == undoModel->_cardId)
        {
            // 获取手牌区视图中的卡牌视图
            TrayView* trayView = _gameView->getTrayView();
            if (trayView)
            {
                cocos2d::Node* cardView = trayView->getTopCardView();
                if (cardView)
                {
                    // 需求3：播放反方向平移动画（从手牌区位置回到主牌区原位置）
                    // 动画完成后，恢复模型状态和视图状态
                    trayView->playUndoAnimation(cardView, undoModel->_originalPosition, [this, undoModel]() {
                        // 恢复模型状态：恢复旧的手牌区顶部牌
                        CardModel* oldTrayCard = _gameModel->getCardById(undoModel->_targetCardId);
                        if (oldTrayCard)
                        {
                            _gameModel->_trayTopCard = oldTrayCard;
                            oldTrayCard->_position = undoModel->_targetPosition;
                        }
                        
                        // 恢复主牌区的卡牌：将卡牌重新添加到主牌区
                        CardModel* card = _gameModel->getCardById(undoModel->_cardId);
                        if (card)
                        {
                            card->_position = undoModel->_originalPosition;
                            _gameModel->_playfieldCards.push_back(card);
                            
                            // 重新添加到主牌区视图（卡牌视图已经在原位置了，只需要添加到视图树）
                            CardView* cardView = CardView::create(card);
                            _gameView->getPlayFieldView()->addCardView(cardView);
                        }
                        
                        // 更新手牌区视图
                        updateTrayView();
                    });
                    success = true;
                }
            }
        }
    }
    else if (undoModel->_actionType == UAT_STACK_REPLACE)
    {
        // 需求3：回退功能 - 手牌区翻牌替换的回退
        // 当前手牌区的卡牌（就是之前从备用牌堆替换过来的）需要反着平移回备用牌堆
        
        CardModel* currentTrayCard = _gameModel->_trayTopCard;
        if (currentTrayCard && currentTrayCard->_cardId == undoModel->_cardId)
        {
            // 获取手牌区视图中的卡牌视图
            TrayView* trayView = _gameView->getTrayView();
            if (trayView)
            {
                cocos2d::Node* cardView = trayView->getTopCardView();
                if (cardView)
                {
                    // 需求3：播放反方向平移动画（从手牌区位置回到备用牌堆原位置）
                    // 动画完成后，恢复模型状态和视图状态
                    trayView->playUndoAnimation(cardView, undoModel->_originalPosition, [this, undoModel]() {
                        // 恢复模型状态：恢复旧的手牌区顶部牌
                        CardModel* oldTrayCard = _gameModel->getCardById(undoModel->_targetCardId);
                        if (oldTrayCard)
                        {
                            _gameModel->_trayTopCard = oldTrayCard;
                            oldTrayCard->_position = undoModel->_targetPosition;
                        }
                        
                        // 恢复备用牌堆的卡牌：将卡牌重新添加到备用牌堆视图
                        CardModel* card = _gameModel->getCardById(undoModel->_cardId);
                        if (card)
                        {
                            card->_position = undoModel->_originalPosition;
                            
                            // 重新添加到备用牌堆视图（卡牌视图已经在原位置了，只需要添加到视图树）
                            CardView* cardView = CardView::create(card);
                            _gameView->getStackView()->addCardView(cardView);
                            
                            // 恢复备用牌堆索引：找到被回退的卡牌在备用牌堆中的位置
                            for (size_t i = 0; i < _gameModel->_stackCards.size(); i++)
                            {
                                if (_gameModel->_stackCards[i] && 
                                    _gameModel->_stackCards[i]->_cardId == undoModel->_cardId)
                                {
                                    _gameModel->_currentStackIndex = (int)i;
                                    break;
                                }
                            }
                        }
                        
                        // 更新手牌区视图
                        updateTrayView();
                    });
                    success = true;
                }
            }
        }
    }
    
    delete undoModel;
    return success;
}

void GameController::onPlayFieldCardMatched(int cardId, const cocos2d::Vec2& targetPos)
{
    // 更新手牌区视图
    if (_gameView && _gameModel)
    {
        CardModel* card = _gameModel->getCardById(cardId);
        if (card)
        {
            CardView* cardView = CardView::create(card);
            TrayView* trayView = _gameView->getTrayView();
            if (trayView)
            {
                trayView->playReplaceAnimation(cardView, nullptr);
            }
        }
    }
}

void GameController::onStackCardReplaced(int cardId, const cocos2d::Vec2& targetPos)
{
    // 更新手牌区视图
    if (_gameView && _gameModel)
    {
        CardModel* card = _gameModel->getCardById(cardId);
        if (card)
        {
            CardView* cardView = CardView::create(card);
            TrayView* trayView = _gameView->getTrayView();
            if (trayView)
            {
                trayView->playReplaceAnimation(cardView, nullptr);
            }
        }
    }
}

