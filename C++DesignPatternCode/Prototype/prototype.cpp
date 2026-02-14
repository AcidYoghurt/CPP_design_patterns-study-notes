#include <iostream>
using namespace std;

// 抽象原型类
class GermaSoldier
{
public:
    virtual GermaSoldier* clone() = 0;
    virtual string whoAmI() = 0;
    virtual ~GermaSoldier() {}
};

// 具体原型类
class Soldier66 : public GermaSoldier
{
public:
    // 复制当前对象
    GermaSoldier* clone() override
    {
        // *this                                表示当前对象本身
        // Soldier66(const Soldier66& other)    是C++的拷贝构造函数
        /*
            这句话的意思是：
            用当前对象 *this 作为“模板”，调用 Soldier66 的拷贝构造函数，在堆上创建一个“一模一样”的新对象，并返回它的指针。
        */
        return new Soldier66(*this);
    }
    string whoAmI() override
    {
        return string("我是杰尔马66的超级士兵!!!");
    }
};

// 具体原型类
class Soldier67 : public GermaSoldier
{
public:
    GermaSoldier* clone()
    {
        return new Soldier67(*this);
    }
    string whoAmI() override
    {
        return string("我是杰尔马67的超级士兵!!!");
    }
};

int main()
{
    GermaSoldier* obj = new Soldier66;
    GermaSoldier* soldier = obj->clone();   // 通过父类指针克隆了子类Soldier66的对象
    cout << soldier->whoAmI() << endl;
    delete soldier;
    delete obj;

    obj = new Soldier67;
    soldier = obj->clone(); // 通过父类指针克隆了子类Soldier67的对象
    cout << soldier->whoAmI() << endl;
    delete soldier;
    delete obj;
}
