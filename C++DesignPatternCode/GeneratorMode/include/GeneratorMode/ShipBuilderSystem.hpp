#pragma once

#include <GeneratorMode/ShipBuilder.hpp>
#include <GeneratorMode/ShipModel.hpp>

// 梅利号生成器
class MerryBuilder : public ShipBuilder
{
public:
    MerryBuilder();
    ~MerryBuilder();
    void reset() override;
    void buildBody() override;
    void buildWeapon() override;
    void buildEngine() override;
    void buildInterior() override;
    MerryShip* getMerry();
private:
    MerryShip* m_merry = nullptr;
};

// 桑尼号生成器
class SunnyBuilder : public ShipBuilder
{
public:
    SunnyBuilder();
    ~SunnyBuilder();
    // 提供重置函数, 目的是能够使用生成器对象生成多个产品
    void reset() override;
    void buildBody() override;
    void buildWeapon() override;
    void buildEngine() override;
    void buildInterior() override;
    SunnyShip* getSunny();
private:
    SunnyShip* m_sunny = nullptr;
};
