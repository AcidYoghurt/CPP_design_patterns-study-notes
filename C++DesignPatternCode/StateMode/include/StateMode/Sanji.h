#pragma once
#include "State.h"

class Sanji
{
public:
    Sanji()
    {
        m_state = new ForenoonState;
    }

    ~Sanji()
    {
        delete m_state;
    }

    // 工作函数，在不同的时间状态下，工作的内容也不同
    void working()
    {
        m_state->working(this);
    }

    // 设置山治当前的状态
    void setState(AbstractState* state)
    {
        if (m_state != nullptr)
        {
            delete m_state;
        }
        m_state = state;
    }

    // 设置当前的时间
    void setClock(int time)
    {
        m_clock = time;
    }

    // 得到当前的时间
    int getClock()
    {
        return m_clock;
    }
private:
    int m_clock = 0;                    // 时钟，描述一天中当前这个时刻的时间点
    AbstractState* m_state = nullptr;   // 状态指针，保存当前描述山治状态的对象
};
