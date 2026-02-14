#pragma once
#include <string>
#include <iostream>
#include "NewsAgency.h"
using namespace std;

// 抽象的订阅者类
class Observer
{
public:
    // 构造函数: 给观察者类提供一个信息的发布者
    // name: 订阅者的名字
    // news: 发布者指针
    Observer(string name, NewsAgency* news) :m_name(name), m_news(news)
    {
        // 通过 发布者对象 将 观察者对象 存储了起来，这样就可以收到发布者推送的消息了
        m_news->attach(this);
    }

    virtual ~Observer() {}

    // 观察者取消订阅，取消之后将不再接收订阅消息。
    void unsubscribe()
    {
        m_news->deatch(this);
    }

    // 观察者得到最新消息之后，用于更新自己当前的状态。
    virtual void update(string msg) = 0;

protected:
    string m_name;
    NewsAgency* m_news;
};

// 订阅者类的具体实现——蒙奇·D·龙
class Dragon : public Observer
{
public:
    using Observer::Observer;
    void update(string msg) override
    {
        cout << "@@@路飞的老爸革命军龙收到消息: " << msg << endl;
    }
};

// 订阅者类的具体实现——香克斯
class Shanks : public Observer
{
public:
    using Observer::Observer;
    void update(string msg) override
    {
        cout << "@@@路飞的引路人红发香克斯收到消息: " << msg << endl;
    }
};

// 订阅者类的具体实现——巴托洛米奥
class Bartolomeo : public Observer
{
public:
    using Observer::Observer;
    void update(string msg) override
    {
        cout << "@@@路飞的头号粉丝巴托洛米奥收到消息: " << msg << endl;
    }
};
