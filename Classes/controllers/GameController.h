#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "managers/UndoManager.h"

/**
 * @brief 游戏控制器类
 * 职责：处理游戏逻辑，连接 Model 和 View
 *
 * 功能：
 * - 处理卡牌点击事件（判断匹配、播放动画）
 * - 处理牌堆点击事件（翻牌到托盘）
 * - 检查游戏胜利条件
 * - 协调数据更新和界面刷新
 * - 管理撤销/重做功能
 */
class GameController
{
public:
    /**
     * @brief 构造函数
     * @param gameView 游戏视图（不拥有所有权）
     */
    GameController(GameView* gameView);

    ~GameController();

    /**
     * @brief 处理卡牌点击事件
     * @param cardId 被点击的卡牌ID
     *
     * 逻辑：
     * 1. 保存当前状态（用于撤销）
     * 2. 检查卡牌是否存在且可点击
     * 3. 检查是否有托盘卡牌
     * 4. 判断能否匹配
     * 5. 如果匹配成功：播放动画、移除卡牌、刷新显示
     * 6. 如果匹配失败：播放错误提示
     */
    void onCardClicked(int cardId);

    /**
     * @brief 处理牌堆点击事件
     *
     * 逻辑：
     * 1. 保存当前状态（用于撤销）
     * 2. 检查牌堆是否还有牌
     * 3. 弹出牌堆顶部卡牌
     * 4. 设置为新的托盘卡牌
     * 5. 刷新显示
     */
    void onStackClicked();

    /**
     * @brief 撤销上一步操作
     */
    void undo();

    /**
     * @brief 重做下一步操作
     */
    void redo();

    /**
     * @brief 检查是否可以撤销
     */
    bool canUndo() const { return _undoManager->canUndo(); }

    /**
     * @brief 检查是否可以重做
     */
    bool canRedo() const { return _undoManager->canRedo(); }

    /**
     * @brief 检查游戏是否胜利
     * @return 如果所有牌面卡牌都被消除，返回true
     */
    bool checkVictory() const;

    /**
     * @brief 显示胜利提示
     */
    void showVictoryMessage();

private:
    /**
     * @brief 播放卡牌匹配成功的动画
     * @param cardId 匹配成功的卡牌ID
     * @param callback 动画结束后的回调函数
     */
    void playMatchAnimation(int cardId, const std::function<void()>& callback);

    /**
     * @brief 播放回退动画（反向平移）
     * @param previousTrayCardId 之前顶部牌的ID
     */
    void playUndoAnimation(int previousTrayCardId);

    /**
     * @brief 播放错误提示动画（摇晃效果）
     * @param cardId 点击的卡牌ID
     */
    void playErrorAnimation(int cardId);

    GameView* _gameView;        // 游戏视图引用（不拥有所有权）
    GameModel* _gameModel;      // 游戏数据模型引用（不拥有所有权）
    UndoManager* _undoManager;  // 撤销管理器（拥有所有权）
};

#endif // __GAME_CONTROLLER_H__
