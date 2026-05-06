/****************************************************************************!
 * @brief 回退记录数据模型
 *
 * 存储回退操作所需的数据，用于支持撤销功能
 */
#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "configs/models/CardConfig.h"
#include <vector>

class CardModel;

class UndoRecord {
public:
    UndoRecord() {}
    
    //! 操作类型
    enum class OperationType {
        REPLACE_TRAY_WITH_PLAYFIELD,  //! 主牌区牌替换底牌区顶部牌
        REPLACE_PLAYFIELD_WITH_STACK, //! 从备用牌堆抽取到主牌区
        REPLACE_PLAYFIELD_WITH_PLAYFIELD  //! 主牌区牌之间替换
    };
    
    OperationType type;              //! 操作类型
    
    int playfieldCardId;             //! 主牌区卡牌ID
    int playfieldTargetIndex;         //! 主牌区目标位置索引
    
    int trayCardId;                  //! 底牌区卡牌ID
    int trayOriginalIndex;            //! 底牌区原始索引
    
    int stackCardId;                 //! 备用牌堆卡牌ID
    int stackOriginalIndex;           //! 备用牌堆原始索引

    UndoRecord(OperationType t, int pfId, int pfIdx, int trayId, int trayOrig, int stackId = INVALID_CARD_ID, int stackOrig = -1)
        : type(t)
        , playfieldCardId(pfId)
        , playfieldTargetIndex(pfIdx)
        , trayCardId(trayId)
        , trayOriginalIndex(trayOrig)
        , stackCardId(stackId)
        , stackOriginalIndex(stackOrig) {}
};

class UndoModel {
public:
    UndoModel();
    
    //! 添加回退记录
    void addRecord(const UndoRecord& record);
    
    //! 获取最后一条记录
    const UndoRecord* getLastRecord() const;
    
    //! 移除最后一条记录
    void removeLastRecord();
    
    //! 是否可以回退
    bool canUndo() const { return !_records.empty(); }
    
    //! 清空所有记录
    void clear() { _records.clear(); }
    
    //! 获取记录数量
    int getRecordCount() const { return static_cast<int>(_records.size()); }

private:
    std::vector<UndoRecord> _records;  //! 回退记录列表
};

#endif // __UNDO_MODEL_H__