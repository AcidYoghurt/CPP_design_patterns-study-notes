#include <iostream>
#include <GeneratorMode/Director.hpp>
#include <GeneratorMode/ShipModel.hpp>
#include "GeneratorMode/ShipBuilderSystem.hpp"
// 测试函数

// 建造桑尼号
void builderSunny()
{
    std::cout<<"建造桑尼号"<<std::endl;

    Director* director = new Director;
    SunnyBuilder* builder = new SunnyBuilder;
    // 简约型
    director->setBuilder(builder);
    director->builderSimpleShip();
    SunnyShip* sunny = builder->getSunny();
    std::cout << "简约型: ";
    sunny->showParts();

    // 标准型
    builder->reset();
    director->setBuilder(builder);
    director->builderStandardShip();
    sunny = builder->getSunny();
    std::cout << "标准型: ";
    sunny->showParts();

    // 豪华型
    builder->reset();
    director->setBuilder(builder);
    director->builderRegalShip();
    sunny = builder->getSunny();
    std::cout << "豪华型: ";
    sunny->showParts();
    delete sunny;
    delete builder;
    delete director;
}

// 建造梅利号
void builderMerry()
{
    std::cout<<"建造梅利号"<<std::endl;

    Director* director = new Director;
    MerryBuilder* builder = new MerryBuilder;
    // 简约型
    director->setBuilder(builder);
    director->builderSimpleShip();
    MerryShip* merry = builder->getMerry();
    std::cout << "简约型: ";
    merry->showParts();

    // 标准型
    builder->reset();
    director->setBuilder(builder);
    director->builderStandardShip();
    merry = builder->getMerry();
    std::cout << "标准型: ";
    merry->showParts();

    // 豪华型
    builder->reset();
    director->setBuilder(builder);
    director->builderRegalShip();
    merry = builder->getMerry();
    std::cout << "豪华型: ";
    merry->showParts();
    delete merry;
    delete builder;
    delete director;
}

int main()
{
    builderSunny();
    std::cout << "=====================================" << std::endl;
    builderMerry();
}