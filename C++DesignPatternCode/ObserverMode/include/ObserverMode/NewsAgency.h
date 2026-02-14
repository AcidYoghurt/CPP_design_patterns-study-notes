#pragma once
#include <list>
#include <string>

// 声明订阅者类, 只是做了声明, 并没有包含这个类的头文件
class Observer;

// 发布者的抽象类
class NewsAgency
{
public:
    // 添加一个订阅者到list 容器中
    void attach(Observer* ob);

    // 从list 容器中删除一个订阅者
    void deatch(Observer* ob);

    // [虚函数]将通知信息发送给list 容器中的所有订阅者
    virtual void notify(std::string msg) = 0;

    virtual ~NewsAgency() = default;
protected:
    // 订阅者列表，将所有的订阅者对象存储进来
    std::list<Observer*> m_list;
};

// 发布者的具体实现——摩根斯的新闻社
class Morgans : public NewsAgency
{
public:
    void notify(std::string msg) override;
};

// 发布者的具体实现——八卦新闻社
class Gossip : public NewsAgency
{
public:
    void notify(std::string msg) override;
};