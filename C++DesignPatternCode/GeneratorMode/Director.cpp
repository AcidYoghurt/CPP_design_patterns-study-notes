#include <GeneratorMode/Director.hpp>

// 主管类
// 设置生成器函数
void Director::setBuilder(ShipBuilder* builder)
{
    m_builder = builder;
}
// 简约型
void Director::builderSimpleShip()
{
    m_builder->buildBody();
    m_builder->buildEngine();
}
// 标准型
void Director::builderStandardShip()
{
    builderSimpleShip();
    m_builder->buildWeapon();
}
// 豪华型
void Director::builderRegalShip()
{
    builderStandardShip();
    m_builder->buildInterior();
}
