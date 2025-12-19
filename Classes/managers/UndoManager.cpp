#include "UndoManager.h"

UndoManager::UndoManager()
{
}

UndoManager::~UndoManager()
{
    clear();
}

void UndoManager::init()
{
    clear();
}

void UndoManager::pushUndoRecord(const UndoModel& undoModel)
{
    _undoRecords.push_back(undoModel);
}

UndoModel* UndoManager::popUndoRecord()
{
    if (_undoRecords.empty())
    {
        return nullptr;
    }
    
    UndoModel* record = new UndoModel(_undoRecords.back());
    _undoRecords.pop_back();
    return record;
}

bool UndoManager::hasUndoRecord() const
{
    return !_undoRecords.empty();
}

void UndoManager::clear()
{
    _undoRecords.clear();
}








