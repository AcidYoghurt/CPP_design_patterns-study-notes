#include <iostream>
#include <map>
#include <string>
#include <vector>

// 享元基类
class FlyweightBody
{
public:
    FlyweightBody(std::string sprite) : m_sprite(sprite) {}
    virtual void move(int x, int y, int speed) = 0;
    virtual void draw(int x, int y) = 0;
    virtual ~FlyweightBody() {}
protected:
    std::string m_sprite;    // 精灵图片
    std::string m_color = std::string("black");     // 渲染颜色
};

// 炸弹弹体
class SharedBombBody : public FlyweightBody
{
public:
    using FlyweightBody::FlyweightBody;
    void move(int x, int y, int speed) override
    {
        std::cout << "炸弹以每小时" << speed << "速度飞到了("
            << x << ", " << y << ") 的位置..." << std::endl;
    }
    void draw(int x, int y) override
    {
        std::cout << "在 (" << x << ", " << y << ") 的位置重绘炸弹弹体..." << std::endl;
    }
};

// 唯一的炸弹彩蛋
class UniqueBomb : public FlyweightBody
{
public:
    using FlyweightBody::FlyweightBody;
    void move(int x, int y, int speed) override
    {
        // 此处省略对参数 x, y, speed的处理
        std::cout << "彩蛋在往指定位置移动, 准备爆炸发放奖励..." << std::endl;
    }
    void draw(int x, int y) override
    {
        std::cout << "在 (" << x << ", " << y << ") 的位置重绘彩蛋运动轨迹..." << std::endl;
    }
};

// 享元工厂类
class BombBodyFactory
{
public:
    // 通过炸弹名字来获取静态资源
    SharedBombBody* getSharedData(std::string name)
    {
        SharedBombBody* data = nullptr;
        // 遍历容器，寻找炸弹名字对应的静态资源
        for (auto item : m_bodyMap)
        {
            if (item.first == name)
            {
                // 找到了
                data = item.second;
                std::cout << "正在复用 <" << name << ">..." << std::endl;
                break;
            }
        }
        // 当炸弹名字没找到时
        if (data == nullptr)
        {
            data = new SharedBombBody(name);
            std::cout << "正在创建 <" << name << ">..." << std::endl;
            m_bodyMap.insert(std::make_pair(name, data));
        }
        return data;
    }
    ~BombBodyFactory()
    {
        for (auto item : m_bodyMap)
        {
            delete item.second;
        }
    }
private:
    std::map<std::string, SharedBombBody*> m_bodyMap;
};

// 发射炮弹
class LaunchBomb
{
public:
    LaunchBomb(FlyweightBody* body) : m_bomb(body) {}
    int getX()
    {
        return m_x;
    }
    int getY()
    {
        return m_y;
    }
    void setSpeed(int speed)
    {
        m_speed = speed;
    }
    int getSpeed()
    {
        return m_speed;
    }
    void move(int x, int y)
    {
        m_x = x;
        m_y = y;
        m_bomb->move(m_x, m_y, m_speed);
        draw();
    }
    void draw()
    {
        m_bomb->draw(m_x, m_y);
    }

private:
    int m_x = 0;
    int m_y = 0;
    int m_speed = 100;
    FlyweightBody* m_bomb = nullptr;
};

int main()
{
    // 发射炮弹
    BombBodyFactory* factory = new BombBodyFactory; // 定义享元工厂
    std::vector<LaunchBomb*> ballList;
    std::vector<std::string> namelist = { "撒旦-1", "撒旦-1", "撒旦-2", "撒旦-2", "撒旦-2", "撒旦-3"};
    for (auto name : namelist)
    {
        int x = 0, y = 0;
        LaunchBomb* ball = new LaunchBomb(factory->getSharedData(name));    // 在享元工厂中制造炸弹，然后把炸弹放到发射类中
        for (int i = 0; i < 3; ++i)
        {
            x += rand() % 100;
            y += rand() % 50;
            ball->move(x, y);
        }
        std::cout << "=========================" << std::endl;
        ballList.push_back(ball);
    }

    // 彩蛋
    UniqueBomb* unique = new UniqueBomb("大彩蛋");
    LaunchBomb* bomb = new LaunchBomb(unique);
    int x = 0, y = 0;
    for (int i = 0; i < 3; ++i)
    {
        x += rand() % 100;
        y += rand() % 50;
        bomb->move(x, y);
    }

    // 清理资源
    for (auto ball : ballList)
    {
        delete ball;
    }
    delete factory;
    delete unique;
    delete bomb;
    return 0;
}
