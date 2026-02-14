#pragma once

// 声明山治类
class Sanji;

// 抽象状态类
class AbstractState
{
public:
    // 工作函数，在什么状态下做什么工作
    virtual void working(Sanji* sanji) = 0;
    virtual ~AbstractState() {}
};

/*
 * 具体的状态类
*/
// 上午状态
class ForenoonState : public AbstractState
{
public:
    void working(Sanji* sanji) override;
};

// 中午状态
class NoonState : public AbstractState
{
public:
    void working(Sanji* sanji) override;
};

// 下午状态
class AfternoonState : public AbstractState
{
public:
    void working(Sanji* sanji) override;
};

// 晚上状态
class EveningState : public AbstractState
{
public:
    void working(Sanji* sanji) override;
};
