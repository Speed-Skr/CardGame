// Card.h
#ifndef __CARD_H__
#define __CARD_H__

#include "cocos2d.h"

// 花色类型枚举
enum CardSuitType
{
    CST_NONE = -1,      // 无花色
    CST_CLUBS,          // 梅花
    CST_DIAMONDS,       // 方块
    CST_HEARTS,         // 红桃
    CST_SPADES,         // 黑桃
    CST_NUM_CARD_SUIT_TYPES // 花色类型数量
};

// 正面类型枚举（卡牌点数）
enum CardFaceType
{
    CFT_NONE = -1,      // 无点数
    CFT_ACE,            // A
    CFT_TWO,            // 2
    CFT_THREE,          // 3
    CFT_FOUR,           // 4
    CFT_FIVE,           // 5
    CFT_SIX,            // 6
    CFT_SEVEN,          // 7
    CFT_EIGHT,          // 8
    CFT_NINE,           // 9
    CFT_TEN,            // 10
    CFT_JACK,           // J
    CFT_QUEEN,          // Q
    CFT_KING,           // K
    CFT_NUM_CARD_FACE_TYPES // 点数类型数量
};


class Card : public cocos2d::Node
{
public:
    // 静态创建方法
    static Card* create(float scaleFactor, CardSuitType suit, CardFaceType face);

    // 初始化方法
    virtual bool init(float scaleFactor, CardSuitType suit, CardFaceType face);

    // 设置卡牌是否可点击
    void setClickable(bool clickable);

    // 获取卡牌信息
    CardSuitType getSuit() const { return _suit; }  // 获取花色
    CardFaceType getFace() const { return _face; }  // 获取点数

    // 移动卡牌到指定位置
    void moveToPosition(const cocos2d::Vec2& position, float duration, std::function<void()> callback = nullptr);

    // 创建一张新的随机卡牌
    static Card* createRandomCard(float scaleFactor);

private:
    CardSuitType _suit;     // 卡牌花色
    CardFaceType _face;     // 卡牌点数
    bool _isClickable;      // 卡牌是否可点击

    // 触摸事件处理
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);    // 触摸开始
    void onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);    // 触摸结束

    // 获取数字对应的颜色字符串
    std::string getCardColorString() const;

    // 获取数字对应的文件名
    std::string getFaceFileName(bool isBig) const;

    // 获取花色对应的文件名
    std::string getSuitFileName() const;
};

#endif // __CARD_H__