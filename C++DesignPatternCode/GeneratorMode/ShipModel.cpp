#include "GeneratorMode/ShipModel.hpp"
#include <iostream>

// 船模型类（包含两个模型）

// 桑尼号
// 添加零件
void SunnyShip::addParts(std::string name)
{
    m_parts.push_back(name);
}
void SunnyShip::showParts()
{
    for (const auto& item : m_parts)
    {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

// 梅利号
// 组装
void MerryShip::assemble(std::string name, std::string parts)
{
    m_patrs.emplace(name, parts);
}
void MerryShip::showParts()
{
    for (const auto& item : m_patrs)
    {
        std::cout << item.first << ": " << item.second << "  ";
    }
    std::cout << std::endl;
}

