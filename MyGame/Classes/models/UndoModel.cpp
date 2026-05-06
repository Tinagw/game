/****************************************************************************!
 * @brief 回退记录数据模型实现
 */
#include "UndoModel.h"

UndoModel::UndoModel() {
}

void UndoModel::addRecord(const UndoRecord& record) {
    _records.push_back(record);
}

const UndoRecord* UndoModel::getLastRecord() const {
    if (_records.empty()) {
        return nullptr;
    }
    return &_records.back();
}

void UndoModel::removeLastRecord() {
    if (!_records.empty()) {
        _records.pop_back();
    }
}