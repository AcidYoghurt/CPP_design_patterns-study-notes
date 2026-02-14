
#include <iostream>

// 抽象通信类
class Communication
{
public:
    virtual void communicate() = 0; //通话
    virtual ~Communication() = default;
};

// 讲话的人
class Speaker : public Communication
{
public:
    void communicate() override
    {
        std::cout << "开始说话..." << std::endl;
        std::cout << "通话时发生了一些列的表情变化..." << std::endl;
    }
};

// 电话虫
class DenDenMushi : public Communication
{
public:
    DenDenMushi(Communication* speaker)
    {
        m_isStart = true;
        m_speaker = speaker;
    }
    ~DenDenMushi() override
    {
        if (m_speaker != nullptr)
        {
            delete m_speaker;
        }
    }
    // 判断是否已经开始通话了（增加控制逻辑）
    bool isStart()
    {
        return m_isStart;
    }

    // 通信
    void communicate() override
    {
        if (isStart())
        {
            // 得到通话者语言和表情信息, 并加以模仿
            std::cout << "电话虫开始实时模仿通话者的语言和表情..." << std::endl;
            m_speaker->communicate();
        }
    }
private:
    bool m_isStart = false;
    Communication* m_speaker = nullptr;
};

int main()
{
    // 直接交流
    Communication* speaker = new Speaker;
    speaker->communicate();
    delete speaker;

    std::cout << "===================================" << std::endl;

    // 使用电话虫
    Communication* speaker_2 = new Speaker();
    Communication* den_den_mushi = new DenDenMushi(speaker_2);
    den_den_mushi->communicate();
    delete den_den_mushi;

    return 0;
}
