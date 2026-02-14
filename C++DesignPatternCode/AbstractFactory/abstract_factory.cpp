#include <iostream>

// 船体抽象类
class ShipBody
{
public:
    virtual std::string getBody() = 0;
    virtual ~ShipBody() = default;
};

// 木头船体类
class WoodBody : public ShipBody
{
public:
    std::string getBody() override
    {
        return std::string("使用<木材>制作海贼船的船体");
    }
    ~WoodBody() override = default;
};

// 铁船体类
class IronBody : public ShipBody
{
public:
    std::string getBody() override
    {
        return std::string("使用<钢铁>制作海贼船的船体");
    }
    ~IronBody() override = default;
};

// 合成金属船体类
class MetalBody : public ShipBody
{
public:
    std::string getBody() override
    {
        return std::string("使用<合成金属>制作海贼船的船体");
    }
    ~MetalBody() override = default;
};

// 引擎抽象类
class Engine
{
public:
    virtual std::string getEngine() = 0;
    virtual ~Engine() = default;
};

// 人手引擎类
class Human : public Engine
{
public:
    std::string getEngine() override
    {
        return std::string("海贼船的动力方式是<手动>");
    }
    ~Human() override = default;
};

// 内燃机引擎类
class Diesel : public Engine
{
public:
    std::string getEngine() override
    {
        return std::string("海贼船的动力方式是<内燃机>");
    }
    ~Diesel() override = default;
};

// 核能引擎类
class Nuclear : public Engine
{
public:
    std::string getEngine() override
    {
        return std::string("海贼船的动力方式是<核反应堆>");
    }
    ~Nuclear() override = default;
};

// 武器抽象类
class Weapon
{
public:
    virtual std::string getWeapon() = 0;
    virtual ~Weapon() = default;
};

// 枪武器类
class Gun : public Weapon
{
public:
    std::string getWeapon() override
    {
        return std::string("船上的武器系统是<枪>");
    }
    ~Gun() override = default;
};

// 大炮武器类
class Cannon : public Weapon
{
public:
    std::string getWeapon() override
    {
        return std::string("船上的武器系统是<加农炮>");
    }
    ~Cannon() override = default;
};

// 激光武器类
class Laser : public Weapon
{
public:
    std::string getWeapon() override
    {
        return std::string("船上的武器系统是<激光>");
    }
    ~Laser() override = default;
};

// 船类
class Ship
{
public:
    Ship(ShipBody* ship_body,Engine* engine, Weapon* weapon) :
        m_body(ship_body),m_engine(engine),m_weapon(weapon)
    {

    }

    ~Ship()
    {
        delete m_body;
        delete m_engine;
        delete m_weapon;
    }

    // 获取这艘船的属性（船体、动力、武器）
    std::string getProperty()
    {
        std::string info = m_body->getBody() +", "+ m_weapon->getWeapon() +", "+ m_engine->getEngine();
        return info;
    }

private:
    ShipBody* m_body;
    Engine* m_engine;
    Weapon* m_weapon;
};

// 抽象工厂类
class AbstractFactory
{
public:
    virtual Ship* createShip() = 0;
    virtual ~AbstractFactory() = default;
};

// 基础型海贼船工厂
class BasicFactory : public AbstractFactory
{
public:
    Ship* createShip() override
    {
        Ship* ship = new Ship(new WoodBody, new Human, new Gun);
        std::cout << "<基础型>战船生产完毕, 可以下水啦..." << std::endl;
        return ship;
    }
};

// 标准型海贼船工厂
class StandardFactory : public AbstractFactory
{
public:
    Ship* createShip() override
    {
        Ship* ship = new Ship(new IronBody, new Diesel, new Cannon);
        std::cout << "<标准型>战船生产完毕, 可以下水啦..." << std::endl;
        return ship;
    }
};

// 旗舰型海贼船工厂
class UltimateFactory : public AbstractFactory
{
public:
    Ship* createShip() override
    {
        Ship* ship = new Ship(new MetalBody, new Nuclear, new Laser);
        std::cout << "<旗舰型>战船生产完毕, 可以下水啦..." << std::endl;
        return ship;
    }
};

int main()
{
    AbstractFactory* factroy = new StandardFactory;
    Ship* ship = factroy->createShip();
    std::cout << ship->getProperty();

    // 释放资源
    delete ship;
    delete factroy;

    return 0;
}
