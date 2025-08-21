#include "CardScene.h"
#include "UI/UIButton.h"
#include "cocos2d.h"
#include "../Model/CardMatchLogic.h"
#include <vector>
#include <string>
#include <random>
#include <ctime>

USING_NS_CC;

Scene* CardScene::createScene()
{
    return CardScene::create();
}

bool CardScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 计算屏幕比例因子
    _scaleFactor = visibleSize.height / 2080.0f;

    // 创建分区背景
    createAreas(_scaleFactor);

    // 放置卡牌
    placeCards(_scaleFactor);

    // 创建回退按钮
    createUndoButton(_scaleFactor);

    // 注册卡牌点击事件监听器
    auto listener = EventListenerCustom::create("card_clicked", CC_CALLBACK_1(CardScene::onCardClicked, this));
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}
void CardScene::createUndoButton(float scaleFactor)
{
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 创建回退按钮（放在手牌区右上方）
    auto undoButton = ui::Button::create();
    undoButton->setTitleText("Undo");
    undoButton->setTitleFontSize(30 * scaleFactor);
    undoButton->setPosition(Vec2(
        origin.x + visibleSize.width - 100 * scaleFactor,
        origin.y + 580 * scaleFactor - 50 * scaleFactor
    ));
    undoButton->addClickEventListener(CC_CALLBACK_1(CardScene::onUndoButtonClicked, this));
    this->addChild(undoButton, 10);
}
void CardScene::onUndoButtonClicked(cocos2d::Ref* sender)
{
    undoLastOperation();
}


void CardScene::createAreas(float scaleFactor)
{
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 创建主牌区背景 (1080x1500，棕色)
    auto mainArea = LayerColor::create(Color4B(139, 69, 19, 255)); // 棕色
    mainArea->setContentSize(Size(1080, 1500 * scaleFactor));
    mainArea->setPosition(Vec2(origin.x, origin.y + 580 * scaleFactor)); // 放置在顶部
    this->addChild(mainArea, 0);

    // 创建手牌区背景 (1080x580，紫色)
    auto handArea = LayerColor::create(Color4B(128, 0, 128, 255)); // 紫色
    handArea->setContentSize(Size(1080, 580 * scaleFactor));
    handArea->setPosition(Vec2(origin.x, origin.y)); // 放置在底部
    this->addChild(handArea, 0);
}

void CardScene::placeCards(float scaleFactor)
{
    // 初始化随机数生成器
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 在主牌区放置6张随机牌
    stackMainAreaCards(scaleFactor);

    // 在手牌区放置3张随机牌
    spreadHandAreaCards(scaleFactor);
}

void CardScene::stackMainAreaCards(float scaleFactor)
{
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 计算卡牌缩放比例
    float cardScale = scaleFactor * 0.9f;
    float cardHeight = 282 * cardScale;

    // 主牌区中心位置
    float mainAreaCenterY = origin.y + 580 * scaleFactor + (1500 * scaleFactor) / 2;

    // 左右两组牌之间的距离
    float groupSpacing = 400 * scaleFactor;

    // 左侧牌组起始位置（竖着放置）
    float leftGroupCenterX = origin.x + 1080 / 2 - groupSpacing / 2;

    // 右侧牌组起始位置（竖着放置）
    float rightGroupCenterX = origin.x + 1080 / 2 + groupSpacing / 2;

    // 计算卡牌之间的垂直间距
    float verticalSpacing = 50 * scaleFactor;

    // 计算左侧牌组的起始Y位置（使三张牌在垂直方向上居中）
    float leftGroupStartY = mainAreaCenterY + (cardHeight + verticalSpacing);

    // 清空主牌区卡牌向量和位置向量
    _mainAreaCards.clear();
    _mainAreaPositions.clear();

    // 创建左侧3张牌并竖着放置（使用随机花色和数字）
    for (int i = 0; i < 3; ++i)
    {
        auto card = Card::createRandomCard(scaleFactor);
        if (card)
        {
            // 每张牌在垂直方向上等距排列
            float y = leftGroupStartY - i * (cardHeight + verticalSpacing);
            Vec2 position = Vec2(leftGroupCenterX, y);

            card->setPosition(position);
            card->setClickable(true); // 启用主牌区卡牌的点击

            // 设置层级，确保牌组顺序正确
            this->addChild(card, 10 - i);

            // 添加到主牌区卡牌向量和位置向量
            _mainAreaCards.push_back(card);
            _mainAreaPositions.push_back(position);
        }
    }

    // 计算右侧牌组的起始Y位置（使三张牌在垂直方向上居中）
    float rightGroupStartY = mainAreaCenterY + (cardHeight + verticalSpacing);

    // 创建右侧3张牌并竖着放置（使用随机花色和数字）
    for (int i = 0; i < 3; ++i)
    {
        auto card = Card::createRandomCard(scaleFactor);
        if (card)
        {
            // 每张牌在垂直方向上等距排列
            float y = rightGroupStartY - i * (cardHeight + verticalSpacing);
            Vec2 position = Vec2(rightGroupCenterX, y);

            card->setPosition(position);
            card->setClickable(true); // 启用主牌区卡牌的点击

            // 设置层级，确保牌组顺序正确
            this->addChild(card, 10 - i);

            // 添加到主牌区卡牌向量和位置向量
            _mainAreaCards.push_back(card);
            _mainAreaPositions.push_back(position);
        }
    }
}

