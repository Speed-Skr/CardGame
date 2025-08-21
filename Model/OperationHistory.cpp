#include "OperationHistory.h"

// 静态单例指针初始化
OperationHistory* OperationHistory::_instance = nullptr;

// 获取单例实例
OperationHistory* OperationHistory::getInstance()
{
    if (!_instance)
    {
        _instance = new OperationHistory();
    }
    return _instance;
}

// 销毁单例实例
void OperationHistory::destroyInstance()
{
    if (_instance)
    {
        delete _instance;
        _instance = nullptr;
    }
}

// 构造函数
OperationHistory::OperationHistory()
{
}

// 析构函数
OperationHistory::~OperationHistory()
{
    clear();
}

// 添加操作记录
void OperationHistory::addRecord(OperationType type,
    Card* movedCard,
    const cocos2d::Vec2& originalPos,
    Card* replacedCard,
    int index)
{
    OperationRecord record;
    record.type = type;
    record.originalPosition = originalPos;
    record.cardIndex = index;

    // 记录移动的卡牌信息（不是指针，而是花色和点数）
    if (movedCard)
    {
        record.movedCardSuit = movedCard->getSuit();
        record.movedCardFace = movedCard->getFace();
    }

    // 记录被替换的卡牌信息
    if (replacedCard)
    {
        record.replacedCardSuit = replacedCard->getSuit();
        record.replacedCardFace = replacedCard->getFace();
    }

    // 将记录添加到向量中
    _records.push_back(record);
}

// 获取最后一条操作记录
OperationRecord OperationHistory::getLastRecord() const
{
    if (!_records.empty())
    {
        return _records.back();
    }
    return OperationRecord(); // 返回空记录
}

// 移除最后一条操作记录
void OperationHistory::removeLastRecord()
{
    if (!_records.empty())
    {
        _records.pop_back();
    }
}

// 清空所有操作记录
void OperationHistory::clear()
{
    _records.clear();
}