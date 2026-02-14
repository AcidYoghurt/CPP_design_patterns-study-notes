#include "ObserverMode/Observer.h"
#include "ObserverMode/NewsAgency.h"

#include <iostream>

/*
 * 发布者的抽象类
*/
// 添加一个订阅者到list 容器中
void NewsAgency::attach(Observer* ob)
{
    m_list.push_back(ob);
}

// 从list 容器中删除一个订阅者
void NewsAgency::deatch(Observer* ob)
{
    m_list.remove(ob);
}

/*
 * 发布者的具体实现——摩根斯的新闻社
*/
// 将通知信息发送给list 容器中的所有订阅者
void Morgans::notify(std::string msg)
{
    std::cout << "摩根斯新闻社报纸的订阅者一共有<" << m_list.size() << ">人" << std::endl;
    for (const auto& item : m_list)
    {
        item->update(msg);
    }
}

/*
 * 发布者的具体实现——八卦新闻社
*/
// 将通知信息发送给list 容器中的所有订阅者
void Gossip::notify(std::string msg)
{
    std::cout << "八卦新闻社报纸的订阅者一共有<" << m_list.size() << ">人" << endl;
    for (const auto& item : m_list)
    {
        item->update(msg);
    }
}