void CardScene::spreadHandAreaCards(float scaleFactor)
{
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 计算卡牌缩放比例
    float cardScale = scaleFactor * 0.9f;
    float cardWidth = 182 * cardScale;
    float cardHeight = 282 * cardScale;

    // 手牌区中心位置
    float handAreaCenterY = origin.y + (580 * scaleFactor) / 2;

    // 左右两组牌之间的距离 - 增加间距
    float groupSpacing = 500 * scaleFactor;

    // 左侧两张牌的中心位置
    float leftGroupCenterX = origin.x + 1080 / 2 - groupSpacing / 2;

    // 右侧单张牌的中心位置
    float rightGroupCenterX = origin.x + 1080 / 2 + groupSpacing / 2;

    // 计算左侧两张牌的水平间距
    float horizontalSpacing = 30 * scaleFactor;

    // 存储手牌区位置信息
    float totalWidth = 2 * cardWidth + horizontalSpacing;
    float startX = leftGroupCenterX - totalWidth / 2 + cardWidth / 2;

    _leftHandPos1 = Vec2(startX, handAreaCenterY + 60 * scaleFactor);
    _leftHandPos2 = Vec2(startX + cardWidth + horizontalSpacing, handAreaCenterY + 60 * scaleFactor);
    _rightHandPos = Vec2(rightGroupCenterX, handAreaCenterY + 60 * scaleFactor);

    // 清空手牌向量
    _leftHandCards.clear();
    _rightHandCard = nullptr;

    // 创建左侧两张牌并平放不重叠（使用随机花色和数字）
    for (int i = 0; i < 2; ++i)
    {
        auto card = Card::createRandomCard(scaleFactor);
        if (card)
        {
            // 设置位置
            card->setPosition(i == 0 ? _leftHandPos1 : _leftHandPos2);

            // 启用点击
            card->setClickable(true);

            // 添加到场景和向量中
            this->addChild(card, 5);
            _leftHandCards.push_back(card);
        }
    }

    // 创建右侧单张牌（使用随机花色和数字）
    _rightHandCard = Card::createRandomCard(scaleFactor);
    if (_rightHandCard)
    {
        _rightHandCard->setPosition(_rightHandPos);

        
        _rightHandCard->setClickable(false);  

        this->addChild(_rightHandCard, 5);
    }
}

void CardScene::onCardClicked(cocos2d::EventCustom* event)
{
    Card* clickedCard = static_cast<Card*>(event->getUserData());

    // 检查点击的卡牌是否是左侧手牌
    auto it = std::find(_leftHandCards.begin(), _leftHandCards.end(), clickedCard);
    if (it != _leftHandCards.end())
    {
        moveCardToRightAndReplace(clickedCard);
    }
    // 检查点击的卡牌是否是右侧手牌
    else if (clickedCard == _rightHandCard)
    {
        //moveCardToLeftAndReplace(clickedCard);
        return;
    }
    // 检查点击的卡牌是否是主牌区卡牌
    else
    {
        auto mainIt = std::find(_mainAreaCards.begin(), _mainAreaCards.end(), clickedCard);
        if (mainIt != _mainAreaCards.end())
        {
            // 检查是否与手牌区顶部牌匹配
            if (_rightHandCard && CardMatchLogic::isCardsMatch(clickedCard, _rightHandCard))
            {
                moveMainCardToHandAndReplace(clickedCard);
            }
            else
            {
                // 不匹配时的反馈（例如闪烁提示）
                auto blink = Blink::create(0.5f, 2);
                clickedCard->runAction(blink);

                // 恢复点击状态
                clickedCard->setClickable(true);
            }
        }
    }
}

