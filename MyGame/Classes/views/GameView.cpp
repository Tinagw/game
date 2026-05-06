/****************************************************************************!
 * @brief 游戏主视图实现
 */
#include "views/GameView.h"
#include "views/CardView.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "utils/CardGameConstants.h"
#include "cocos2d.h"

USING_NS_CC;

GameView::GameView()
    : _model(nullptr)
    , _playfieldNode(nullptr)
    , _trayNode(nullptr)
    , _stackNode(nullptr)
    , _undoButton(nullptr) {
}

GameView::~GameView() {
}

GameView* GameView::create(GameModel* model) {
    GameView* node = new GameView();
    if (node && node->initWithModel(model)) {
        node->autorelease();
        return node;
    }
    CC_SAFE_DELETE(node);
    return nullptr;
}

bool GameView::initWithModel(GameModel* model) {
    if (!Node::init()) {
        return false;
    }
    
    _model = model;
    
    // 设置GameView的大小覆盖整个设计分辨率
    setContentSize(Size(DESIGN_WIDTH, DESIGN_HEIGHT));
    
    CCLOG("GameView: ContentSize set to (%.1f, %.1f)", DESIGN_WIDTH, DESIGN_HEIGHT);
    CCLOG("GameView: Model has %d playfield cards, %d tray cards, %d stack cards",
          (int)_model->getPlayfieldCards().size(),
          (int)_model->getTrayCards().size(),
          (int)_model->getStackCards().size());
    
    // 创建主背景层 (绿色)
    auto background = LayerColor::create(Color4B(50, 100, 50, 255), DESIGN_WIDTH, DESIGN_HEIGHT);
    if (background) {
        background->setPosition(Vec2::ZERO);
        addChild(background, -1);
    }
    
    // 创建主牌区背景 (深蓝色区域)
    auto playfieldBg = LayerColor::create(Color4B(30, 60, 100, 255), DESIGN_WIDTH, PLAYFIELD_HEIGHT);
    if (playfieldBg) {
        playfieldBg->setPosition(Vec2(0, STACK_REGION_HEIGHT));
        addChild(playfieldBg, 0);
    }
    
    // 创建备用牌堆背景 (深红色区域)
    auto stackBg = LayerColor::create(Color4B(100, 30, 30, 255), DESIGN_WIDTH, STACK_REGION_HEIGHT);
    if (stackBg) {
        stackBg->setPosition(Vec2::ZERO);
        addChild(stackBg, 0);
    }
    
    // 创建子节点容器
    _playfieldNode = Node::create();
    _playfieldNode->setName("playfield");
    addChild(_playfieldNode, 1);
    
    _trayNode = Node::create();
    _trayNode->setName("tray");
    addChild(_trayNode, 1);
    
    _stackNode = Node::create();
    _stackNode->setName("stack");
    addChild(_stackNode, 1);
    
    // 创建各区域视图
    createPlayfieldView();
    createTrayView();
    createStackView();
    
    // 创建Undo按钮
    createUndoButton();
    
    CCLOG("GameView: initWithModel complete");
    
    return true;
}

void GameView::createPlayfieldView() {
    if (!_model || !_playfieldNode) return;
    
    _cardViews.clear();
    
    const auto& playfieldCards = _model->getPlayfieldCards();
    CCLOG("GameView: Creating %d playfield cards", (int)playfieldCards.size());
    
    for (auto cardModel : playfieldCards) {
        CCLOG("GameView: Creating card %d at position (%.1f, %.1f)", 
              cardModel->getId(), cardModel->getPosition().x, cardModel->getPosition().y);
        CardView* cardView = CardView::create(cardModel);
        if (cardView) {
            Vec2 pos = cardModel->getPosition();
            CCLOG("GameView: CardView created for card %d, setting position to (%.1f, %.1f)", 
                  cardModel->getId(), pos.x, pos.y);
            
            // 设置卡牌位置（使用绝对坐标）
            cardView->setPosition(pos);
            
            // 设置点击回调
            cardView->setClickCallback([this](int cardId) {
                if (_playfieldCardClickCallback) {
                    _playfieldCardClickCallback(cardId);
                }
            });
            
            // 添加到节点
            _playfieldNode->addChild(cardView);
            _cardViews[cardModel->getId()] = cardView;
            
            CCLOG("GameView: Card %d added to playfield", cardModel->getId());
        } else {
            CCLOG("GameView: Failed to create CardView for card %d", cardModel->getId());
        }
    }
    
    CCLOG("GameView: PlayfieldNode children count: %d", _playfieldNode->getChildrenCount());
}

