#include "GameModelGenerator.h"

USING_NS_CC;

void GameModelGenerator::generateFromLevelConfig(const LevelConfig* levelConfig, GameModel* gameModel)
{
    if (!levelConfig || !gameModel)
    {
        CCLOG("GameModelGenerator::generateFromLevelConfig - Invalid parameters");
        return;
    }

    // 1. 清空旧数据
    gameModel->clear();

    // 2. 将关卡配置数据转换为GameModel运行时数据
    const std::vector<CardConfigData>& playfieldCards = levelConfig->getPlayfieldCards();
    int cardIdCounter = 1;  // 卡牌ID计数器，从1开始

    // 转换牌面区卡牌
    for (const CardConfigData& cardData : playfieldCards)
    {
        CardModel* card = new CardModel(
            cardIdCounter++,        // 自动生成ID
            cardData.face,
            cardData.suit,
            cardData.position       // 使用position（Vec2类型）
        );
        card->setFaceUp(true);      // 牌面卡牌默认正面朝上
        card->setClickable(true);   // 默认可点击
        gameModel->addPlayfieldCard(card);
    }

    // 转换牌堆区卡牌
    const std::vector<CardConfigData>& stackCards = levelConfig->getStackCards();
    for (const CardConfigData& cardData : stackCards)
    {
        CardModel* card = new CardModel(
            cardIdCounter++,        // 继续自动生成ID
            cardData.face,
            cardData.suit,
            Vec2(0, 0)              // 牌堆位置（将由GameView设置实际位置）
        );
        card->setFaceUp(false);     // 牌堆卡牌背面朝上
        card->setClickable(false);  // 不可直接点击
        gameModel->addStackCard(card);
    }

    CCLOG("GameModelGenerator::generateFromLevelConfig - Generated %zu playfield cards, %zu stack cards",
        playfieldCards.size(), stackCards.size());
}
