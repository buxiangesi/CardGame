#include "CardView.h"
#include "utils/CardResourceHelper.h"

USING_NS_CC;

CardView::CardView()
    : _backgroundSprite(nullptr)
    , _smallNumberSprite(nullptr)
    , _suitSprite(nullptr)
    , _numberSprite(nullptr)
    , _cardModel(nullptr)
{
}

CardView::~CardView()
{
    // Sprite会被Cocos2d自动释放（因为addChild后由父节点管理）
    // 这里不拥有CardModel的所有权，所以不delete
}

CardView* CardView::create(const CardModel* cardModel)
{
    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->init(cardModel))
    {
        ret->autorelease();
        return ret;
    }
    else
    {
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
}

bool CardView::init(const CardModel* cardModel)
{
    if (!Node::init())
    {
        return false;
    }

    // 保存卡牌数据引用
    _cardModel = cardModel;

    // 1. 创建底图精灵（作为基准大小）
    std::string bgPath = CardResourceHelper::getCardBackgroundPath();
    _backgroundSprite = Sprite::create(bgPath);
    if (!_backgroundSprite)
    {
        CCLOG("CardView::init - Failed to load background: %s", bgPath.c_str());
        return false;
    }
    this->addChild(_backgroundSprite);

    // 设置当前节点的内容大小为底图大小
    this->setContentSize(_backgroundSprite->getContentSize());

    // 底图居中显示
    _backgroundSprite->setPosition(this->getContentSize().width / 2,
                                   this->getContentSize().height / 2);

    // 2. 创建小数字精灵（左上角）
    std::string smallNumberPath = CardResourceHelper::getCardNumberPath(
        cardModel->getFace(),
        cardModel->getSuit(),
        false  // 使用小号
    );
    _smallNumberSprite = Sprite::create(smallNumberPath);
    if (!_smallNumberSprite)
    {
        CCLOG("CardView::init - Failed to load small number: %s", smallNumberPath.c_str());
        return false;
    }
    this->addChild(_smallNumberSprite);

    // 小数字显示在左上角
    _smallNumberSprite->setPosition(this->getContentSize().width * 0.2f,
                                    this->getContentSize().height * 0.8f);

    // 3. 创建花色精灵（右上角）
    std::string suitPath = CardResourceHelper::getCardSuitPath(cardModel->getSuit());
    _suitSprite = Sprite::create(suitPath);
    if (!_suitSprite)
    {
        CCLOG("CardView::init - Failed to load suit: %s", suitPath.c_str());
        return false;
    }
    this->addChild(_suitSprite);

    // 花色显示在右上角
    _suitSprite->setPosition(this->getContentSize().width * 0.8f,
                             this->getContentSize().height * 0.8f);

    // 4. 创建大数字精灵（中间）
    std::string numberPath = CardResourceHelper::getCardNumberPath(
        cardModel->getFace(),
        cardModel->getSuit(),
        true  // 使用大号
    );
    _numberSprite = Sprite::create(numberPath);
    if (!_numberSprite)
    {
        CCLOG("CardView::init - Failed to load number: %s", numberPath.c_str());
        return false;
    }
    this->addChild(_numberSprite);

    // 大数字居中显示
    _numberSprite->setPosition(this->getContentSize().width / 2,
                               this->getContentSize().height / 2);

    // 设置整个CardView的位置为卡牌模型中的位置
    this->setPosition(cardModel->getPosition());

    return true;
}

void CardView::updateCard(const CardModel* cardModel)
{
    // 更新卡牌数据引用
    _cardModel = cardModel;

    // 重新加载小数字图片
    std::string smallNumberPath = CardResourceHelper::getCardNumberPath(
        cardModel->getFace(),
        cardModel->getSuit(),
        false
    );

    Texture2D* smallNumberTexture = Director::getInstance()->getTextureCache()->addImage(smallNumberPath);
    if (smallNumberTexture)
    {
        _smallNumberSprite->setTexture(smallNumberTexture);
    }

    // 重新加载花色图片
    std::string suitPath = CardResourceHelper::getCardSuitPath(cardModel->getSuit());

    Texture2D* suitTexture = Director::getInstance()->getTextureCache()->addImage(suitPath);
    if (suitTexture)
    {
        _suitSprite->setTexture(suitTexture);
    }

    // 重新加载大数字图片
    std::string numberPath = CardResourceHelper::getCardNumberPath(
        cardModel->getFace(),
        cardModel->getSuit(),
        true
    );

    Texture2D* numberTexture = Director::getInstance()->getTextureCache()->addImage(numberPath);
    if (numberTexture)
    {
        _numberSprite->setTexture(numberTexture);
    }

    // 更新位置
    this->setPosition(cardModel->getPosition());
}

void CardView::moveToPosition(const cocos2d::Vec2& targetPos, float duration)
{
    // 创建移动动作
    auto moveAction = MoveTo::create(duration, targetPos);

    // 添加缓动效果，让移动更平滑
    auto easeAction = EaseOut::create(moveAction, 2.0f);

    // 执行动作
    this->runAction(easeAction);

    // 同时更新模型中的位置（如果需要的话）
    // 注意：这里不直接修改_cardModel，因为CardView不拥有数据
    // 位置的最终更新应该由Controller层完成
}
