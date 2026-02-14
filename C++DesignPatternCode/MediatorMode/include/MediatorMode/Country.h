#pragma once
#include <iostream>
#include <string>
#include "MediatorOrg.h"

// 抽象国家类
class Country
{
public:
    Country(MediatorOrg* mediator) : m_mediator(mediator) {}

    virtual ~Country() {}

    // 各个国家可以通过这个函数发表不同的声明，强调立场，维护自身利益
    virtual void declare(std::string msg, std::string country) = 0;

    // 通过这个函数向外界发布的关于自己国家的信息
    virtual void setMessage(std::string msg) = 0;

    // 得到当前国家的名字
    virtual std::string getName() = 0;

protected:
    // 加入的中介者组织
    MediatorOrg* m_mediator = nullptr;
};

// 阿拉巴斯坦
class Alabasta : public Country
{
public:
    using Country::Country;
    void declare(std::string msg, std::string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(std::string msg) override
    {
        std::cout << "阿拉巴斯坦得到的消息: " << msg << std::endl;
    }

    std::string getName() override
    {
        return "阿拉巴斯坦";
    }
};

// 德雷斯罗萨
class Dressrosa : public Country
{
public:
    using Country::Country;
    void declare(std::string msg, std::string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(std::string msg) override
    {
        std::cout << "德雷斯罗萨得到的消息: " << msg << std::endl;
    }

    std::string getName() override
    {
        return "德雷斯罗萨";
    }
};

// 露露西亚王国
class Lulusia : public Country
{
public:
    using Country::Country;
    void declare(std::string msg, std::string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(std::string msg) override
    {
        std::cout << "露露西亚得到的消息: " << msg << std::endl;
    }

    std::string getName() override
    {
        return "露露西亚";
    }
};

// 卡玛巴卡王国
class Kamabaka : public Country
{
public:
    using Country::Country;
    void declare(std::string msg, std::string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(std::string msg) override
    {
        std::cout << "卡玛巴卡得到的消息: " << msg << std::endl;
    }

    std::string getName() override
    {
        return "卡玛巴卡";
    }
};
