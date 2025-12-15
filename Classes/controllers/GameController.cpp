#include "GameController.h"
#include "views/CardView.h"
#include <algorithm>

USING_NS_CC;

GameController::GameController(GameView* gameView)
    : _gameView(gameView)
    , _gameModel(nullptr)
    , _undoManager(nullptr)
{
    // 获取 GameView 中的 GameModel 引用
    if (_gameView)
    {
        _gameModel = _gameView->getGameModel();
    }

    // 创建撤销管理器
    _undoManager = new UndoManager();

    // 如果没有托盘卡牌且牌堆有牌，自动翻出第一张作为初始托盘卡牌
    if (_gameModel && _gameModel->getCurrentTrayCard() == nullptr && !_gameModel->getStackCards().empty())
    {
        CCLOG("GameController::GameController - Auto-flipping initial tray card");

        // 弹出牌堆顶部卡牌
        CardModel* initialTrayCard = _gameModel->popStackCard();
        if (initialTrayCard)
        {
            initialTrayCard->setFaceUp(true);
            initialTrayCard->setClickable(false);
            initialTrayCard->setPosition(Vec2(GameView::TRAY_X, GameView::TRAY_Y));
            _gameModel->setCurrentTrayCard(initialTrayCard);

            CCLOG("GameController::GameController - Initial tray card set: face=%d, suit=%d",
                static_cast<int>(initialTrayCard->getFace()),
                static_cast<int>(initialTrayCard->getSuit()));
        }
    }

    // 保存初始状态（包含初始托盘卡牌）
    if (_gameModel)
    {
        _undoManager->saveState(_gameModel);
        CCLOG("GameController::GameController - Saved initial state");
    }
}

GameController::~GameController()
{
    // 不拥有 GameView 和 GameModel 的所有权，不需要删除
    // 但需要删除 UndoManager
    if (_undoManager)
    {
        delete _undoManager;
        _undoManager = nullptr;
    }
}

void GameController::onCardClicked(int cardId)
{
    CCLOG("GameController::onCardClicked - Card %d clicked", cardId);

    // 1. 检查卡牌是否存在
    CardModel* clickedCard = _gameModel->findPlayfieldCard(cardId);
    if (!clickedCard)
    {
        CCLOG("GameController::onCardClicked - Card %d not found", cardId);
        return;
    }

    // 2. 检查卡牌是否可点击
    if (!clickedCard->isClickable())
    {
        CCLOG("GameController::onCardClicked - Card %d is not clickable", cardId);
        return;
    }

    // 3. 检查是否有托盘卡牌
    CardModel* trayCard = _gameModel->getCurrentTrayCard();
    if (!trayCard)
    {
        CCLOG("GameController::onCardClicked - No tray card, cannot match");
        // TODO: 可以播放提示动画，提示用户先从牌堆翻牌
        return;
    }

    // 4. 判断能否匹配
    if (!clickedCard->canMatchWith(trayCard))
    {
        CCLOG("GameController::onCardClicked - Card %d cannot match with tray card (face diff != 1)", cardId);
        // 播放错误提示动画
        playErrorAnimation(cardId);
        return;
    }

    // 5. 匹配成功！播放动画并替换
    CCLOG("GameController::onCardClicked - Match success! Card %d -> Tray", cardId);

    // 播放匹配动画：卡牌移到顶部牌位置并替换它
    playMatchAnimation(cardId, [this, cardId, clickedCard]() {
        // 动画结束后，执行替换逻辑

        // 1. 从牌面区移除这张卡牌
        _gameModel->removePlayfieldCard(cardId);

        // 2. 将这张卡牌设置为新的顶部牌（替换旧的顶部牌）
        clickedCard->setPosition(Vec2(GameView::TRAY_X, GameView::TRAY_Y));
        _gameModel->setCurrentTrayCard(clickedCard);

        // 3. 刷新显示
        _gameView->refreshDisplay();

        // 4. 保存操作后的状态（用于撤销）
        _undoManager->saveState(_gameModel);

        // 5. 检查是否胜利
        if (checkVictory())
        {
            showVictoryMessage();
        }
    });
}

