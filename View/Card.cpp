#include "Card.h"
#include "cocos2d.h"
#include <random>
#include <ctime>

USING_NS_CC;

Card* Card::create(float scaleFactor, CardSuitType suit, CardFaceType face)
{
    Card* card = new (std::nothrow) Card();
    if (card && card->init(scaleFactor, suit, face))
    {
        card->autorelease();
        return card;
    }
    CC_SAFE_DELETE(card);
    return nullptr;
}

bool Card::init(float scaleFactor, CardSuitType suit, CardFaceType face)
{
    if (!Node::init())
    {
        return false;
    }

    _suit = suit;
    _face = face;
    _isClickable = false;

    // 计算卡牌缩放比例，保持宽高比
    float cardScale = scaleFactor * 0.9f;

    // 设置卡牌节点大小（缩放后的尺寸）
    this->setContentSize(Size(182 * cardScale, 282 * cardScale));

    // 设置锚点为中点.
    this->setAnchorPoint(Vec2(0.5f, 0.5f));

    // 创建卡牌背景 
    std::string bgPath = "res/card_general.png";
    auto cardBackground = Sprite::create(bgPath);
    if (!cardBackground)
    {
        // 创建一个彩色矩形作为备用背景
        auto fallbackBg = LayerColor::create(Color4B(255, 255, 255, 255), 182 * cardScale, 282 * cardScale);
        fallbackBg->setPosition(Vec2(0, 0)); // 位置设为(0,0)因为锚点已经是中点
        fallbackBg->setAnchorPoint(Vec2(0.5f, 0.5f));
        this->addChild(fallbackBg, 0);
    }
    else
    {
        cardBackground->setScale(cardScale);
        cardBackground->setPosition(Vec2(0, 0));
        cardBackground->setAnchorPoint(Vec2(0.5f, 0.5f));
        this->addChild(cardBackground, 0);
    }

    // 添加中间大数字
    std::string bigNumberPath = "res/number/" + getFaceFileName(true) + ".png";
    auto bigNumber = Sprite::create(bigNumberPath);
    bigNumber->setScale(cardScale);
    bigNumber->setPosition(Vec2(0, 0));
    bigNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(bigNumber, 1);

    // 添加左上角小数字（使用新的命名格式）
    std::string smallNumberPath = "res/number/" + getFaceFileName(false) + ".png";
    auto smallNumber = Sprite::create(smallNumberPath);
    smallNumber->setScale(cardScale);
    smallNumber->setPosition(Vec2(-182 * cardScale / 2 + 15 * cardScale,282 * cardScale / 2 - 15 * cardScale));
    smallNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(smallNumber, 1);
    

    // 添加右上角花色
    std::string suitPath = "res/suits/" + getSuitFileName() + ".png";
    auto suitSprite = Sprite::create(suitPath);
    
    
    suitSprite->setScale(cardScale);
    suitSprite->setPosition(Vec2(182 * cardScale / 2 - 15 * cardScale,282 * cardScale / 2 - 15 * cardScale));
    suitSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(suitSprite, 1);
    

    return true;
}

void Card::setClickable(bool clickable)
{
    _isClickable = clickable;

    if (_isClickable)
    {
        // 启用触摸
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = CC_CALLBACK_2(Card::onTouchBegan, this);
        listener->onTouchEnded = CC_CALLBACK_2(Card::onTouchEnded, this);
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    }
    else
    {
        // 禁用触摸
        _eventDispatcher->removeEventListenersForTarget(this);
    }
}

bool Card::onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event)
{
    if (!_isClickable) return false;

    // 获取触摸点在卡牌节点坐标系中的位置
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());

    // 获取卡牌大小（已考虑缩放）
    Size size = this->getContentSize();

    // 创建检测矩形（以节点中心为原点）
    Rect rect = Rect(-size.width / 2, -size.height / 2, size.width, size.height);

    // 检查触摸点是否在矩形内
    if (rect.containsPoint(locationInNode))
    {
        // 添加点击效果（可选）
        this->runAction(Sequence::create(
            ScaleTo::create(0.05f, 1.05f),
            ScaleTo::create(0.05f, 1.0f),
            nullptr
        ));
        return true;
    }

    return false;
}

void Card::onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event)
{
    if (!_isClickable) return;

    // 再次检查触摸点是否在卡牌范围内（防止拖拽到外面松开）
    Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
    Size size = this->getContentSize();
    Rect rect = Rect(-size.width / 2, -size.height / 2, size.width, size.height);

    if (rect.containsPoint(locationInNode))
    {
        // 发送卡牌被点击的通知
        EventCustom cardClickedEvent("card_clicked");
        cardClickedEvent.setUserData(this);
        _eventDispatcher->dispatchEvent(&cardClickedEvent);
    }
}



void Card::moveToPosition(const cocos2d::Vec2& position, float duration, std::function<void()> callback)
{
    this->setClickable(false); // 移动过程中不可点击

    auto move = MoveTo::create(duration, position);
    auto finish = CallFunc::create([this, callback]() {
        this->setClickable(true); // 移动完成后恢复点击
        if (callback) callback();
        });

    this->runAction(Sequence::create(move, finish, nullptr));
}

Card* Card::createRandomCard(float scaleFactor)
{
    // 生成随机花色 (0-3)
    CardSuitType suit = static_cast<CardSuitType>(std::rand() % 4);
    // 生成随机数字 (0-12)
    CardFaceType face = static_cast<CardFaceType>(std::rand() % 13);

    return Card::create(scaleFactor, suit, face);
}

std::string Card::getCardColorString() const
{
    // 红桃和方块为红色，梅花和黑桃为黑色
    switch (_suit)
    {
    case CST_HEARTS:
    case CST_DIAMONDS:
        return "red";
    case CST_CLUBS:
    case CST_SPADES:
    default:
        return "black";
    }
}

std::string Card::getFaceFileName(bool isBig) const
{
    std::string sizePrefix = isBig ? "big" : "small";
    std::string color = getCardColorString();

    switch (_face)
    {
    case CFT_ACE: return sizePrefix + "_" + color + "_A";
    case CFT_TWO: return sizePrefix + "_" + color + "_2";
    case CFT_THREE: return sizePrefix + "_" + color + "_3";
    case CFT_FOUR: return sizePrefix + "_" + color + "_4";
    case CFT_FIVE: return sizePrefix + "_" + color + "_5";
    case CFT_SIX: return sizePrefix + "_" + color + "_6";
    case CFT_SEVEN: return sizePrefix + "_" + color + "_7";
    case CFT_EIGHT: return sizePrefix + "_" + color + "_8";
    case CFT_NINE: return sizePrefix + "_" + color + "_9";
    case CFT_TEN: return sizePrefix + "_" + color + "_10";
    case CFT_JACK: return sizePrefix + "_" + color + "_J";
    case CFT_QUEEN: return sizePrefix + "_" + color + "_Q";
    case CFT_KING: return sizePrefix + "_" + color + "_K";
    default: return sizePrefix + "_" + color + "_A";
    }
}

std::string Card::getSuitFileName() const
{
    switch (_suit)
    {
    case CST_CLUBS: return "club";
    case CST_DIAMONDS: return "diamond";
    case CST_HEARTS: return "heart";
    case CST_SPADES: return "spade";
    default: return "heart";
    }
}