#ifndef __OPERATION_HISTORY_H__
#define __OPERATION_HISTORY_H__

#include "cocos2d.h"
#include "../View/Card.h"

enum class OperationType
{
    LEFT_TO_RIGHT,
    RIGHT_TO_LEFT,
    MAIN_TO_RIGHT
};

struct OperationRecord
{
    OperationType type;
    CardSuitType movedCardSuit;
    CardFaceType movedCardFace;
    cocos2d::Vec2 originalPosition;
    CardSuitType replacedCardSuit;
    CardFaceType replacedCardFace;
    int cardIndex;

    OperationRecord()
        : type(OperationType::LEFT_TO_RIGHT)
        , movedCardSuit(CST_CLUBS)
        , movedCardFace(CFT_ACE)
        , replacedCardSuit(CST_CLUBS)
        , replacedCardFace(CFT_ACE)
        , cardIndex(-1)
    {
    }
};

class OperationHistory
{
public:
    static OperationHistory* getInstance();
    static void destroyInstance();

    void addRecord(OperationType type,
        Card* movedCard,
        const cocos2d::Vec2& originalPos,
        Card* replacedCard,
        int index);

    bool hasRecords() const { return !_records.empty(); }
    OperationRecord getLastRecord() const;
    void removeLastRecord();
    void clear();

private:
    OperationHistory();
    ~OperationHistory();

    static OperationHistory* _instance;
    std::vector<OperationRecord> _records;
};

#endif // __OPERATION_HISTORY_H__