#include <iostream>
#include <map>
#include <string>

// 人员信息结构体
struct Person
{
    Person(std::string name, std::string job, std::string ability, std::string reward, std::string note = "")
    {
        this->name = name;
        this->job = job;
        this->ability = ability;
        this->reward = reward;
        this->note = note;
    }
    ~Person()
    {
        std::cout << name << "被析构..." << std::endl;
    }

    std::string name;    // 名字
    std::string job;     // 职责
    std::string ability; // 能力
    std::string reward;  // 赏金
    std::string note;    // 备注
};

// 抽象海贼团类
class AbstractTeam
{
public:
    // 构造函数
    AbstractTeam(std::string name) : m_teamName(name){}

    // 析构函数
    virtual ~AbstractTeam()
    {
        // 清空所有船员的内存区域
        for (const auto& item : m_infoMap)
        {
            delete item.second;
        }
    }

    // 获取团队名字
    std::string getTeamName()
    {
        return m_teamName;
    }

    // 添加新成员
    void addMember(Person* p)
    {
        m_infoMap.insert(make_pair(p->name, p));
    }

    // 展示船上的所有成员的信息
    void show()
    {
        std::cout << m_teamName << ": " << std::endl;
        for (const auto& item : m_infoMap)
        {
            std::cout << "【名字: " << item.second->name
                << ", 职责: " << item.second->job
                << ", 能力: " << item.second->ability
                << ", 赏金: " << item.second->reward
                << ", 备注: " << item.second->note
                << "】" << std::endl;
        }
    }

    // 执行任务
    // 不同的团队他们的目标是不一样的，所以需要在子类中重写这个纯虚函数executeTask()
    virtual void executeTask() = 0;

protected:
    std::string m_teamName = std::string();     // 团队名字
    std::map<std::string, Person*> m_infoMap;   // 船上每个成员的映射
};

// 路飞海贼团
class CaoMaoTeam : public AbstractTeam
{
public:
    using AbstractTeam::AbstractTeam;
    void executeTask() override
    {
        std::cout << "在海上冒险，找到 ONE PIECE 成为海贼王！" << std::endl;
    }
};

// 斯摩格海贼团
class SmokerTeam : public AbstractTeam
{
public:
    using AbstractTeam::AbstractTeam;
    void executeTask() override
    {
        std::cout << "为了正义, 先将草帽一伙一网打尽!!!" << std::endl;
    }
};

// 船的抽象类
class AbstractShip
{
public:
    AbstractShip(AbstractTeam* team) : m_team(team) {}
    virtual ~AbstractShip() {}

    // 展示海贼团
    void showTeam()
    {
        m_team->show();
        m_team->executeTask();
    }

    // 获取船的名字
    virtual std::string getName() = 0;

    // 描述船的特点
    virtual void feature() = 0;

protected:
    // 根据设定，船的抽象类应该包含一个海贼团对象
    AbstractTeam* m_team = nullptr;
};

// 梅利号
class Merry : public AbstractShip
{
public:
    // 使用父类的构造函数
    using AbstractShip::AbstractShip;

    // 获取船的名字
    std::string getName() override
    {
        return std::string("前进·梅利号");
    }

    // 船的特征
    void feature() override
    {
        std::cout << getName() << " -- 船首为羊头, 在司法岛化身船精灵舍己救下了草帽一伙！" << std::endl;
    }
};

// 海军无敌战舰
class HaiJunShip : public AbstractShip
{
public:
    // 使用父类的构造函数
    using AbstractShip::AbstractShip;

    // 获取船的名字
    std::string getName() override
    {
        return std::string("无敌海军号");
    }

    // 船的特征
    void feature() override
    {
        std::cout << getName() << " -- 船底由海楼石建造, 可以穿过无风带的巨大炮舰!" << std::endl;
    }
};

// 主程序
int main()
{
    // 桥接模式：抽象和实现可以独立变化
    // 草帽海贼团（实现）
    CaoMaoTeam* caomao = new CaoMaoTeam("草帽海贼团");
    Person* luffy = new Person("路飞", "船长", "橡胶果实能力者", "30亿贝里", "爱吃肉");
    Person* zoro = new Person("索隆", "剑士", "三刀流", "11亿1100万贝里", "路痴");
    Person* sanji = new Person("山治", "厨师", "隐形黑", "10亿3200万贝里", "好色");
    Person* nami = new Person("娜美", "航海士", "天候棒+宙斯", "3亿6600万贝里", "喜欢钱");
    caomao->addMember(luffy);
    caomao->addMember(zoro);
    caomao->addMember(sanji);
    caomao->addMember(nami);
    // 船（抽象）
    Merry* sunny = new Merry(caomao);
    sunny->feature();
    sunny->showTeam();

    // 斯摩格的船队（实现）
    SmokerTeam* team = new SmokerTeam("斯摩格的海军部队");
    Person* smoker = new Person("斯摩格", "中将", "冒烟果实能力者", "", "爱吃烟熏鸡肉");
    Person* dasiqi = new Person("达斯琪", "大佐", "一刀流", "", "近视");
    team->addMember(smoker);
    team->addMember(dasiqi);
    // 船（抽象）
    HaiJunShip* ship = new HaiJunShip(team);
    ship->feature();
    ship->showTeam();

    delete caomao;
    delete sunny;
    delete team;
    delete ship;

    return 0;
}
