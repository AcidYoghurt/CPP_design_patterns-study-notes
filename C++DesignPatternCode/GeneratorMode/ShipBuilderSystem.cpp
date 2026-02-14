#include "GeneratorMode/ShipBuilderSystem.hpp"
#include <GeneratorMode/ShipModel.hpp>

// 具体生成器类（继承抽象生成器类）
// 梅利号生成器
MerryBuilder::MerryBuilder()
{
    MerryBuilder::reset();
}
MerryBuilder::~MerryBuilder()
{
    // 其实可以不用特地判断m_sunny是否为nullptr
    if (m_merry != nullptr)
    {
        delete m_merry;
    }
    // 在C++中delete nullptr是可行的，也是安全的
    // delete m_sunny;
}
void MerryBuilder::reset()
{
    delete m_merry;
    m_merry = new MerryShip;
}
void MerryBuilder::buildBody()
{
    m_merry->assemble("船体", "优质木材");
}
void MerryBuilder::buildWeapon()
{
    m_merry->assemble("武器", "四门大炮");
}
void MerryBuilder::buildEngine()
{
    m_merry->assemble("动力", "蒸汽机");
}
void MerryBuilder::buildInterior()
{
    m_merry->assemble("内室", "精装");
}
MerryShip* MerryBuilder::getMerry()
{
    MerryShip* ship = m_merry;
    m_merry = nullptr;
    return ship;
}

// 桑尼号生成器
SunnyBuilder::SunnyBuilder()
{
    SunnyBuilder::reset();
}
SunnyBuilder::~SunnyBuilder()
{
    // 其实可以不用特地判断m_sunny是否为nullptr
    if (m_sunny != nullptr)
    {
        delete m_sunny;
    }
    // 在C++中delete nullptr是可行的，也是安全的
    // delete m_sunny;
}
// 提供重置函数, 目的是能够使用生成器对象生成多个产品
void SunnyBuilder::reset()
{
    delete m_sunny;             // 先删除
    m_sunny = new SunnyShip;    // 再让指针重新指向一个新的区域
}
void SunnyBuilder::buildBody()
{
    m_sunny->addParts("神树亚当的树干");
}
void SunnyBuilder::buildWeapon()
{
    m_sunny->addParts("狮吼炮");
}
void SunnyBuilder::buildEngine()
{
    m_sunny->addParts("可乐驱动");
}
void SunnyBuilder::buildInterior()
{
    m_sunny->addParts("豪华内室精装");
}
SunnyShip* SunnyBuilder::getSunny()
{
    SunnyShip* ship = m_sunny;
    m_sunny = nullptr;
    return ship;
}
