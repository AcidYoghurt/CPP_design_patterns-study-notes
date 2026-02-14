#pragma once
#include <map>
#include <string>

// 声明抽象的国家类
class Country;

// 抽象的中介机构
class MediatorOrg
{
public:
    // 添加国家对象到中介者对象中并保存起来
    void addMember(Country* country);

    // 在世中介机构类中，通过declare() 会将一个国家的声明转发给另一个国家
    // msg：发布声明的国家发布的信息
    // country：发布声明的国家的对象
    // name：中介者需要将声明转达给这个国
    virtual void declare(std::string msg, Country* country, std::string name = std::string()) = 0;

    virtual ~MediatorOrg() {}
protected:
    // 加入中介机构的国家的map
    // key 值存储的是国家的名字，value 值存储的是国家的对象
    std::map<std::string, Country*> m_countryMap;
};

