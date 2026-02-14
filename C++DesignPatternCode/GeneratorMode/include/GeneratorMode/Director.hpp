#pragma once

#include <GeneratorMode/ShipBuilder.hpp>

// 主管类
class Director
{
public:
    // 设置生成器函数
    // 形参是父类指针，实参应该是子类对象（实现了多态。就不需要频繁修改Director类的逻辑）
    void setBuilder(ShipBuilder* builder);
    // 简约型
    void builderSimpleShip();
    // 标准型
    void builderStandardShip();
    // 豪华型
    void builderRegalShip();
private:
    ShipBuilder* m_builder = nullptr;
};
