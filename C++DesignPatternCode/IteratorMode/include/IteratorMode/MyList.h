#pragma once
#include <string>
#include "IteratorMode/Node.h"

// 声明迭代器，仅仅是用来声明，而定义和实现都在Iterator.h
class Iterator;

// 双向链表
class MyList
{
public:
    // 插入到某个中间节点之前
    Node* insert(Node* item, std::string data);

    // 插入到链表头部
    Node* pushFront(std::string data);

    // 插入到链表尾部
    Node* pushBack(std::string data);

    // 获取迭代器
    Iterator* getIterator(bool isReverse);

    inline int getCount()
    {
        return m_count;
    }

    inline Node* head()
    {
        return m_head;
    }

    inline Node* tail()
    {
        return m_tail;
    }
private:
    Node* m_head = nullptr; // 头节点指针
    Node* m_tail = nullptr; // 尾节点指针
    int m_count = 0;
};
