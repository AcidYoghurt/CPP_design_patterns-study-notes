#include <iostream>
#include <string>

// 战士的抽象类
// Component：抽象组件（被装饰对象统一接口）
class Soldier
{
public:
    Soldier() {}
    Soldier(std::string name) : m_name(name) {}
    virtual ~Soldier() {}

    // 组件公共能力：获取名字
    std::string getName()
    {
        return m_name;
    }

    // 组件核心行为：战斗（供装饰链统一调用）
    virtual void fight() = 0;
protected:
    std::string m_name = "";
};

// 黑胡子(Marshall·D·Teach)
// ConcreteComponent：具体组件（原始对象，不带增强）
class Teach : public Soldier
{
public:
    // 复用父类构造函数（无参和有参等）
    using Soldier::Soldier;

    // 基础行为实现
    void fight() override
    {
        std::cout << m_name << "依靠惊人的力量和高超的体术战斗..." << std::endl;
    }
};

// 抽象的恶魔果实类
// Decorator：抽象装饰器（实现同一接口并持有组件引用）
class DevilFruit : public Soldier
{
public:
    // 绑定被装饰对象（可以是组件，也可以是另一个装饰器）
    void enchantment(Soldier* soldier)
    {
        m_human = soldier;
        m_name = m_human->getName();
    }
    virtual ~DevilFruit() {}
protected:
    // 指向装饰链上的下一个对象
    Soldier* m_human = nullptr;
};

// ConcreteDecoratorA：具体装饰器
class DarkFruit : public DevilFruit
{
public:
    void fight() override
    {
        // 委托：先执行被装饰对象行为
        m_human->fight();

        // 增强：叠加当前装饰器能力
        std::cout << m_human->getName() << "吃了暗暗果实, 可以拥有黑洞一样的无限吸引力..." << std::endl;

        // 当前装饰器额外逻辑
        warning();
    }
private:
    // 当前具体装饰器私有扩展
    void warning()
    {
        std::cout << m_human->getName() << "你要注意: 吃了暗暗果实, 身体元素化之后不能躲避攻击，会吸收所有伤害!" << std::endl;
    }
};

// ConcreteDecoratorB：具体装饰器
class QuakeFruit : public DevilFruit
{
public:
    void fight() override
    {
        // 委托：先执行被装饰对象行为
        m_human->fight();

        // 增强：叠加当前装饰器能力
        std::cout << m_human->getName() << "吃了震震果实, 可以在任意空间引发震动, 摧毁目标...!" << std::endl;
    }
};

// ConcreteDecoratorC：具体装饰器
class PieFruit : public DevilFruit
{
public:
    void fight() override
    {
        // 委托：先执行被装饰对象行为
        m_human->fight();

        // 增强：叠加当前装饰器能力
        std::cout << m_human->getName()<< "吃了大饼果实, 获得大饼铠甲...!" << std::endl;

        // 当前装饰器独有行为
        ability();
    }

    // 当前具体装饰器扩展方法
    void ability()
    {
        std::cout << "最强辅助 -- 大饼果实可以将身边事物变成大饼, 帮助自己和队友回血..." << std::endl;
    }
};

int main()
{
    // Client：创建具体组件
    Teach* teach = new Teach("马歇尔·D·蒂奇");

    // Client：创建具体装饰器
    DarkFruit* dark = new DarkFruit;
    QuakeFruit* quake = new QuakeFruit;
    PieFruit* pie = new PieFruit;

    // 组装装饰链：teach <- dark <- quake <- pie
    // 第1层装饰
    dark->enchantment(teach);
    // 第2层装饰
    quake->enchantment(dark);
    // 第3层装饰
    pie->enchantment(quake);

    // 从最外层装饰器发起调用，行为沿装饰链逐层增强
    pie->fight();

    delete teach;
    delete dark;
    delete quake;
    delete pie;
    return 0;
}
