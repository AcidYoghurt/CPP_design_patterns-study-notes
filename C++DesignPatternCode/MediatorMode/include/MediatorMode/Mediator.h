#pragma once
#include "MediatorOrg.h"

// 声明Country类
class Country;  // 在头文件中只需要对Country 国家类 进行声明即可, 不要包含它的头文件，否则会造成两个类的头文件交叉互相包含。

// 中介机构的具体实现——世界政府
class WorldGovt : public MediatorOrg
{
public:
    // 在世界政府类中，通过declare() 会将一个国家的声明转发给另一个国家
    // msg：发布声明的国家发布的信息
    // country：发布声明的国家的对象
    // name：中介者需要将声明转达给这个国家
    void declare(std::string msg, Country* country, std::string name = std::string()) override;
};

// 中介机构的具体实现——革命军
class GeMingArmy : public MediatorOrg
{
public:
    void declare(std::string msg, Country* country, std::string name = std::string()) override;
};