void GameController::onStackClicked()
{
    CCLOG("GameController::onStackClicked - Stack clicked");

    // 1. 检查牌堆是否还有牌
    if (_gameModel->getStackCards().empty())
    {
        CCLOG("GameController::onStackClicked - Stack is empty");
        return;
    }

    // 2. 弹出牌堆顶部卡牌（最右边的牌）
    CardModel* newTrayCard = _gameModel->popStackCard();
    if (!newTrayCard)
    {
        CCLOG("GameController::onStackClicked - Failed to pop stack card");
        return;
    }

    // 3. 设置卡牌属性
    newTrayCard->setFaceUp(true);       // 翻开正面
    newTrayCard->setClickable(false);   // 顶部牌不可点击

    // 4. 将这张卡牌设置为新的顶部牌（替换旧的顶部牌）
    // 注意：这里旧的顶部牌会被替换，不需要保存
    newTrayCard->setPosition(Vec2(GameView::TRAY_X, GameView::TRAY_Y));
    _gameModel->setCurrentTrayCard(newTrayCard);

    // 5. 刷新显示（会自动播放移动动画）
    _gameView->refreshDisplay();

    // 6. 保存操作后的状态（用于撤销）
    _undoManager->saveState(_gameModel);

    CCLOG("GameController::onStackClicked - New tray card: face=%d, suit=%d",
        static_cast<int>(newTrayCard->getFace()),
        static_cast<int>(newTrayCard->getSuit()));
}

void GameController::undo()
{
    CCLOG("GameController::undo - Attempting to undo");

    if (!_undoManager->canUndo())
    {
        CCLOG("GameController::undo - Cannot undo");
        return;
    }

    // 记录撤销前的状态
    int previousTrayCardId = -1;
    if (_gameModel->getCurrentTrayCard())
    {
        previousTrayCardId = _gameModel->getCurrentTrayCard()->getId();
    }

    // 执行撤销
    if (_undoManager->undo(_gameModel))
    {
        // 撤销成功，先刷新显示
        _gameView->refreshDisplay();

        // 播放反向动画
        playUndoAnimation(previousTrayCardId);

        CCLOG("GameController::undo - Undo successful");
    }
    else
    {
        CCLOG("GameController::undo - Undo failed");
    }
}

void GameController::playUndoAnimation(int previousTrayCardId)
{
    if (previousTrayCardId == -1)
    {
        return;
    }

    // 情况1：之前的顶部牌回到了牌面区
    CardModel* cardInPlayfield = _gameModel->findPlayfieldCard(previousTrayCardId);
    if (cardInPlayfield)
    {
        auto& cardViews = _gameView->_cardViews;
        auto it = cardViews.find(previousTrayCardId);
        if (it != cardViews.end())
        {
            CardView* cardView = it->second;
            Vec2 targetPos = cardInPlayfield->getPosition();

            // 先将CardView移到顶部牌位置
            cardView->setPosition(GameView::TRAY_X, GameView::TRAY_Y);

            // 播放从顶部牌移回牌面的动画
            auto moveAction = MoveTo::create(GameConstants::MOVE_DURATION, targetPos);
            auto easeAction = EaseOut::create(moveAction, 2.0f);
            cardView->runAction(easeAction);

            CCLOG("GameController::playUndoAnimation - Card %d moves back to playfield", previousTrayCardId);
        }
        return;
    }

    // 情况2：之前的顶部牌回到了备用牌堆
    const std::vector<CardModel*>& stackCards = _gameModel->getStackCards();
    for (size_t i = 0; i < stackCards.size(); i++)
    {
        if (stackCards[i]->getId() == previousTrayCardId)
        {
            auto& stackCardViews = _gameView->_stackCardViews;
            auto it = stackCardViews.find(previousTrayCardId);
            if (it != stackCardViews.end())
            {
                CardView* cardView = it->second;

                // 计算备用牌堆中的位置
                float xPos = GameView::STACK_START_X + i * GameView::STACK_OFFSET_X;
                float yPos = GameView::STACK_START_Y;
                Vec2 targetPos(xPos, yPos);

                // 先将CardView移到顶部牌位置
                cardView->setPosition(GameView::TRAY_X, GameView::TRAY_Y);

                // 播放从顶部牌移回备用牌堆的动画
                auto moveAction = MoveTo::create(GameConstants::MOVE_DURATION, targetPos);
                auto easeAction = EaseOut::create(moveAction, 2.0f);
                cardView->runAction(easeAction);

                CCLOG("GameController::playUndoAnimation - Card %d moves back to stack", previousTrayCardId);
            }
            return;
        }
    }
}

