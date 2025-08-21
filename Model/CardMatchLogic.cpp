#include "CardMatchLogic.h"

// 判断两张卡牌是否匹配
bool CardMatchLogic::isCardsMatch(Card* card1, Card* card2)
{
    if (!card1 || !card2) return false;

    // 获取两张卡牌的点数值
    int point1 = getCardPointValue(card1);
    int point2 = getCardPointValue(card2);

    // 匹配条件：点数相差1
    return abs(point1 - point2) == 1;
}

// 获取卡牌的点数值
int CardMatchLogic::getCardPointValue(Card* card)
{
    // 将卡牌点数枚举转换为对应的数值
    switch (card->getFace())
    {
    case CFT_ACE: return 1;
    case CFT_TWO: return 2;
    case CFT_THREE: return 3;
    case CFT_FOUR: return 4;
    case CFT_FIVE: return 5;
    case CFT_SIX: return 6;
    case CFT_SEVEN: return 7;
    case CFT_EIGHT: return 8;
    case CFT_NINE: return 9;
    case CFT_TEN: return 10;
    case CFT_JACK: return 11;
    case CFT_QUEEN: return 12;
    case CFT_KING: return 13;
    default: return 0;
    }
}