void CardScene::moveCardToRightAndReplace(Card* card)
{
    // 禁用所有卡牌的点击，防止多次点击
    setAllCardsClickable(false);

    // 找到卡牌在左侧的位置索引
    int positionIndex = -1;
    Vec2 originalPosition;
    for (int i = 0; i < _leftHandCards.size(); i++)
    {
        if (_leftHandCards[i] == card)
        {
            positionIndex = i;
            originalPosition = card->getPosition();
            break;
        }
    }

    if (positionIndex == -1)
    {
        setAllCardsClickable(true);
        return;
    }

    // 记录被替换的右侧卡牌
    Card* replacedCard = _rightHandCard;

    // 添加操作记录
    OperationHistory::getInstance()->addRecord(
        OperationType::LEFT_TO_RIGHT,
        card,
        originalPosition,
        replacedCard, 
        positionIndex
    );

    // 移动卡牌到右侧位置
    card->moveToPosition(_rightHandPos, 0.5f, [this, card, positionIndex, originalPosition, replacedCard]() {
        // 移动完成后

        // 移除原来的右侧卡牌
        if (replacedCard)
        {
            this->removeChild(replacedCard);
        }

        // 设置移动的卡牌为新的右侧卡牌
        _rightHandCard = card;
        _rightHandCard->setClickable(false);

        // 从左侧卡牌列表中移除
        for (int i = 0; i < _leftHandCards.size(); i++)
        {
            if (_leftHandCards[i] == card)
            {
                _leftHandCards.erase(_leftHandCards.begin() + i);
                break;
            }
        }

        // 在左侧原位置创建一张新的卡牌
        Card* newCard = Card::createRandomCard(_scaleFactor);
        if (newCard)
        {
            newCard->setPosition(originalPosition);
            newCard->setClickable(true);
            this->addChild(newCard, 5);
            _leftHandCards.insert(_leftHandCards.begin() + positionIndex, newCard);
        }

        // 启用所有卡牌的点击
        setAllCardsClickable(true);
        });
}

void CardScene::moveMainCardToHandAndReplace(Card* mainCard)
{
    // 禁用所有卡牌的点击，防止多次点击
    setAllCardsClickable(false);

    // 找到主牌区卡牌的位置索引
    int mainCardIndex = -1;
    Vec2 originalPosition;
    for (int i = 0; i < _mainAreaCards.size(); i++)
    {
        if (_mainAreaCards[i] == mainCard)
        {
            mainCardIndex = i;
            originalPosition = mainCard->getPosition();
            break;
        }
    }

    if (mainCardIndex == -1)
    {
        setAllCardsClickable(true);
        return;
    }

    // 记录被替换的右侧卡牌
    Card* replacedCard = _rightHandCard;

    // 添加操作记录
    OperationHistory::getInstance()->addRecord(
        OperationType::MAIN_TO_RIGHT,
        mainCard,
        originalPosition,
        replacedCard,
        mainCardIndex
    );

    // 移动主牌区卡牌到手牌区右侧位置
    mainCard->moveToPosition(_rightHandPos, 0.5f, [this, mainCard, mainCardIndex, originalPosition, replacedCard]() {
        // 移动完成后

        // 移除原来的右侧卡牌
        if (replacedCard)
        {
            this->removeChild(replacedCard);
        }

        // 设置移动的卡牌为新的右侧卡牌
        _rightHandCard = mainCard;
        _rightHandCard->setClickable(false);

        // 从主牌区卡牌列表中移除
        _mainAreaCards.erase(_mainAreaCards.begin() + mainCardIndex);
        _mainAreaPositions.erase(_mainAreaPositions.begin() + mainCardIndex);

        // 在主牌区原位置创建一张新的卡牌
        Card* newMainCard = Card::createRandomCard(_scaleFactor);
        if (newMainCard)
        {
            newMainCard->setPosition(originalPosition);
            newMainCard->setClickable(true);
            this->addChild(newMainCard, 10 - (mainCardIndex % 3)); // 设置适当的层级

            // 更新主牌区卡牌和位置向量
            _mainAreaCards.insert(_mainAreaCards.begin() + mainCardIndex, newMainCard);
            _mainAreaPositions.insert(_mainAreaPositions.begin() + mainCardIndex, originalPosition);
        }

        // 启用所有卡牌的点击
        setAllCardsClickable(true);
        });
}


