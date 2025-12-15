#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/CardView.h"
#include <map>

// 前置声明
class GameController;

/**
 * @brief 游戏主场景视图类
 * 职责：
 * - 显示游戏界面（牌面区、托盘区、牌堆区）
 * - 管理所有CardView的创建和显示
 * - 处理用户触摸事件
 */
class GameView : public cocos2d::Layer
{
    // 声明 GameController 为友元类，允许其访问私有成员
    friend class GameController;

public:
    /**
     * @brief 创建游戏视图并加载指定关卡
     * @param levelPath 关卡配置文件路径（如 "levels/level1.json"）
     * @return 游戏视图实例
     */
    static GameView* createWithLevel(const std::string& levelPath);

    /**
     * @brief 初始化游戏视图
     */
    virtual bool init() override;

    /**
     * @brief 加载关卡数据
     * @param levelPath 关卡配置文件路径
     * @return 是否加载成功
     */
    bool loadLevel(const std::string& levelPath);

    /**
     * @brief 刷新所有卡牌的显示
     * 根据GameModel中的数据重新创建/更新所有CardView
     */
    void refreshDisplay();

    /**
     * @brief 设置游戏控制器
     * @param controller 游戏控制器指针（不拥有所有权）
     */
    void setGameController(GameController* controller) { _gameController = controller; }

    /**
     * @brief 卡牌点击回调
     * @param cardId 被点击的卡牌ID
     */
    void onCardClicked(int cardId);

    /**
     * @brief 备用牌堆中某张牌点击回调
     * @param cardId 被点击的备用牌ID
     */
    void onStackCardClicked(int cardId);

    /**
     * @brief 回退文字点击回调
     */
    void onUndoButtonClicked();

    /**
     * @brief 获取游戏数据模型
     */
    GameModel* getGameModel() const { return _gameModel; }

    // 游戏区域位置常量（公开访问）
    static const float PLAYFIELD_START_X;  // 牌面区起始X坐标
    static const float PLAYFIELD_START_Y;  // 牌面区起始Y坐标

    // 手牌区（底部区域 1080x580）
    static const float HAND_AREA_Y;        // 手牌区起始Y坐标（底部）
    static const float STACK_START_X;      // 备用牌堆起始X坐标（左侧）
    static const float STACK_START_Y;      // 备用牌堆起始Y坐标
    static const float STACK_OFFSET_X;     // 备用牌堆卡牌X偏移（叠放效果）
    static const float TRAY_X;             // 顶部牌X坐标（中央）
    static const float TRAY_Y;             // 顶部牌Y坐标
    static const float UNDO_BUTTON_X;      // 回退文字X坐标（右侧）
    static const float UNDO_BUTTON_Y;      // 回退文字Y坐标

    CREATE_FUNC(GameView);

private:
    GameView();
    virtual ~GameView();

    /**
     * @brief 设置触摸事件监听
     */
    void setupTouchListener();

    /**
     * @brief 设置键盘事件监听（用于撤销/重做）
     */
    void setupKeyboardListener();

    /**
     * @brief 创建背景
     */
    void createBackground();

    /**
     * @brief 创建回退文字标签
     */
    void createUndoButton();

    /**
     * @brief 创建一个CardView并添加到场景
     * @param cardModel 卡牌数据模型
     * @return 创建的CardView
     */
    CardView* createCardView(const CardModel* cardModel);

    /**
     * @brief 清除所有CardView
     */
    void clearAllCardViews();

    GameModel* _gameModel;  // 游戏数据模型（拥有所有权）

    // 游戏控制器引用（不拥有所有权）
    GameController* _gameController;

    // 卡牌视图映射表：cardId -> CardView
    std::map<int, CardView*> _cardViews;

    // 托盘区（顶部牌）卡牌视图
    CardView* _trayCardView;

    // 备用牌堆卡牌视图映射表：cardId -> CardView
    std::map<int, CardView*> _stackCardViews;

    // 回退文字标签
    cocos2d::Label* _undoLabel;
};

#endif // __GAME_VIEW_H__
