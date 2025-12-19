#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include "../models/UndoModel.h"
#include <vector>

/**
 * 回退管理器
 * 职责：管理游戏操作的撤销功能，持有UndoModel数据并对其进行加工
 * 注意：作为controller的成员变量，禁止单例模式
 */
class UndoManager
{
public:
    UndoManager();
    ~UndoManager();
    
    /**
     * 初始化回退管理器
     */
    void init();
    
    /**
     * 添加回退记录
     * @param undoModel 回退数据模型
     */
    void pushUndoRecord(const UndoModel& undoModel);
    
    /**
     * 弹出回退记录
     * @return 回退数据模型，如果没有记录返回nullptr
     */
    UndoModel* popUndoRecord();
    
    /**
     * 检查是否有可回退的记录
     * @return 是否有回退记录
     */
    bool hasUndoRecord() const;
    
    /**
     * 清空所有回退记录
     */
    void clear();
    
    /**
     * 获取回退记录数量
     * @return 记录数量
     */
    size_t getRecordCount() const { return _undoRecords.size(); }
    
private:
    std::vector<UndoModel> _undoRecords; // 回退记录列表
};

#endif // UNDO_MANAGER_H