void GameController::redo()
{
    CCLOG("GameController::redo - Attempting to redo");

    if (!_undoManager->canRedo())
    {
        CCLOG("GameController::redo - Cannot redo");
        return;
    }

    // 记录重做前牌面区的卡牌ID（用于检测哪张卡牌会移到托盘）
    std::vector<int> previousPlayfieldIds;
    for (const CardModel* card : _gameModel->getPlayfieldCards())
    {
        previousPlayfieldIds.push_back(card->getId());
    }

    // 执行重做
    if (_undoManager->redo(_gameModel))
    {
        // 重做成功，刷新显示
        _gameView->refreshDisplay();

        // 检查哪张卡牌从牌面移到了托盘
        CardModel* currentTrayCard = _gameModel->getCurrentTrayCard();
        if (currentTrayCard)
        {
            int trayCardId = currentTrayCard->getId();

            // 检查这张卡牌是否之前在牌面区
            bool wasInPlayfield = std::find(previousPlayfieldIds.begin(), previousPlayfieldIds.end(), trayCardId) != previousPlayfieldIds.end();

            if (wasInPlayfield && _gameView->_trayCardView)
            {
                // 这张卡牌从牌面移到了托盘，播放正向动画
                // 简化处理：从主牌区中心位置移到托盘
                // 主牌区中心：X=540 (1080/2), Y=1330 (580+1500/2)
                Vec2 startPos(540.0f, 1200.0f);  // 主牌区中部偏下位置
                Vec2 targetPos(GameView::TRAY_X, GameView::TRAY_Y);

                // 先将托盘CardView移到起始位置
                _gameView->_trayCardView->setPosition(startPos);

                // 播放移动到托盘的动画
                auto moveAction = MoveTo::create(0.3f, targetPos);
                auto easeAction = EaseOut::create(moveAction, 2.0f);
                _gameView->_trayCardView->runAction(easeAction);

                CCLOG("GameController::redo - Playing forward animation for card %d", trayCardId);
            }
        }

        CCLOG("GameController::redo - Redo successful");
    }
    else
    {
        CCLOG("GameController::redo - Redo failed");
    }
}

bool GameController::checkVictory() const
{
    // 如果牌面区的卡牌全部被消除，则胜利
    return _gameModel->getPlayfieldCards().empty();
}

void GameController::showVictoryMessage()
{
    CCLOG("=== VICTORY! ===");

    // 创建胜利提示标签
    auto label = Label::createWithSystemFont(
        "Victory!",
        "Arial",
        72
    );

    label->setPosition(Vec2(540, 1040));  // 屏幕中央
    label->setTextColor(Color4B::YELLOW);

    _gameView->addChild(label, 100);  // z-order最高，显示在最上层

    // 添加缩放动画
    auto scaleUp = ScaleTo::create(0.3f, 1.5f);
    auto scaleDown = ScaleTo::create(0.3f, 1.0f);
    auto sequence = Sequence::create(scaleUp, scaleDown, nullptr);
    auto repeat = RepeatForever::create(sequence);

    label->runAction(repeat);
}

void GameController::playMatchAnimation(int cardId, const std::function<void()>& callback)
{
    // 找到对应的 CardView
    auto& cardViews = _gameView->_cardViews;  // 需要访问 GameView 的 _cardViews
    auto it = cardViews.find(cardId);
    if (it == cardViews.end())
    {
        CCLOG("GameController::playMatchAnimation - CardView %d not found", cardId);
        if (callback) callback();
        return;
    }

    CardView* cardView = it->second;

    // 创建移动到顶部牌位置的动画（简单的 MoveTo，符合需求）
    Vec2 targetPos(GameView::TRAY_X, GameView::TRAY_Y);
    auto moveAction = MoveTo::create(GameConstants::MOVE_DURATION, targetPos);
    auto easeAction = EaseOut::create(moveAction, 2.0f);

    // 动画结束后执行回调
    auto callbackAction = CallFunc::create(callback);

    // 组合动作序列：移动 -> 回调
    auto sequence = Sequence::create(easeAction, callbackAction, nullptr);

    cardView->runAction(sequence);
}

void GameController::playErrorAnimation(int cardId)
{
    // 找到对应的 CardView
    auto& cardViews = _gameView->_cardViews;
    auto it = cardViews.find(cardId);
    if (it == cardViews.end())
    {
        CCLOG("GameController::playErrorAnimation - CardView %d not found", cardId);
        return;
    }

    CardView* cardView = it->second;

    // 创建摇晃动画
    auto rotateRight = RotateTo::create(0.1f, 10.0f);   // 向右旋转10度
    auto rotateLeft = RotateTo::create(0.1f, -10.0f);   // 向左旋转-10度
    auto rotateBack = RotateTo::create(0.1f, 0.0f);     // 回到0度

    auto sequence = Sequence::create(rotateRight, rotateLeft, rotateRight, rotateLeft, rotateBack, nullptr);

    cardView->runAction(sequence);
}
