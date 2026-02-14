#include <iostream>

// 可乐系统
class CokeSystem
{
public:
    void immitCoke()
    {
        std::cout << "狮吼炮原料<可乐>已经注入完毕..." << std::endl;
    }
};

// 能量转换系统
class EnergySystem
{
public:
    void energyConvert()
    {
        std::cout << "已经将所有的可乐转换为了能量..." << std::endl;
    }
};

// 目标锁定系统
class AimLockSystem
{
public:
    void aimLock()
    {
        std::cout << "已经瞄准并且锁定了目标..." << std::endl;
    }
};

// 加农炮发射系统
class Cannon
{
public:
    void cannonFire()
    {
        std::cout << "狮吼炮正在向目标开火..." << std::endl;
    }
};

// 风来炮稳定系统
class WindCannon
{
public:
    void windCannonFire()
    {
        std::cout << "发射风来炮抵消后坐力稳定船身..." << std::endl;
    }
};

// 上层接口
class LionCannon
{
public:
    LionCannon()
    {
        m_coke = new CokeSystem;
        m_energy = new EnergySystem;
        m_aimLock = new AimLockSystem;
        m_cannon = new Cannon;
        m_windCannon = new WindCannon;
    }
    ~LionCannon()
    {
        delete m_coke;
        delete m_energy;
        delete m_aimLock;
        delete m_cannon;
        delete m_windCannon;
    }
    // 瞄准并锁定目标
    void aimAndLock()
    {
        // 封装子系统逻辑
        m_coke->immitCoke();
        m_energy->energyConvert();
        m_aimLock->aimLock();
    }
    // 开炮
    void fire()
    {
        // 封装子系统逻辑
        m_cannon->cannonFire();
        m_windCannon->windCannonFire();
    }
private:
    CokeSystem* m_coke = nullptr;
    EnergySystem* m_energy = nullptr;
    AimLockSystem* m_aimLock = nullptr;
    Cannon* m_cannon = nullptr;
    WindCannon* m_windCannon = nullptr;
};

int main()
{
    LionCannon* lion_cannon = new LionCannon;
    // 发射狮吼炮
    lion_cannon->aimAndLock();
    lion_cannon->fire();
    delete lion_cannon;
    return 0;
}