void GameView::createTrayView() {
    if (!_model || !_trayNode) return;
    
    const auto& trayCards = _model->getTrayCards();
    float startX = (DESIGN_WIDTH - trayCards.size() * (CARD_WIDTH + 10)) / 2;
    
    for (size_t i = 0; i < trayCards.size(); ++i) {
        CardModel* cardModel = trayCards[i];
        CardView* cardView = CardView::create(cardModel);
        if (cardView) {
            float x = startX + i * (CARD_WIDTH + 10);
            cardView->setPosition(Vec2(x, 50));
            _trayNode->addChild(cardView);
            _cardViews[cardModel->getId()] = cardView;
        }
    }
}

void GameView::createStackView() {
    if (!_model || !_stackNode) return;
    
    const auto& stackCards = _model->getStackCards();
    float startX = (DESIGN_WIDTH - stackCards.size() * (CARD_WIDTH + 20)) / 2;
    
    for (size_t i = 0; i < stackCards.size(); ++i) {
        CardModel* cardModel = stackCards[i];
        CardView* cardView = CardView::create(cardModel);
        if (cardView) {
            float x = startX + i * (CARD_WIDTH + 20);
            cardView->setPosition(Vec2(x, DESIGN_HEIGHT - STACK_REGION_HEIGHT + 50));
            cardView->setClickCallback([this](int cardId) {
                // 点击备用牌堆，抽取一张到托牌区
                if (_playfieldCardClickCallback) {
                    _playfieldCardClickCallback(cardId);
                }
            });
            _stackNode->addChild(cardView);
            _cardViews[cardModel->getId()] = cardView;
        }
    }
}

void GameView::createUndoButton() {
    _undoButton = Sprite::create("CloseNormal.png");
    if (_undoButton) {
        _undoButton->setName("undoButton");
        _undoButton->setPosition(Vec2(DESIGN_WIDTH - 60, DESIGN_HEIGHT - 60));
        _undoButton->setScale(2.0f);
        addChild(_undoButton);
    }
}

void GameView::playMatchAnimation(int cardId, const std::function<void()>& onComplete) {
    CardView* cardView = _cardViews[cardId];
    if (cardView) {
        auto scaleTo = ScaleTo::create(0.2f, 1.2f);
        auto scaleBack = ScaleTo::create(0.2f, 1.0f);
        auto removeFunc = CallFunc::create([this, cardId, onComplete, cardView]() {
            cardView->removeFromParent();
            _cardViews.erase(cardId);
            if (onComplete) {
                onComplete();
            }
        });
        auto seq = Sequence::create(scaleTo, scaleBack, removeFunc, nullptr);
        cardView->runAction(seq);
    } else {
        if (onComplete) {
            onComplete();
        }
    }
}

void GameView::playUndoAnimation(int cardId, const Vec2& originalPos, const std::function<void()>& onComplete) {
    auto it = _cardViews.find(cardId);
    if (it != _cardViews.end()) {
        CardView* cardView = it->second;
        auto moveTo = MoveTo::create(0.3f, originalPos);
        auto func = CallFunc::create([onComplete]() {
            if (onComplete) {
                onComplete();
            }
        });
        auto seq = Sequence::create(moveTo, func, nullptr);
        cardView->runAction(seq);
    } else {
        if (onComplete) {
            onComplete();
        }
    }
}

void GameView::refreshView() {
    // 移除所有卡牌视图
    _playfieldNode->removeAllChildren();
    _trayNode->removeAllChildren();
    _stackNode->removeAllChildren();
    _cardViews.clear();
    
    // 重新创建视图
    createPlayfieldView();
    createTrayView();
    createStackView();
}