#ifndef __CARD_SCENE_H__
#define __CARD_SCENE_H__

#include "cocos2d.h"
#include "../View/Card.h"
#include "../Model/OperationHistory.h"
#include <vector>

// 卡牌游戏场景类
class CardScene : public cocos2d::Scene
{
public:
    // 创建场景静态方法
    static cocos2d::Scene* createScene();

    // 初始化方法
    virtual bool init();

    // Cocos2d-x宏，用于创建对象
    CREATE_FUNC(CardScene);

private:
    // 创建分区背景
    void createAreas(float scaleFactor);

    // 放置卡牌
    void placeCards(float scaleFactor);

    // 主牌区放置卡牌
    void stackMainAreaCards(float scaleFactor);

    // 手牌区放置卡牌
    void spreadHandAreaCards(float scaleFactor);

    // 处理卡牌点击事件
    void onCardClicked(cocos2d::EventCustom* event);

    // 移动卡牌到左边并替换
    void moveCardToLeftAndReplace(Card* card);

    // 移动卡牌到右边并替换
    void moveCardToRightAndReplace(Card* card);

    // 移动主牌区卡牌到手牌区并替换
    void moveMainCardToHandAndReplace(Card* mainCard);

    // 设置所有卡牌的点击状态
    void setAllCardsClickable(bool clickable);

    // 手牌区卡牌
    std::vector<Card*> _leftHandCards;  // 左侧手牌
    Card* _rightHandCard;               // 右侧手牌

    // 主牌区卡牌
    std::vector<Card*> _mainAreaCards;  // 主牌区卡牌

    // 比例因子
    float _scaleFactor;                 // 屏幕缩放因子

    // 手牌区位置信息
    cocos2d::Vec2 _leftHandPos1;        // 左侧手牌位置1
    cocos2d::Vec2 _leftHandPos2;        // 左侧手牌位置2
    cocos2d::Vec2 _rightHandPos;        // 右侧手牌位置

    // 主牌区位置信息
    std::vector<cocos2d::Vec2> _mainAreaPositions;  // 主牌区卡牌位置

    // 撤销最后一次操作
    void undoLastOperation();

    // 撤销左到右操作
    void undoLeftToRight(const OperationRecord& record);

    // 撤销右到左操作
    void undoRightToLeft(const OperationRecord& record);

    // 撤销主牌区到右侧操作
    void undoMainToRight(const OperationRecord& record);

    // 创建回退按钮
    void createUndoButton(float scaleFactor);

    // 回退按钮回调
    void onUndoButtonClicked(cocos2d::Ref* sender);

};

#endif // __CARD_SCENE_H__