void CardScene::moveCardToLeftAndReplace(Card* card)
{
    // 禁用所有卡牌的点击，防止多次点击
    setAllCardsClickable(false);

    // 确定要替换的左侧位置
    int positionIndex;
    Vec2 targetPosition;

    if (_leftHandCards.size() < 2)
    {
        // 如果有空位，选择空位
        positionIndex = (_leftHandCards.size() == 0) ? 0 : 1;
        targetPosition = (positionIndex == 0) ? _leftHandPos1 : _leftHandPos2;
    }
    else
    {
        // 随机选择一张牌替换
        positionIndex = std::rand() % 2;
        targetPosition = (positionIndex == 0) ? _leftHandPos1 : _leftHandPos2;

        // 移除选中的左侧卡牌
        Card* oldLeftCard = _leftHandCards[positionIndex];
        this->removeChild(oldLeftCard);
        _leftHandCards.erase(_leftHandCards.begin() + positionIndex);
    }

    // 添加操作记录
    OperationHistory::getInstance()->addRecord(
        OperationType::RIGHT_TO_LEFT,
        card,
        _rightHandPos,
        nullptr,
        positionIndex
    );

    // 移动卡牌到左侧位置
    card->moveToPosition(targetPosition, 0.5f, [this, card, positionIndex]() {
        // 移动完成后

        // 设置移动的卡牌为新的左侧卡牌
        _leftHandCards.insert(_leftHandCards.begin() + positionIndex, card);
        card->setClickable(true);

        // 在右侧位置创建一张新的卡牌
        Card* newCard = Card::createRandomCard(_scaleFactor);
        if (newCard)
        {
            // 移除原来的右侧卡牌
            if (_rightHandCard)
            {
                this->removeChild(_rightHandCard);
            }

            _rightHandCard = newCard;
            _rightHandCard->setPosition(_rightHandPos);
            _rightHandCard->setClickable(false);
            this->addChild(_rightHandCard, 5);
        }

        // 启用所有卡牌的点击
        setAllCardsClickable(true);
        });
}
void CardScene::undoLastOperation()
{
    if (!OperationHistory::getInstance()->hasRecords())
    {
        return; // 没有操作记录可回退
    }

    // 获取最后一条操作记录
    OperationRecord record = OperationHistory::getInstance()->getLastRecord();

    // 禁用所有卡牌点击
    setAllCardsClickable(false);

    // 根据操作类型执行回退
    switch (record.type)
    {
    case OperationType::LEFT_TO_RIGHT:
        undoLeftToRight(record);
        break;

    case OperationType::RIGHT_TO_LEFT:
        undoRightToLeft(record);
        break;

    case OperationType::MAIN_TO_RIGHT:
        undoMainToRight(record);
        break;
    }

    // 移除最后一条记录
    OperationHistory::getInstance()->removeLastRecord();
}
// 回退LEFT_TO_RIGHT操作
void CardScene::undoLeftToRight(const OperationRecord& record)
{
    // 创建移动的卡牌（根据记录的状态）
    Card* movedCard = Card::create(_scaleFactor, record.movedCardSuit, record.movedCardFace);
    if (!movedCard) return;

    // 设置位置并添加到场景
    movedCard->setPosition(_rightHandPos);
    movedCard->setClickable(false);
    this->addChild(movedCard, 5);

    // 移动卡牌回原位置
    movedCard->moveToPosition(record.originalPosition, 0.5f, [this, record, movedCard]() {
        // 移动完成后

        // 将卡牌重新添加到左侧手牌
        _leftHandCards.insert(_leftHandCards.begin() + record.cardIndex, movedCard);
        movedCard->setClickable(true);

        // 移除当前右侧卡牌
        if (_rightHandCard)
        {
            this->removeChild(_rightHandCard);
            _rightHandCard = nullptr;
        }

        // 恢复被替换的右侧卡牌（如果有）
        if (record.replacedCardSuit != CST_NONE)
        {
            _rightHandCard = Card::create(_scaleFactor, record.replacedCardSuit, record.replacedCardFace);
            if (_rightHandCard)
            {
                _rightHandCard->setPosition(_rightHandPos);
                _rightHandCard->setClickable(false);
                this->addChild(_rightHandCard, 5);
            }
        }

        // 移除在左侧新创建的卡牌
        if (record.cardIndex < _leftHandCards.size())
        {
            // 找到并移除新创建的卡牌（不是我们刚刚添加的movedCard）
            for (auto it = _leftHandCards.begin(); it != _leftHandCards.end(); )
            {
                if (*it != movedCard &&
                    (*it)->getPosition().equals(record.originalPosition))
                {
                    this->removeChild(*it);
                    it = _leftHandCards.erase(it);
                    break;
                }
                else
                {
                    ++it;
                }
            }
        }

        // 启用所有卡牌点击
        setAllCardsClickable(true);
        });
}

