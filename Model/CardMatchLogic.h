#ifndef __CARD_MATCH_LOGIC_H__
#define __CARD_MATCH_LOGIC_H__

#include "../View/Card.h"

class CardMatchLogic
{
public:
    // 检查两张牌是否匹配（点数差1）
    static bool isCardsMatch(Card* card1, Card* card2);

    // 获取卡牌的点数值
    static int getCardPointValue(Card* card);
};

#endif // __CARD_MATCH_LOGIC_H__