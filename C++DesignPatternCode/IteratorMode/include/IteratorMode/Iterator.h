#pragma once
#include <IteratorMode/Node.h>
#include <IteratorMode/MyList.h>

// 抽象的迭代器类
class Iterator
{
public:
    Iterator(MyList* mylist) : m_list(mylist) {}
    virtual ~Iterator()  = default;

    // 得到遍历到的当前节点
    Node* current()
    {
        return m_current;
    }

    // 正向遍历时：得到链表的头结点
    // 逆向遍历时：得到链表的尾结点
    virtual Node* first() = 0;

    // 正向遍历时：得到当前节点的后继节点
    // 逆向遍历时：得到当前节点的前驱节点
    virtual Node* next() = 0;

    // 判断遍历是否结束了
    virtual bool isDone() = 0;

protected:
    MyList* m_list = nullptr;   // 要遍历的数据结构（这里是双向链表）
    Node* m_current = nullptr;  // 遍历到的当前节点
};

// 迭代器类的具体实现——正向迭代器
class ForwardIterator : public Iterator
{
public:
    using Iterator::Iterator;
    Node* first() override
    {
        m_current = m_list->head();
        return m_current;
    }
    Node* next() override
    {
        m_current = m_current->next;
        return m_current;
    }
    bool isDone() override
    {
        return m_current == m_list->tail()->next;
    }
};

// 迭代器类的具体实现——逆向迭代器
class ReverseIterator : public Iterator
{
public:
    using Iterator::Iterator;
    Node* first() override
    {
        m_current = m_list->tail();
        return m_current;
    }
    Node* next() override
    {
        m_current = m_current->prev;
        return m_current;
    }
    bool isDone() override
    {
        return m_current == m_list->head()->prev;
    }
};