// 回退RIGHT_TO_LEFT操作
void CardScene::undoRightToLeft(const OperationRecord& record)
{
    // 创建移动的卡牌（根据记录的状态）
    Card* movedCard = Card::create(_scaleFactor, record.movedCardSuit, record.movedCardFace);
    if (!movedCard) return;

    // 设置位置
    movedCard->setPosition(record.cardIndex == 0 ? _leftHandPos1 : _leftHandPos2);
    movedCard->setClickable(false);
    this->addChild(movedCard, 5);

    // 移动卡牌回原位置
    movedCard->moveToPosition(_rightHandPos, 0.5f, [this, record, movedCard]() {
        // 移动完成后

        // 将卡牌重新设置为右侧卡牌
        _rightHandCard = movedCard;
        _rightHandCard->setClickable(false);

        // 移除在左侧新添加的卡牌
        if (record.cardIndex < _leftHandCards.size())
        {
            Card* cardToRemove = nullptr;
            for (auto card : _leftHandCards)
            {
                if (card->getPosition().equals(record.cardIndex == 0 ? _leftHandPos1 : _leftHandPos2))
                {
                    cardToRemove = card;
                    break;
                }
            }

            if (cardToRemove)
            {
                this->removeChild(cardToRemove);
                _leftHandCards.erase(std::remove(_leftHandCards.begin(), _leftHandCards.end(), cardToRemove), _leftHandCards.end());
            }
        }

        // 启用所有卡牌点击
        setAllCardsClickable(true);
        });
}


// 回退MAIN_TO_RIGHT操作
void CardScene::undoMainToRight(const OperationRecord& record)
{
    // 创建移动的卡牌
    Card* movedCard = Card::create(_scaleFactor, record.movedCardSuit, record.movedCardFace);
    if (!movedCard) return;

    // 设置位置并添加到场景
    movedCard->setPosition(_rightHandPos);
    movedCard->setClickable(false);
    this->addChild(movedCard, 5);

    // 移动卡牌回原位置
    movedCard->moveToPosition(record.originalPosition, 0.5f, [this, record, movedCard]() {
        // 移动完成后

        // 将卡牌重新添加到主牌区
        _mainAreaCards.insert(_mainAreaCards.begin() + record.cardIndex, movedCard);
        _mainAreaPositions.insert(_mainAreaPositions.begin() + record.cardIndex, record.originalPosition);
        movedCard->setClickable(true);

        // 移除当前右侧卡牌
        if (_rightHandCard)
        {
            this->removeChild(_rightHandCard);
            _rightHandCard = nullptr;
        }

        // 恢复被替换的右侧卡牌
        if (record.replacedCardSuit != CST_NONE)
        {
            _rightHandCard = Card::create(_scaleFactor, record.replacedCardSuit, record.replacedCardFace);
            if (_rightHandCard)
            {
                _rightHandCard->setPosition(_rightHandPos);
                _rightHandCard->setClickable(false);
                this->addChild(_rightHandCard, 5);
            }
        }

        // 移除在主牌区新创建的卡牌
        if (record.cardIndex < _mainAreaCards.size())
        {
            // 找到并移除新创建的卡牌
            for (auto it = _mainAreaCards.begin(); it != _mainAreaCards.end(); )
            {
                if (*it != movedCard &&
                    (*it)->getPosition().equals(record.originalPosition))
                {
                    this->removeChild(*it);
                    it = _mainAreaCards.erase(it);
                    _mainAreaPositions.erase(_mainAreaPositions.begin() + (it - _mainAreaCards.begin()));
                    break;
                }
                else
                {
                    ++it;
                }
            }
        }

        // 启用所有卡牌点击
        setAllCardsClickable(true);
        });
}

// 设置所有卡牌的点击状态
void CardScene::setAllCardsClickable(bool clickable)
{
    for (auto leftCard : _leftHandCards)
    {
        leftCard->setClickable(clickable);
    }

    if (_rightHandCard) {
        _rightHandCard->setClickable(clickable);
    }

    for (auto mainCard : _mainAreaCards)
    {
        mainCard->setClickable(clickable);
    }
}