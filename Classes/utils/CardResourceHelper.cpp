#include "CardResourceHelper.h"

std::string CardResourceHelper::getCardBackgroundPath()
{
    return "card/res/res/card_general.png";
}

std::string CardResourceHelper::getCardNumberPath(CardFaceType face, CardSuitType suit, bool isBig)
{
    // 构建路径：card/res/res/number/{size}_{color}_{face}.png
    std::string basePath = "card/res/res/number/";

    // 大小前缀
    std::string sizePrefix = isBig ? "big" : "small";

    // 颜色（红色或黑色）
    std::string color = isRedSuit(suit) ? "red" : "black";

    // 点数
    std::string faceStr = faceToString(face);

    return basePath + sizePrefix + "_" + color + "_" + faceStr + ".png";
}

std::string CardResourceHelper::getCardSuitPath(CardSuitType suit)
{
    // 构建路径：card/res/res/suits/{suit}.png
    return "card/res/res/suits/" + suitToString(suit) + ".png";
}

std::string CardResourceHelper::faceToString(CardFaceType face)
{
    switch (face)
    {
        case CFT_ACE:   return "A";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "J";
        case CFT_QUEEN: return "Q";
        case CFT_KING:  return "K";
        default:        return "";
    }
}

std::string CardResourceHelper::suitToString(CardSuitType suit)
{
    switch (suit)
    {
        case CST_CLUBS:    return "club";
        case CST_DIAMONDS: return "diamond";
        case CST_HEARTS:   return "heart";
        case CST_SPADES:   return "spade";
        default:           return "";
    }
}

bool CardResourceHelper::isRedSuit(CardSuitType suit)
{
    // 红桃和方块是红色
    return (suit == CST_HEARTS || suit == CST_DIAMONDS);
}
