/****************************************************************************!
 * @brief 游戏主控制器实现
 */
#include "controllers/GameController.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "views/GameView.h"
#include "views/CardView.h"
#include "managers/UndoManager.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "utils/CardGameConstants.h"
#include "cocos2d.h"

USING_NS_CC;

GameController::GameController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
    , _undoManager(nullptr)
    , _isAnimating(false) {
}

GameController::~GameController() {
    CC_SAFE_DELETE(_gameModel);
    CC_SAFE_DELETE(_gameView);
    CC_SAFE_DELETE(_undoManager);
}

void GameController::startGame(int levelId) {
    initControllers();
    
    // 加载关卡配置（必须在创建视图之前，因为视图需要使用model中的卡牌数据）
    LevelConfig config = LevelConfigLoader::loadLevelConfig(levelId);
    _gameModel->initWithConfig(config);
    
    // 初始化撤销管理器
    _undoManager->init(_gameModel);
    
    // 创建视图（在模型加载数据之后）
    initViews();
    
    // 设置视图回调
    _gameView->setPlayfieldCardClickCallback([this](int cardId) {
        this->handlePlayfieldCardClick(cardId);
    });
    
    _gameView->setUndoCallback([this]() {
        this->handleUndo();
    });
}

void GameController::initControllers() {
    _gameModel = new GameModel();
    _undoManager = new UndoManager();
}

void GameController::initViews() {
    _gameView = GameView::create(_gameModel);
}

void GameController::handlePlayfieldCardClick(int cardId) {
    if (_isAnimating) return;
    
    CardModel* card = _gameModel->findCardById(cardId);
    if (!card || !card->isOperable()) {
        return;
    }
    
    // 检查是否匹配
    if (_gameModel->isMatchValid(card)) {
        _isAnimating = true;
        
        // 获取底牌区顶部牌ID
        int trayCardId = _gameModel->getTrayTopCard() ? _gameModel->getTrayTopCard()->getId() : INVALID_CARD_ID;
        
        // 记录撤销
        _undoManager->recordReplaceTrayWithPlayfield(cardId, trayCardId);
        
        // 执行匹配
        _gameModel->swapPlayfieldCardWithTray(cardId);
        
        // 播放匹配动画
        _gameView->playMatchAnimation(cardId, [this, cardId]() {
            _isAnimating = false;
            _gameView->refreshView();
            
            // 检查游戏是否结束
            if (_gameModel->isGameOver()) {
                cocos2d::log("Game Over! You win!");
            }
        });
    }
}

void GameController::handleUndo() {
    if (_isAnimating) return;
    
    if (_undoManager->canUndo()) {
        _isAnimating = true;
        
        if (_undoManager->undo()) {
            _gameView->refreshView();
        }
        
        _isAnimating = false;
    }
}