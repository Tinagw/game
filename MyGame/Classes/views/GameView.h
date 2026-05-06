/****************************************************************************!
 * @brief 游戏主视图
 *
 * 管理主牌区、底牌区、备用牌堆的显示
 */
#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "CardView.h"
#include <vector>

class GameModel;

class GameView : public cocos2d::Node {
public:
    static GameView* create(GameModel* model);
    
    GameView();
    virtual ~GameView();
    
    //! 初始化视图
    bool initWithModel(GameModel* model);
    
    //! 获取主牌区容器
    cocos2d::Node* getPlayfieldNode() const { return _playfieldNode; }
    
    //! 获取底牌区容器
    cocos2d::Node* getTrayNode() const { return _trayNode; }
    
    //! 获取备用牌堆容器
    cocos2d::Node* getStackNode() const { return _stackNode; }
    
    //! 设置卡牌点击回调
    void setPlayfieldCardClickCallback(const std::function<void(int cardId)>& callback) {
        _playfieldCardClickCallback = callback;
    }
    
    //! 设置回退按钮回调
    void setUndoCallback(const std::function<void()>& callback) {
        _undoCallback = callback;
    }
    
    //! 播放匹配动画
    void playMatchAnimation(int cardId, const std::function<void()>& onComplete);
    
    //! 播放回退动画
    void playUndoAnimation(int cardId, const cocos2d::Vec2& originalPos, const std::function<void()>& onComplete);
    
    //! 刷新视图
    void refreshView();
    
    //! 创建设置按钮
    void createUndoButton();

private:
    GameModel* _model;                          //! 游戏数据模型
    cocos2d::Node* _playfieldNode;              //! 主牌区节点
    cocos2d::Node* _trayNode;                   //! 底牌区节点
    cocos2d::Node* _stackNode;                  //! 备用牌堆节点
    cocos2d::Sprite* _undoButton;               //! 回退按钮
    
    std::function<void(int)> _playfieldCardClickCallback;
    std::function<void()> _undoCallback;
    
    std::map<int, CardView*> _cardViews;         //! 卡牌ID到视图的映射
    
    void createPlayfieldView();
    void createTrayView();
    void createStackView();
};

#endif // __GAME_VIEW_H__