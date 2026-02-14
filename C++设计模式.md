# 面向对象编程

> [!IMPORTANT] 
>
> `面向对象编程`：就是先要把`属性`和`行为`剥离出来，剥离出来之后看看它属于谁，然后再基于这个行为属性去定义一个类，这个类就是若干个行为和属性的抽象

## 面向对象编程的思路

1. **识别对象**
   - 先观察问题域（要解决的问题场景），找到其中的“对象”。
   - 对象通常是现实世界中的事物或概念，比如：学生、汽车、订单。
2. **剥离属性和行为**
   - **属性（state）**：对象的静态特征，比如学生的姓名、年龄、学号。
   - **行为（method）**：对象的动态动作，比如学生的“选课”、“提交作业”。
3. **归属关系**
   - 把属性和行为归属到合适的对象上。
   - 比如“速度”属于汽车，而不是司机；“吃饭”属于人，而不是餐桌。
4. **定义类**
   - 类就是对象的抽象，把同类对象的共同属性和行为提炼出来。
   - 例如：`class Student { name; age; study(); submitHomework(); }`
5. **实例化对象**
   - 类只是蓝图，真正使用时要创建对象（实例）。
   - 比如：`Student s1 = new Student("张三", 20);`



# 类图及代码中的对应关系

## 泛化（继承）

![img](./assets/0ad8ac7dbf0fa65e0acf6f3f5e6a1711.png)

![img](./assets/21a5852714888452d4f77a7ce0186b38.png)

```c++
class Base {};

class Derived : public Base {};
```



## 实现

![img](./assets/b2b442c53a7bdf8e112c03b7d3e084be.png)

![img](./assets/a8af6212d347d568b75b00a056ebecd3.png)

- 抽象类：

  ```c++
  class Interface
  {
  public:
      virtual void func() = 0;
  };
  ```

- 实现抽象类的具体类：

  ```c++
  class Impl : public Interface {};
  ```



## 聚合

- 部分可以离开整体单独存在

![聚合关系的表达](./assets/29ef55cee991b61e521a1a2252697911.png)

![聚合的实例](./assets/55c59ee9c7215423a0f967e25b985dc2.png)

```c++
class A
{
    B* b;   // A类 不负责 B类实例对象 的 生命周期
};
```



## 组合

- 部分不能离开整体单独存在

![组合关系的表达](./assets/665f21a87a37854aacd9eaf67b2049b1.png)

![组合的实例](./assets/588f77a6d228f8e57ed44843e99ca29e.png)

```c++
class A
{
    B b;     // 成员对象，B类实例对象 的生命周期归 A类 管理
};
```



## 依赖

- 一个类需要另外一个类的协助
- `依赖`的含义：临时用一下你
  - 不保存对象
  - 不长期持有
  - 用完就没

![依赖关系的表达](./assets/d34ed841df96e396ddc777fe9671ec37.png)

![依赖的实例](./assets/f7d7734f64ede9f587cf04725a315b57.png)

```c++
// 在函数中传入B类的实例对象(也可以是指针)
void func(B b);
```



## 关联

- `关联`的含义：我长期认识你

  - 成员变量里有你

  - 对象生命周期里一直存在关系

![关联关系的表达](./assets/676fcf46114c98c05aecb043e75297b8.png)

![关联的实例](./assets/c4725e3b49ce15672f178e29652ef4db.png)

```c++
class A 
{
    B* b;   // 关联关系（可以是指针也可以不是指针）
};
```

> [!IMPORTANT]
>
> 怎么在**代码**中区分`组合`和`关联`？
>
> - `组合`：**A 拥有 B**。在A类中管理B类实例对象的生命周期
> - `关联`：**A 只是使用 B，不拥有 B**。在A类中部管理B类实例对象的生命周期



# 设计模式的三大原则

## 单一职责原则

> [!NOTE]
>
> 我们在设计类的时候，应该要让类的功能尽可能单一。因为类的定义是`一组`相关的**属性**和**行为**的集合。我们在一个类应该只维护一组行为，而不是把这个类变为一个万能的类。在写程序的时候是不能够有万能类或者是万能函数。

C++面向对象三大特性之一的`封装`指的就是将**单一事物**抽象出来组合成**一个类**，所以我们在设计类的时候每个类中处理的是单一事物而不是某些事物的集合。

设计模式中所谓的`单一职责原则`，就是**对一个类**而言，应该**仅有一个引起它变化的原因**，其实就是将这个类所承担的`职责`**单一化**。

如果一个类承担的职责过多，就等于把这些职责耦合到了一起，一个职责的变化可能会削弱或者抑制这个类完成其他职责的能力。这种耦合会导致设计变得脆弱，当变化发生时，设计会遭受到意想不到的破坏。



## 开放封闭原则

`开放-封闭原则`说的是软件实体（类、模块、函数等）**可以扩展**，但是**不可以修改**。也就是说**对于扩展是开放的，对于修改是封闭的**。

该原则是程序设计的一种`理想模式`，在很多情况下无法做到完全的封闭。但是作为设计人员，应该能够对自己设计的模块在哪些位置产生何种变化了然于胸，因此**需要在这些位置创建抽象类来隔离以后发生的这些同类变化**（其实就是对多态的应用，创建新的子类并重写父类虚函数，用以更新处理动作）。

> [!NOTE]
>
> 此处的抽象类，其实并不等价与C++中完全意义上是抽象类（需要有纯虚函数），这里所说的抽象类只需要包含虚函数（纯虚函或非纯虚函数）能够实现多态即可。



## 依赖倒转原则

关于依赖倒转原则，对应的是**两条非常抽象的描述**：

- `高层模块`不应该**依赖**`低层模块`，两个都应该依赖`抽象`。
- `抽象`不应该依赖`细节`，`细节`应该依赖`抽象`。



先用人话解释一下这两句话中的一些抽象概念：

- `高层模块`：可以理解为**上层应用**，就是业务层的实现**（例如调用Mysql数据库的API的业务逻辑代码）**
- `低层模块`：可以理解为**底层接口**，比如封装好的API、动态库等**（例如Mysql数据库已经写好的调用数据库的API）**
- `抽象`：指的就是**抽象类**或者**接口**，在C++中没有接口，只有抽象类



先举一个**高层模块依赖低层模块**的例子：

- 大聪明的项目组接了一个新项目，

- 低层使用的是 `MySql` 的数据库接口，高层基于这套接口对数据库表进行了添删查改，实现了对业务层数据的处理。

  ```mermaid
  classDiagram
  direction LR
  
  class HighLevelModule["高层模块"]
  class MySqlDB["MySql数据库(低层模块)"]
  
  HighLevelModule ..> MySqlDB
  ```

- 而后由于某些原因，要存储到数据库的数据量暴增，所以更换了 `Oracle`数据库，
  由于低层的数据库接口变了，高层代码的数据库操作部分是直接调用了低层的接口，因此也需要进行对应的修改，无法实现对高层代码的直接复用，大聪明欲哭无泪。

  ```mermaid
  classDiagram
  direction LR
  
  class HighLevelModule["高层模块"]
  class OracleDB["Oracle数据库(低层模块)"]
  
  HighLevelModule ..> OracleDB
  ```



通过上面的例子可以得知，当依赖的**低层模块**变了就会**牵一发而动全身**，如果这样设计项目架构，对于程序猿来说，其工作量无疑是很重的。

```mermaid
classDiagram
direction LR

class HighLevelModule["高层模块"]
class LowLevelModule["低层模块"]

HighLevelModule ..> LowLevelModule
```

👇

如果要搞明白这个案例的解决方案以及抽象和细节之间的依赖关系，需要先了解另一个原则 — `里氏代换原则`。

### 里氏代换原则

- 所谓的`里氏代换原则`就是**子类类型**必须能够**替换掉**它们的**父类类型**。
- 满足`里氏代换原则`所需要的条件：
  1. **继承**
  2. **子类继承的所有父类的属性和方法对于子类来说都是合理的**

- 举个例子：

  - 比如，对于**哺乳动物**来说都是**胎生**，但是有一种特殊的存在就是**鸭嘴兽**，它虽然是哺乳动物，但是是卵生。

    如果我们设计了两个类：`哺乳动物类`和`鸭嘴兽类`，此时能够让**鸭嘴兽类继承哺乳动物类**吗？

    👉**不能！**因为如果我们这么做了，鸭嘴兽就继承了胎生属性，这个属性和它自身的情况是不匹配的。

    👉如果想要遵循`里氏代换原则`，我们就不能让着两个类有继承关系。

  - 如果我们创建了其它 的**胎生的哺乳动物类**，那么它们是**可以继承哺乳动物**这个类的，在实际应用中就可以使用子类替换掉父类，同时功能也不会受到影响，**父类实现了复用，子类也能在父类的基础上增加新的行为**，这个就是`里氏代换原则`。

  - 上面在讲`依赖倒转原则`的时候说过，`抽象不应该依赖细节，细节应该依赖抽象`。

    也就意味着我们应该对细节进行封装，在C++中就是将细节放到一个抽象类中。

    在这个例子中，每个细节就相当于是**哺乳动物的一个特性（如哺乳）**，这样一来这个`抽象的哺乳动物类`就成了项目架构中**高层模块**和**低层模块**的桥梁，将二者整合到一起。

  ```mermaid
  classDiagram
  direction LR
  
  class HighLevelModule["高层模块"]
  class AbstractClass["抽象的哺乳动物类"]
  class LowLevelModule["低层模块"]
  
  HighLevelModule ..> AbstractClass
  AbstractClass <|-- LowLevelModule
  ```

  

### 总结依赖倒转原则

- `抽象类`中提供的接口是**固定不变**的

- **`低层模块`是`抽象类`的子类**，继承了抽象类的接口，并且可以重写这些接口的行为

- `高层模块`想要实现某些功能，**调用的是`抽象类`中的函数接口**，并且是通过**抽象类的父类指针引用其子类的实例对象**（用子类类型替换父类类型），这样就实现了**`多态`**。

  ```mermaid
  classDiagram
  direction LR
  
  class HighLevelModule["高层模块"]
  class AbstractClass["抽象类"]
  class LowLevelModule["低层模块"]
  
  HighLevelModule ..> AbstractClass
  AbstractClass <|-- LowLevelModule
  ```



# 创建型模式

## 单例模式

> [!IMPORTANT]
>
> - 在一个项目中，全局范围内，某个`类的实例`**有且仅有一个**，通过这个**唯一实例**向其他模块提供**数据的全局访问**，这种模式就叫单例模式。
>
> - 单例模式的典型应用就是`任务队列`（先进先出）。
>
> ![单例模式](./assets/singleton.png)



### 独生子女

- `独生子女`：如果使用单例模式，要保证这个**类的实例有且仅有一个**，也就是说这个对象是独生子女

- 我们必须**采取一系列的防护措施**来保证**只有一个独生子女**（相当于给这个类做“绝育手术”）。涉及**一个类多对象**操作的函数有以下几个：

  - `构造函数`：创建一个新的对象

  - `拷贝构造函数`：根据已有对象拷贝出一个新的对象

  - `拷贝赋值操作符重载函数`：两个对象之间的赋值

- 为了把**一个类可以实例化多个对象的路**堵死，可以做如下处理：

  - `构造函数`私有化，**在类内部只调用一次**，这个是可控的。
    - 由于使用者在类外部不能使用构造函数，所以在**类内部**创建的这个**唯一的对象**必须是**静态**的，这样就可以通过类名来访问了，为了不破坏类的封装，我们都会把这个静态对象的访问权限设置为私有的。
    - 在类中只有它的静态成员函数才能访问其静态成员变量，所以可以给这个单例类提供一个静态函数用于得到这个静态的单例对象。

  - `拷贝构造函数`私有化**(写在private里)** 或者 禁用**(使用 构造函数=delete，表示彻底禁止拷贝赋值，任何地方用都会编译失败)**

  - `拷贝赋值操作符重载函数`私有化或者禁用**（从单例的语义上讲这个函数已经毫无意义，所以在类中不再提供这样一个函数，故将它也一并处理一下）**

- 于是一个**简单的单例模式**：

  ```c++
  #include <iostream>
  
  class TaskQueue
  {
  public:
      // 注意：同一种构造函数只能有一个
      // = delete：代表函数禁用，任何地方用都会编译失败
      // TaskQueue() = delete;
      TaskQueue(const TaskQueue& t) = delete;
      TaskQueue& operator=(const TaskQueue& t) =delete;
  
      // 静态方法，只能通过类名访问
      // 得到 TaskQueue 的实例对象
      static TaskQueue* getInstance()
      {
          return m_taskQ;
      }
  
      void print()
      {
          std::cout<<"我是单例对象的一个成员函数..."<<std::endl;
      }
  private:
      // = default：使用默认的构造函数
      TaskQueue() =default;
      // TaskQueue(const TaskQueue& t) = default;
      // TaskQueue& operator=(const TaskQueue& t) =default;
  
      // 因为只能通过类名访问静态属性或方法
      // 所以只能声明一个静态变量，这个就是TaskQueue类的实例
      static TaskQueue* m_taskQ;
  };
  // 静态成员变量不能够在类内初始化，只能在外部初始化
  TaskQueue* TaskQueue::m_taskQ = new TaskQueue();
  
  int main()
  {
      // 这里只是获取TaskQueue类的实例，而不是构造一个实例
      TaskQueue* taskQ = TaskQueue::getInstance();
      taskQ->print();
  }
  ```


- 在实现一个**单例模式的类**的时候，有**两种处理模式**：
  - `饿汉模式`
  - `懒汉模式`



### 单例模式1：饿汉模式

`饿汉模式`就是在**类加载的时候立刻进行实例化**，这样就得到了一个唯一的可用对象。关于这个饿汉模式的类的定义如下:

```c++
// 饿汉模式
class TaskQueue
{
public:
    // = delete 代表函数禁用, 也可以将其访问权限设置为私有
    TaskQueue(const TaskQueue& obj) = delete;
    TaskQueue& operator=(const TaskQueue& obj) = delete;
    static TaskQueue* getInstance()
    {
        return m_taskQ;
    }
private:
    TaskQueue() = default;
    static TaskQueue* m_taskQ;
};
// 静态成员初始化放到类外部处理
TaskQueue* TaskQueue::m_taskQ = new TaskQueue();

int main()
{
    TaskQueue* obj = TaskQueue::getInstance();
}
```

> [!IMPORTANT]
>
> **注意事项**：类的静态成员变量必须在`类的内部`**声明**，在`类的外部`进行**初始化**



### 单例模式2：懒汉模式

> `懒汉模式`是在类加载的时候**不去创建**这个**唯一的实例**，而是在**需要使用**的时候再进行实例化。

#### 懒汉模式的定义

```c++
// 懒汉模式
class TaskQueue
{
public:
    // = delete 代表函数禁用, 也可以将其访问权限设置为私有
    TaskQueue(const TaskQueue& obj) = delete;
    TaskQueue& operator=(const TaskQueue& obj) = delete;
    
    // 获得实例
    static TaskQueue* getInstance()
    {
        if(m_taskQ == nullptr)
        {
            m_taskQ = new TaskQueue();
        }
        return m_taskQ;
    }
private:
    TaskQueue() = default;
    static TaskQueue* m_taskQ;
};
// m_taskQ声明了但是没有创建实例
TaskQueue* TaskQueue::m_taskQ = nullptr;
```

但是懒汉模式会有问题：在调用`getInstance()函数`获取单例对象的时候

- **单线程**情况：没有什么问题

- **多线程**情况：调用这个函数去访问单例对象就有问题了。

  假设有**三个线程**同时执行了`getInstance()函数`，在这个函数内部**每个线程都会new出一个实例对象**。此时，这个任务队列类的实例对象不是一个而是3个，很显然这与单例模式的定义是相悖的。

  > 解释：因为`getInstance()函数`不是`原子操作`，而且是`并发`执行，那么就有可能多个线程同时判断m_taskQ为null，从而导致创建了3个m_taskQ`【操作系统知识】`



#### 线程安全问题

##### 双重检查锁定

- 对于`饿汉模式`是没有**线程安全问题**的，在这种模式下访问单例对象的时候，这个对象已经被创建出来了。

- 要解决`懒汉模式`的**线程安全问题**，最常用的解决方案就是使用**互斥锁**。可以将创建单例对象的代码使用互斥锁锁住，处理代码如下：

  ```c++
  class TaskQueue
  {
  public:
      // = delete 代表函数禁用, 也可以将其访问权限设置为私有
      TaskQueue(const TaskQueue& obj) = delete;
      TaskQueue& operator=(const TaskQueue& obj) = delete;
      
      // 获取实例对象函数
      static TaskQueue* getInstance()
      {
          m_mutex.lock();		// 上锁
          if (m_taskQ == nullptr)
          {
              m_taskQ = new TaskQueue();
          }
          m_mutex.unlock();	// 解锁
          return m_taskQ;
      }
  private:
      TaskQueue() = default;
      static TaskQueue* m_taskQ;
      static mutex m_mutex;
  };
  
  TaskQueue* TaskQueue::m_taskQ = nullptr;
  mutex TaskQueue::m_mutex;	// 互斥锁，保证资源互斥访问
  ```

- 但是上面代码有一个问题：

  - 我们所需要的`原子操作`是：

    ```c++
    m_mutex.lock();		// 上锁
    if (m_taskQ == nullptr)
    {
        m_taskQ = new TaskQueue();
    }
    m_mutex.unlock();	// 解锁
    ```

  - 我们无论是**创建m_taskQ**还是**读取m_taskQ**，都需要先经过锁和释放锁操作。

  - 也就意味着不论有多少个线程，**同时执行这个代码块的线程只能是一个**（相当于是严重限行了，在重负载情况下，可能导致响应缓慢）


- 所以我们可以将代码再优化一下：

  ```c++
  class TaskQueue
  {
  public:
      // = delete 代表函数禁用, 也可以将其访问权限设置为私有
      TaskQueue(const TaskQueue& obj) = delete;
      TaskQueue& operator=(const TaskQueue& obj) = delete;
      static TaskQueue* getInstance()
      {
          if (m_taskQ == nullptr)	// 一重判断
          {
              m_mutex.lock();
              if (m_taskQ == nullptr)	//二重判断（这是原子操作的一部分）
              {
                  m_taskQ = new TaskQueue();
              }
              m_mutex.unlock();
          }
          return m_taskQ;
      }
  private:
      TaskQueue() = default;
      static TaskQueue* m_taskQ;
      static mutex m_mutex;
  };
  TaskQueue* TaskQueue::m_taskQ = nullptr;
  mutex TaskQueue::m_mutex;
  ```

- **思考**🤔：为什么不能这样写？

  ```c++
  if (m_taskQ == nullptr)
  {
      m_mutex.lock();
      m_taskQ = new TaskQueue();
      m_mutex.unlock();
  }
  ```

- 其实这样写，`mutex(互斥锁)`就失去了任何作用。因为if函数没有上锁，导致多线程情况下执行`if函数`都有可能判断m_taskQ为空

> [!IMPORTANT]
>
> **两个嵌套的if** 来判断**单例对象**是否为空的操作就叫做`双重检查锁定`



##### 双重检查锁定的问题

- 假设有两个线程A、B，当线程A 执行到**第8行**时在线程A中 **`TaskQueue实例对象`被创建**，并**赋值给 `m_taskQ`**。

  ```c++
  static TaskQueue* getInstance()
  {
      if (m_taskQ == nullptr)				// 第3行
      {
          m_mutex.lock();
          if (m_taskQ == nullptr)
          {
              m_taskQ = new TaskQueue();	// 第8行
          }
          m_mutex.unlock();
      }
      return m_taskQ;
  }
  ```

- 但是实际上 `m_taskQ = new TaskQueue;` 在执行过程中对应的**机器指令**可能会**被重新排序**。正常过程如下：

  - 第一步：分配内存用于保存 TaskQueue 对象。

  - 第二步：在分配的内存中构造一个 TaskQueue 对象（初始化内存）。

  - 第三步：使用 m_taskQ 指针指向分配的内存。

- 但是被重新排序以后**执行顺序**可能会变成这样：

  - 第一步：分配内存用于保存 TaskQueue 对象。

  - 第二步：使用 m_taskQ 指针指向分配的内存。

  - 第三步：在分配的内存中构造一个 TaskQueue 对象（初始化内存）。

- 这样重排序并不影响单线程的执行结果，但是在多线程中就会出问题。

  - 如果线程A按照第二种顺序执行机器指令，执行完前两步之后失去CPU时间片被挂起了

  - 此时线程B在第3行处进行指针判断的时候`m_taskQ指针`是**不为空**的，但这个指针指向的内存却没有被初始化，

    所以B直接执行了`return m_taskQ;`，但这个`m_taskQ`是一个**没有被初始化的队列对象**。



###### 使用原子变量解决【难】

> [!NOTE]
>
> `原子变量`保证在特定内存序约束下，某些“读写操作”在多线程中不会被重排序、并且对其他线程可见。

- 在`C++11`中引入了`原子变量atomic`，通过原子变量可以实现一种**更安全的懒汉模式的单例**，代码如下：

  ```c++
  class TaskQueue
  {
  public:
      // = delete 代表函数禁用, 也可以将其访问权限设置为私有
      TaskQueue(const TaskQueue& obj) = delete;
      TaskQueue& operator=(const TaskQueue& obj) = delete;
      
      static TaskQueue* getInstance()
      {
          TaskQueue* queue = m_taskQ.load();  
          if (queue == nullptr)
          {
              m_mutex.lock();
              queue = m_taskQ.load();
              if (queue == nullptr)
              {
                  queue = new TaskQueue;
                  m_taskQ.store(queue);
              }
              m_mutex.unlock();
          }
          return queue;
      }
  
      void print()
      {
          cout << "hello, world!!!" << endl;
      }
  private:
      TaskQueue() = default;
      static atomic<TaskQueue*> m_taskQ;
      static mutex m_mutex;	// 因为getInstance()是静态的，所以只能访问静态成员
  };
  atomic<TaskQueue*> TaskQueue::m_taskQ;
  mutex TaskQueue::m_mutex;
  
  int main()
  {
      TaskQueue* queue = TaskQueue::getInstance();
      queue->print();
      return 0;
  }
  ```

- 上面代码中使用`原子变量atomic`的`store()方法`来存储单例对象，使用`load()`方法来加载单例对象。在原子变量中这两个函数在处理指令的时候默认的原子顺序是`memory_order_seq_cst（顺序原子操作 - sequentially consistent）`，使用顺序约束原子操作库，整个函数执行都将保证**顺序执行**，并且不会出现**数据竞态（data races）**，不足之处就是使用这种方法实现的懒汉模式的单例执行效率更低一些。



###### 使用局部静态变量解决【简单】

>[!IMPORTANT]
>
>`局部静态变量`
>
>- `局部静态变量` ≠ `类的静态成员变量`，不需要**在类外初始化**
>
>- **作用域：函数内部**
>
>  **生命周期：整个程序(所有静态变量都一样)**
>
>  **初始化：第一次执行到这里时**

```c++
class TaskQueue
{
public:
    // = delete 代表函数禁用, 也可以将其访问权限设置为私有
    TaskQueue(const TaskQueue& obj) = delete;
    TaskQueue& operator=(const TaskQueue& obj) = delete;
    static TaskQueue* getInstance()
    {
        static TaskQueue taskQ;	// 第9行
        return &taskQ;			// 第10行
    }
    void print()
    {
        cout << "hello, world!!!" << endl;
    }

private:
    TaskQueue() = default;
};

int main()
{
    TaskQueue* queue = TaskQueue::getInstance();
    queue->print();
    return 0;
}
```

在程序的 **第9,10行** 定义了一个`静态局部TaskQueue对象`，并且将这个对象作为了唯一的单例实例。

使用这种方式之所以是`线程安全`的，是因为在`C++11标准`中有如下规定，并且这个操作是在`编译`时由编译器保证的：

> 如果指令逻辑进入一个未被初始化的声明变量，所有`并发执行`应当等待该变量完成初始化。



### 懒汉模式和饿汉模式的区别

> [!IMPORTANT]
>
> - `懒汉模式`的缺点是在创建实例对象的时候有安全问题，但这样可以减少内存的浪费（如果用不到就不去申请内存了）。
>
> - `饿汉模式`则相反，在我们不需要这个实例对象的时候，它已经被创建出来，占用了一块内存。对于现在的计算机而言，内存容量都是足够大的，这个缺陷可以被无视。



### 实现一个任务队列（使用饿汉模式）

```c++
#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
using namespace std;

class TaskQueue
{
public:
    // = delete 代表函数禁用, 也可以将其访问权限设置为私有
    TaskQueue(const TaskQueue& obj) = delete;
    TaskQueue& operator=(const TaskQueue& obj) = delete;

    // 获取类的实例对象
    static TaskQueue* getInstance()
    {
        return &m_obj;
    }

    // 任务队列是否为空
    bool isEmpty()
    {
        lock_guard<mutex> locker(m_mutex);
        bool flag = m_taskQ.empty();
        return flag;
    }

    // 添加任务
    void addTask(int data)
    {
        lock_guard<mutex> locker(m_mutex);
        m_taskQ.push(data);
    }

    // 取出一个任务
    int takeTask()
    {
        lock_guard<mutex> locker(m_mutex);
        if (!m_taskQ.empty())
        {
            return m_taskQ.front();
        }
        return -1;
    }

    // 删除一个任务
    bool popTask()
    {
        lock_guard<mutex> locker(m_mutex);
        if (!m_taskQ.empty())
        {
            m_taskQ.pop();
            return true;
        }
        return false;
    }
private:
    TaskQueue() = default;
    static TaskQueue m_obj;
    queue<int> m_taskQ;
    mutex m_mutex;
};
TaskQueue TaskQueue::m_obj;

int main()
{
    // 生产者线程
    thread t1([](){
        TaskQueue* taskQ = TaskQueue::getInstance();
        for (int i = 0; i < 10; ++i)
        {
            taskQ->addTask(i + 100);
            cout << "+++push task: " << i + 100 << ", threadID: "<< this_thread::get_id() << endl;
            this_thread::sleep_for(chrono::milliseconds(500));
        }
    });

    // 消费者线程
    thread t2([]() {
        TaskQueue* taskQ = TaskQueue::getInstance();
        this_thread::sleep_for(chrono::milliseconds(100));
        while (!taskQ->isEmpty())
        {
            int data = taskQ->takeTask();
            cout << "---take task: " << data << ", threadID: "<< this_thread::get_id() << endl;
            taskQ->popTask();
            this_thread::sleep_for(chrono::seconds(1));
        }
    });
    
    t1.join();
    t2.join();
}
```





## 简单工厂模式

### 简单工厂模式的类图

- `AbstractSmile`：抽象的恶魔果实类
- `SheepSmile`, `LionSmile`, `BatSmile`: 继承了抽象的恶魔果实类的具体子类
- `SmileFactory`: 简单工厂类
- `Type`: 枚举，用于简单工厂类的 **工厂函数**

```mermaid
classDiagram

class SheepSmile {
	+ transform() void
	+ ability() void
}
class LionSmile{
	+ transform() void
	+ ability() void
}
class BatSmile{
	+ transform() void
	+ ability() void
}
class AbstractSmile{
	+ transform() void
	+ ability() void
	+ ~AbstractSmile()
}

class SmileFactory{
	+ createSmile(type: Type) AbstractSmile*
}

class Type {
  <<enumeration>>
  SHEEP
  LION
  BAT
}

SheepSmile --|> AbstractSmile
LionSmile --|> AbstractSmile
BatSmile --|> AbstractSmile

AbstractSmile <.. SmileFactory
SmileFactory ..> Type

```



### 简单工厂模式的实现

> [!IMPORTANT]
>
> `虚析构函数`
>
> - 如果通过**「基类指针」**删除**「派生类对象」**，**基类析构函数**必须是**虚函数**。
> - 析构函数不是虚函数时，delete 看的是**“指针类型”**，不是**“对象真实类型”**。也就是说当我创建了 **一个父类指针，指向了子类对象**，那么如果父类的析构函数不是虚函数时，当我调用`delete 父类指针`，那么程序只会析构子类对象中的父类的数据，而不会析构子类对象特有的数据

```c++
#include <iostream>

// 产品类的父类 - 人造恶魔果实
class AbstractSmile
{
public:
    /*
        因为我们要实现的是多态
        多态是要父类指针指向子类对象
        当我们要析构这个对象时，就需要使用： delete 父类指针
        如果我们不提供父类的虚析构函数，当我们执行delete时，释放的是子类对象的父类拥有的数据，子类独有的东西不会被析构
    */
    virtual ~AbstractSmile() = default;
    virtual void transform() = 0;
    virtual void ability() = 0;
};

// 子类：人造恶魔果实· 绵羊形态
class SheepSmile : public AbstractSmile
{
public:
    ~SheepSmile() override = default;
    void transform()
    {
        std::cout << "变成人兽 -- 山羊人形态..." << std::endl;
    }
    void ability()
    {
        std::cout << "将手臂变成绵羊角的招式 -- 巨羊角" << std::endl;
    }
};

// 子类：人造恶魔果实· 狮子形态
class LionSmile : public AbstractSmile
{
public:
    ~LionSmile() override = default;
    void transform() override
    {
        std::cout << "变成人兽 -- 狮子人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "火遁· 豪火球之术..." << std::endl;
    }
};

// 子类：人造恶魔果实· 蝙蝠形态
class BatSmile : public AbstractSmile
{
public:
    ~BatSmile() override = default;
    void transform() override
    {
        std::cout << "变成人兽 -- 蝙蝠人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "声纳引箭之万剑归宗..." << std::endl;
    }
};

// 定义工厂类
// 简单工厂模式中，工厂类只有一个
enum class Type:char{Sheep,Lion,Bat};

class SmileFactory
{
public:
    AbstractSmile* createSmile(Type type)
    {
        AbstractSmile* ptr = nullptr;
        switch (type)
        {
        case Type::Sheep:
            ptr = new SheepSmile();
            break;
        case Type::Lion:
            ptr = new LionSmile();
            break;
        case Type::Bat:
            ptr = new BatSmile();
            break;
        default:
            std::cout<<"输入值非法！"<<std::endl;
            break;
        }
        return ptr;
    }
};

int main()
{
    SmileFactory* factory = new SmileFactory();
    AbstractSmile* obj = factory->createSmile(Type::Lion);
    obj->transform();
    obj->ability();

    // 释放资源
    delete obj;
    delete factory;

    return 0;
}
```



## 工厂模式

- **`简单工厂模式`的缺点？**

  - 在上面简单工厂模式的例子中，我们实现了用一个简单工厂创建3个子类。
  - 那么，当我要增加100个子类时，对于`简单工厂模式`中的`工厂类`，我们就需要在`工厂函数`的`switch语句`中添加更多的`case`，很明显这违背了`封闭`原则，也就意味着需要基于`开放`原则来解决这个问题。

  - 这就违反了`设计模式`中的`开放封闭原则`

- **为什么使用`工厂模式`？**

  使用工厂模式可以很完美的解决上述的问题，**`简单工厂模式`是只有一个工厂类**，而**`工厂模式`是有很多的工厂类**：

  - 一个`基类`，包含一个`虚工厂函数`，用于实现**多态**。
  - 多个`子类`，重写父类的工厂函数。**每个子工厂类负责生产一种恶魔果实**，这相当于再次解耦，将工厂类的职责再次拆分、细化，如果要生产新品种的恶魔果实，那么只需要添加对应的工厂类，无需修改原有的代码。

> [!NOTE]
>
> `工厂模式`就是一个工厂只生产一种产品



### 工厂模式的类图

- `AbstractSmile`：抽象的恶魔果实类
- `SheepSmile`, `LionSmile`, `BatSmile`: 继承了抽象的恶魔果实类的具体子类
- `AbstractFactory`: 工厂模式类
- `SheepFactory`, `LionFactory`, `BatFactory`: 继承了抽象工厂类的具体子类，**一个具体的工厂只生产一个具体的恶魔果实类**

```mermaid
classDiagram

class SheepSmile {
	+ transform() void
	+ ability() void
}
class LionSmile{
	+ transform() void
	+ ability() void
}
class BatSmile{
	+ transform() void
	+ ability() void
}
class AbstractSmile{
	+ transform() void=0
	+ ability() void=0
	+ ~AbstractSmile()
}

class AbstractFactory{
	+ createSmile() AbstractSmile*=0
	+ ~AbstractFactory()
}
class SheepFactory{
	+ createSmile() AbstractSmile*
}
class LionFactory{
	+ createSmile() AbstractSmile*
}
class BatFactory{
	+ createSmile() AbstractSmile*
}


SheepSmile --|> AbstractSmile
LionSmile --|> AbstractSmile
BatSmile --|> AbstractSmile

AbstractSmile <.. AbstractFactory

AbstractFactory <|-- SheepFactory
AbstractFactory <|-- LionFactory
AbstractFactory <|-- BatFactory

```



### 工厂模式的代码实现

```c++
#include <iostream>

// 人造恶魔果实父类 - 人造恶魔果实
class AbstractSmile
{
public:
    virtual void transform() = 0;
    virtual void ability() = 0;

    /*
    因为我们要实现的是多态
    多态是要父类指针指向子类对象
    当我们要析构这个对象时，就需要使用： delete 父类指针
    如果我们不提供父类的虚析构函数，当我们执行delete时，释放的是子类对象的父类拥有的数据，子类独有的东西不会被析构
*/
    virtual ~AbstractSmile() = default;
};

// 人造恶魔果实子类：人造恶魔果实· 绵羊形态
class SheepSmile : public AbstractSmile
{
public:
    void transform()
    {
        std::cout << "变成人兽 -- 山羊人形态..." << std::endl;
    }
    void ability()
    {
        std::cout << "将手臂变成绵羊角的招式 -- 巨羊角" << std::endl;
    }
    ~SheepSmile() override = default;
};

// 人造恶魔果实子类：人造恶魔果实· 狮子形态
class LionSmile : public AbstractSmile
{
public:
    void transform() override
    {
        std::cout << "变成人兽 -- 狮子人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "火遁· 豪火球之术..." << std::endl;
    }
    ~LionSmile() override = default;
};

// 人造恶魔果实子类：人造恶魔果实· 蝙蝠形态
class BatSmile : public AbstractSmile
{
public:
    void transform() override
    {
        std::cout << "变成人兽 -- 蝙蝠人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "声纳引箭之万剑归宗..." << std::endl;
    }
    ~BatSmile() override = default;
};

// 工厂父类
class AbstractFactory
{
public:
    virtual AbstractSmile* createSmile() = 0;
    virtual ~AbstractFactory() = default;
};

// 工厂子类：绵羊恶魔果实工厂
class SheepFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
       return new SheepSmile();
    }
    ~SheepFactory() override = default;
};

// 工厂子类：狮子恶魔果实工厂
class LionFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
        return new LionSmile();
    }
    ~LionFactory() override = default;
};

// 工厂子类：蝙蝠恶魔果实工厂
class BatFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
        return new BatSmile();
    }
    ~BatFactory() override = default;
};

int main()
{
    AbstractFactory* factory = new SheepFactory();
    AbstractSmile* smile = factory->createSmile();
    smile->transform();
    smile->ability();

    // 释放资源
    delete smile;
    delete factory;

    return 0;
}
```



## 抽象工厂模式

- 假设我们现在要造船，`船`在宏观上由`船体`、`动力系统`、`武器`组成：

  |      | 基础型 | 标准型 | 旗舰型   |
  | ---- | ------ | ------ | -------- |
  | 船体 | 木头   | 钢铁   | 合成金属 |
  | 动力 | 手动   | 内燃机 | 核能     |
  | 武器 | 枪     | 速射炮 | 激光     |

- 根据这个表，在造船的时候需要根据不同的型号选择相应的零部件，在设计程序的时候还需要保证遵循`开放-封闭原则`，即**添加了新型号**之后**不需要修改原有代码**，而是**添加新的代码**。




### 抽象工厂模式类图

- 在这个图中有**四个抽象类**，分别是：
  - `ShipBody 类`：船体的抽象类
    - 有三个子类，在子类中通过不同的材料来建造船体
  - `Weapon 类`：武器的抽象类
    - 有三个子类，在子类中给战船提供不同种类的武器
  - `Engine 类`：动力系统抽象类
    - 有三个子类，在子类中给战船提供不同动力系统
  - `AbstractFactory 类`：抽象工厂类
    - 在子工厂类中生产不同型号的战船
    - 和`ShipBody` 、`Weapon`、`Engine`有**依赖关系**，在工厂函数中创建了它们的实例对象
    - 和`Ship 类`有**依赖关系**，在工厂函数中创建了它的实例对象

- 关于Ship类它可以和ShipBody 、Weapon、Engine可以是`聚合关系`，也可以是`组合关系`：
  - `组合关系`：析构`Ship类`对象的时候，也**释放**了ShipBody 、Weapon、Engine对象
  - `聚合关系`：析构`Ship类`对象的时候，**没有释放**ShipBody 、Weapon、Engine对象。

```mermaid
classDiagram

%%  抽象产品 
class ShipBody {
  <<abstract>>
  +getShipBody() string
  +~ShipBody()
}

class Engine {
  <<abstract>>
  +getEngine() string
  +~Engine()
}

class Weapon {
  <<abstract>>
  +getWeapon() string
  +~Weapon()
}

%%  具体产品：船体 
class WoodBody {
  +getShipBody() string
}

class IronBody {
  +getShipBody() string
}

class MetalBody {
  +getShipBody() string
}
ShipBody <|-- WoodBody
ShipBody <|-- IronBody
ShipBody <|-- MetalBody

%%  具体产品：引擎 
class Diesel {
  +getEngine() string
}

class Human {
  +getEngine() string
}

class Nuclear {
  +getEngine() string
}

Engine <|-- Diesel
Engine <|-- Human
Engine <|-- Nuclear

%%  具体产品：武器 
class Cannon {
  +getWeapon() string
}

class Gun {
  +getWeapon() string
}

class Laser {
  +getWeapon() string
}

Weapon <|-- Cannon
Weapon <|-- Gun
Weapon <|-- Laser

%%  Ship 
class Ship {
  -m_body : ShipBody*
  -m_engine : Engine*
  -m_weapon : Weapon*
  +Ship(b:ShipBody*, w:Weapon*, e:Engine*)
  +getProperty() string
  +~Ship()
}

Ship *-- ShipBody
Ship *-- Engine
Ship *-- Weapon

%%  抽象工厂 
class AbstractFactory {
    <<abstract>>
    +createShip() Ship*
    +~AbstractFactory()
  }

%%  具体工厂 
class BasicFactory {
    +createShip() Ship*
  }

class StandardFactory {
    +createShip() Ship*
  }

class UltimateFactory {
    +createShip() Ship*
  }

BasicFactory --|> AbstractFactory
StandardFactory --|> AbstractFactory
UltimateFactory --|> AbstractFactory

%%  工厂依赖产品 
AbstractFactory ..> Ship
AbstractFactory ..> ShipBody
AbstractFactory ..> Engine
AbstractFactory ..> Weapon
```



### 抽象工厂模式的实现

```c++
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
```



## 生成器模式(建造者模式)

> [!NOTE]
>
> `生成器模式`就是**分步骤**创建复杂的对象，并且允许使用**相同的代码**生成**不同类型和形式的对象**

这里还是以**造船**举例：通过图纸可以感受到造一艘船的工序是极其复杂的，只通过一个类直接把这种结构的船构建出来完全是不可能，先不说别的光构造函数的参数就已经不计其数了。



### 生成器模式有什么

#### 生成器类

- `生成器类`：

  - 负责提供**每一步的具体实现**
  - 但是不知道**每一步的执行顺序**

- 例如：

  用造船举例，生成器只知道造船的每一个步骤要怎么弄，比如怎么造一个船体、怎么造一个武器、怎么造一个引擎。

  但是生成器不知道造船体、引擎、武器的**先后顺序**

```mermaid
classDiagram

class GermaSoldier{
	...
	+ buildBody() void
	+ buildWeapon() void
	+ buildEngine() void
}
```

在这个生成器类中有一系列的构建步骤，每次造船的时候，只需 **从中选择需要的步骤** 并调用就可以得到满足需求的实例对象。

假设我们要通过上面的生成器建造很多不同规格、型号的海贼船，那么就需要创建多个生成器，但是有一点是不变的：`生成器内部的构建步骤不变`

| **配置项目** | **简约型** | **标准型** | **豪华型** |
| ------------ | ---------- | ---------- | ---------- |
| **船体**     | 有         | 有         | 有         |
| **动力**     | 有         | 有         | 有         |
| **武器**     | 无         | 有         | 有         |
| **内室**     | 毛坯       | 毛坯       | 精装       |

比如，我想建造两种型号的海贼船：`桑尼号`和`梅利号`，并且按照上面的**三个规格**，每种造一艘，此时就需要**两个生成器**：`桑尼号生成器`和`梅利号生成器`，并且这两个生成器还需要对应一个父类，`父类生成器`中的**建造函数**应该设置为**虚函数**。

#### 主管类

- `主管类`：

  - 负责决定生成器中的函数的**调用顺序**
  - 负责去**控制流程**

- 例如：

  在造船中，`主管类`负责先建引擎 -> 再建武器 -> 最后建船体



### 生成器模式的类图

- `Director`：主管类
- `ShipBuilder`：抽象的船生成器类
- `SunnyBuilder`, `MerryBuilder`：具体的船生成器类（继承ShipBuilder）
- `SunnyShip`, `MerryShip`：船模型

```mermaid
classDiagram

class Director {
    - ShipBuilder* m_builder
    + setBuilder(builder : ShipBuilder*) void
    + builderSimpleShip() void
    + builderStandardShip() void
    + builderRegalShip() void
}

class ShipBuilder {
    <<interface>>
    + reset() void
    + buildBody() void
    + buildWeapon() void
    + buildEngine() void
    + buildInterior() void
    + ~ShipBuilder()
}

class SunnyBuilder {
    - SunnyShip* m_sunny = nullptr
    + SunnyBuilder()
    + ~SunnyBuilder()
    + reset() void
    + buildBody() void
    + buildWeapon() void
    + buildEngine() void
    + buildInterior() void
    + getSunny() SunnyShip*
}

class MerryBuilder {
    - MerryShip* m_merry = nullptr
    + MerryBuilder()
    + ~MerryBuilder()
    + reset() void
    + buildBody() void
    + buildWeapon() void
    + buildEngine() void
    + buildInterior() void
    + getMerry() MerryShip*
}

class SunnyShip {
    - vector~string~ m_parts
    + addParts(name : string) void
    + showParts() void
}

class MerryShip {
    - map~string,string~ m_parts
    + assemble(name : string, parts : string) void
    + showParts() void
}

Director --> ShipBuilder
ShipBuilder <|-- SunnyBuilder
ShipBuilder <|-- MerryBuilder
SunnyBuilder --> SunnyShip
MerryBuilder --> MerryShip

```



### 代码实现

现在我们开始着手把路飞的海贼船`桑尼号` 和`梅利号`使用**生成器模式**键造出来。

- 一共需要**三个生成器类**，**一个父类**，**两个子类**
- 父类可以是一个`抽象类`，提供的建造函数都是`虚函数`
- 在两个`生成器子类`中，使用建造函数分别将桑尼号 和梅利号各个零部件造出来。

如果我们仔细分析，发现还需要解决另外一个问题，通过生成器得到了海贼船的各个零部件，这些零部件必须有一个载体，那就是`海贼船对象`。因此，还需要提供一个或多个海贼船类。

#### 船模型

因为`桑尼号` 和`梅利号`这两艘的差别非常之巨大，所以我们定义两个海贼船类，代码如下：

- `ShipModel.hpp`

  ```c++
  #include <iostream>
  #include <map>
  #include <string>
  #include <vector>
  
  // 船模型
  // 桑尼号
  class SunnyShip
  {
  public:
      // 添加零件
      void addParts(std::string name);
      void showParts();
  private:
      std::vector<std::string> m_parts;
  };
  
  // 梅利号
  class MerryShip
  {
  public:
      // 组装
      void assemble(std::string name, std::string parts);
      void showParts();
  private:
      std::map<std::string, std::string> m_patrs;
  };
  ```

- `ShipModel.cpp`

  ```c++
  #include "include/GeneratorMode/ShipModel.hpp"
  
  // 桑尼号
  // 添加零件
  void SunnyShip::addParts(std::string name)
  {
      m_parts.push_back(name);
  }
  void SunnyShip::showParts()
  {
      for (const auto& item : m_parts)
      {
          std::cout << item << " ";
      }
      std::cout << std::endl;
  }
  
  // 梅利号
  // 组装
  void MerryShip::assemble(std::string name, std::string parts)
  {
      m_patrs.insert(make_pair(name, parts));
  }
  void MerryShip::showParts()
  {
      for (const auto& item : m_patrs)
      {
          std::cout << item.first << ": " << item.second << "  ";
      }
      std::cout << std::endl;
  }
  
  
  ```

在上面的两个类中，通过一个字符串来代表某个零部件，为了使这两个类有区别 `SunnyShip 类`中使用 `vector 容器` 存储数据，`MerryShip 类`中使用`map 容器`存储数据。

#### 船生成器

虽然有海贼船类，但是这**两个海贼船类并不造船**，每艘船的零部件都是由他们对应的生成器类构建完成的，下面是**生成器类**的代码：

##### 抽象生成器

- `ShipBuilder.hpp`

  ```c++
  // 生成器类
  class ShipBuilder
  {
  public:
      virtual void reset() = 0;
      virtual void buildBody() = 0;
      virtual void buildWeapon() = 0;
      virtual void buildEngine() = 0;
      virtual void buildInterior() = 0;
      virtual ~ShipBuilder() {}
  };
  ```

在这个抽象类中定义了**建造海贼船所有零部件的方法**，在这个类的子类中需要重写这些虚函数，分别完成`桑尼号` 和`梅利号`零件的建造。



##### 桑尼号生成器

- `SunnyBuilder.cpp`

  ```c++
  #include <GeneratorMode/ShipBuilder.hpp>
  #include <GeneratorMode/ShipModel.hpp>
  
  // 桑尼号生成器
  class SunnyBuilder : public ShipBuilder
  {
  public:
      SunnyBuilder()
      {
          SunnyBuilder::reset();
      }
      ~SunnyBuilder()
      {
          // 其实可以不用特地判断m_sunny是否为nullptr
          if (m_sunny != nullptr)
          {
              delete m_sunny;
          }
          // 在C++中delete nullptr是可行的，也是安全的
          // delete m_sunny;
      }
      // 提供重置函数, 目的是能够使用生成器对象生成多个产品
      void reset() override
      {
          delete m_sunny;             // 先删除
          m_sunny = new SunnyShip;    // 再让指针重新指向一个新的区域
      }
      void buildBody() override
      {
          m_sunny->addParts("神树亚当的树干");
      }
      void buildWeapon() override
      {
          m_sunny->addParts("狮吼炮");
      }
      void buildEngine() override
      {
          m_sunny->addParts("可乐驱动");
      }
      void buildInterior() override
      {
          m_sunny->addParts("豪华内室精装");
      }
      SunnyShip* getSunny()
      {
          SunnyShip* ship = m_sunny;
          m_sunny = nullptr;
          return ship;
      }
  private:
      SunnyShip* m_sunny = nullptr;
  };
  
  ```

- **步骤（从使用者的角度）**：
  - 使用者创建一个生成器实例对象，那么就会给`m_sunny指针`分配一块内存
  - 使用者在这个生成器类中只要调用`buildxxx 方法`，对应的零件就会被加载到**SunnyShip 类的对象 m_sunny 中**。
  - 当船被造好之后就可以通过`SunnyShip* getSunny()方法`得到桑尼号的**实例对象**，当这个对象地址被外部指针接管之后，当前生成器类就不会再维护其内存的释放了。
  - 如果想**通过生成器对象建造第二艘桑尼号**就可以调用这个类的`reset()方法`，这样就得到了**一个新的桑尼号对象(先删除分配给`m_sunny指针`的内存，再分配新的内存)**，之后再调用相应的建造函数，这个对象就被初始化了。



##### 梅利号生成器

```c++
#include <GeneratorMode/ShipBuilder.hpp>
#include <GeneratorMode/ShipModel.hpp>

// 梅利号生成器
class MerryBuilder : public ShipBuilder
{
public:
    MerryBuilder()
    {
        MerryBuilder::reset();
    }
    ~MerryBuilder()
    {
        // 其实可以不用特地判断m_sunny是否为nullptr
        if (m_merry != nullptr)
        {
            delete m_merry;
        }
        // 在C++中delete nullptr是可行的，也是安全的
        // delete m_sunny;
    }
    void reset() override
    {
        delete m_merry;             // 先删除
        m_merry = new MerryShip;    // 再让指针重新指向一个新的区域
    }
    void buildBody() override
    {
        m_merry->assemble("船体", "优质木材");
    }
    void buildWeapon() override
    {
        m_merry->assemble("武器", "四门大炮");
    }
    void buildEngine() override
    {
        m_merry->assemble("动力", "蒸汽机");
    }
    void buildInterior() override
    {
        m_merry->assemble("内室", "精装");
    }
    MerryShip* getMerry()
    {
        MerryShip* ship = m_merry;
        m_merry = nullptr;
        return ship;
    }
private:
    MerryShip* m_merry = nullptr;
};
```

- 该生成器的步骤跟桑尼号生成器是一致的



#### 主管类

如果想要隐藏造船细节，就可以添加一个`主管类`，这个`主管类`就相当于一个**包工头**，脏活累活他都干了，我们看到的就是一个结果。

根据需求，桑尼号和梅利号分别有三个规格，`简约型`、`标准型`、`豪华型`，根据不同的规格，有选择的调用生成器中不同的建造函数，就可以得到最终的成品了。

```c++
#include <GeneratorMode/ShipBuilder.hpp>

// 主管类
class Director
{
public:
    // 形参是父类指针，实参应该是子类对象（实现了多态。就不需要频繁修改Director类的逻辑）
    void setBuilder(ShipBuilder* builder)
    {
        m_builder = builder;
    }
    // 简约型
    void builderSimpleShip()
    {
        m_builder->buildBody();
        m_builder->buildEngine();
    }
    // 标准型
    void builderStandardShip()
    {
        builderSimpleShip();
        m_builder->buildWeapon();
    }
    // 豪华型
    void builderRegalShip()
    {
        builderStandardShip();
        m_builder->buildInterior();
    }
private:
    ShipBuilder* m_builder = nullptr;
};
```



#### 测试用例

- 这里用一个测试用例作为`客户端`
- 在真实场景中对应的应该是一个`客户端`操作界面，由**用户做出选择**，从而在程序中根据选择建造不同型号，不同规格的海贼船。

- `main.cpp`

  ```c++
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
  ```

  



## 原型模式

> [!NOTE]
>
> `原型模式`就是能够复制已有的对象，而又无需使代码依赖它们所属的类。换种说法，就是通过已有对象克隆出另一个新的对象，并且克隆这个对象不需要使用构造函数。

🤔我们知道C++中只要定义一个类，这个类就默认自带**六大函数**，其中一个就是`拷贝构造函数`，这个函数的作用就是通过一个已有对象克隆出一个新的对象。一个拷贝构造函数就能搞定的事情为啥还要搞出一种设计模式呢？

👉因为对于程序猿来说，我们可能想要**通过`父类指针`或`引用`把指向的子类对象克隆出来**。也就是说，**克隆可能会在父类和子类之间进行**，并且可能是动态的，很明显通过父类的拷贝构造函数无法实现对子类对象的拷贝，其实这就是一个`多态`，我们需要给**父类**提供一个**克隆函数**并且是一个**虚函数**。



### 原型模式的UML类图

- `Client`：调用者
- `GermaSoldier`：抽象原型类
- `Soldier66、Soldier67`：具体原型类

```mermaid
classDiagram

class Client{
	
}
class GermaSoldier{
	+ clone() GermaSoldier*=0
	+ whoAmI() string=0
	+ ~GermaSoldier()
}
class Soldier66{
	+ clone() GermaSoldier*
    + whoAmI() string
}
class Soldier67{
	+ clone() GermaSoldier*
    + whoAmI() string
}

Client --> GermaSoldier
GermaSoldier <|-- Soldier66
GermaSoldier <|-- Soldier67
```



### 原型模式的代码实现

```c++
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
```

> [!WARNING]
>
> 注意区分：
>
> ```c++
> return new Soldier66();			// × 表示创建一个新对象，而不是复制当前对象
> return new Soldier66(*this);	// √ 表示复制当前对象为一个新对象（相当于深拷贝）
> ```



# 结构型模式

## 适配器模式

> [!NOTE]
>
> `适配器模式`：将一个类的接口转换成用户希望的另一个接口，使不兼容的对象能够相互配合并一起工作

需要适配器的例子或者场景很多，随便列举几个：

- STL标准模板库有六大组件，其中之一的就是适配器。
  - 六大组件分别是：容器、算法、迭代器、仿函数、适配器、空间适配器。
  - 适配器又可以分为：容器适配器、函数适配器、迭代器适配器
- 台湾省的电压是110V，大陆是220V，如果他们把大陆的电器带回台湾就需要适配器进行电压的转换。
- 香港的插座插孔是欧式的，从大陆去香港旅游，就需要带转换头（适配器）
- 手机、平板、电脑等需要的电压并不是220V，也需要适配器进行转换。

### 举个例子

对于杀害大熊猫的这群西方的混蛋，不论他们怎么忏悔大熊猫肯定也是听不懂的，所以需要适配器来完成这二者之间的交流。

但是这帮人来自不同的国家，它们都有自己的语言，所以这个适配器翻译的不是一种人类语言而是多种，因此我们要做如下的处理：

- 忏悔的人说的是**不同的语言**，所以需要一个`抽象类`。
- `适配器`需要翻译不同国家的语言，所以适配器也需要一个`抽象类`。
- 西方人需要给大熊猫道歉，因此需要给大熊猫定义一个`大熊猫类`。



### 类图

- `AbstractShooper`：抽象的`适配器类`，需要依赖`Foreigner(外国人抽象类)`，`Panda(熊猫类)`
- `EnglishChopper`：英语适配器具体实现类，**负责 适配 英语and熊猫语**
- `FrenchChopper`：法语适配器具体实现类，**负责 适配 法语and熊猫语**
- `Foreigner`：外国人抽象类
- `American`：美国人类，继承Foreigner(外国人抽象类)
- `French`：法国人类，继承Foreigner(外国人抽象类)
- `Panda`：熊猫类

```mermaid
classDiagram

class AbstractChopper {
    # Panda m_panda
    # Foreigner* m_foreigner = nullptr
    + AbstractChopper(f : Foreigner*)
    + translateToPanda() void
    + translateToHuman() void
    + ~AbstractChopper()
}

class EnglishChopper {
    + translateToPanda() void
    + translateToHuman() void
}

class FrenchChopper {
    + translateToPanda() void
    + translateToHuman() void
}

class Panda {
    + recvMessage(msg : string) void
    + sendMessage() string
}

class Foreigner {
    + confession() string
    + ~Foreigner()
    + setResult(msg : string) void
}

class American {
    + confession() string
}

class French {
    + confession() string
}

EnglishChopper --|> AbstractChopper
FrenchChopper --|> AbstractChopper

AbstractChopper --> Panda
AbstractChopper --> Foreigner

American --|> Foreigner
French --|> Foreigner

```



### 代码实现

- `外国人`**抽象类**与**具体实现类**

  ```c++
  // 外国人抽象类
  class Foreigner
  {
  public:
      // 忏悔函数（这里不是纯虚函数，子类可以不实现）
      // 不同国家的西方罪人需要使用不同的语言向大熊猫忏悔
      virtual std::string confession()
      {
      }
  
      // 获取结果函数
      // 当 适配器 翻译了熊猫的语言之后，需要通过void setResult(string msg)函数将信息传递给 外国人对象。
      void setResult(std::string msg)
      {
          std::cout << "熊猫说: " << msg << std::endl;
      }
      virtual ~Foreigner() {}
  };
  
  // 美国人
  class American : public Foreigner
  {
  public:
      std::string confession() override
      {
          return std::string("我是畜生, 我有罪!!!");
      }
  };
  
  // 法国人
  class French : public Foreigner
  {
  public:
      std::string confession()
      {
          return std::string("我是强盗, 我该死!!!");
      }
  };
  ```

- `熊猫类`

  ```c++
  // 大熊猫
  class Panda
  {
  public:
      // 接收忏悔信息函数
      void recvMessage(std::string msg)
      {
          std::cout << msg << std::endl;
      }
  
      // 告诉西方人是否原谅他们
      std::string sendMessage()
      {
          return std::string("强盗、凶手、罪人是不可能被宽恕和原谅的！");
      }
  };
  ```

- `适配器`**抽象类**与**具体实现类**

  ```c++
  // 抽象适配器类
  class AbstractChopper
  {
  public:
      AbstractChopper(Panda* panda, Foreigner* foreigner) : m_panda(panda), m_foreigner(foreigner) {} // 依赖注入
      virtual void translateToPanda() = 0;
      virtual void translateToHuman() = 0;
      virtual ~AbstractChopper() {}
  protected:
      Panda* m_panda = nullptr;
      Foreigner* m_foreigner = nullptr;
  };
  
  // 英语适配器，负责翻译：英语 <==> 熊猫语
  class EnglishChopper : public AbstractChopper
  {
  public:
      // 继承构造函数（C++11之后的一个语法）
      using AbstractChopper::AbstractChopper;
      // 翻译：英语 ==> 熊猫语
      void translateToPanda() override
      {
          // 接收美国人消息（忏悔）
          std::string msg = m_foreigner->confession();
          // 翻译并将信息传递给熊猫对象
          m_panda->recvMessage("美国人说: " + msg);
      }
      // 翻译：熊猫语 ==> 英语
      void translateToHuman() override
      {
          // 接收熊猫的信息
          std::string msg = m_panda->sendMessage();
          // 翻译并将熊猫的话转发给美国人
          m_foreigner->setResult("熊猫说: 美国佬, " + msg);
      }
  };
  
  // 法语适配器，负责翻译：法语 <==> 熊猫语
  class FrenchChopper : public AbstractChopper
  {
  public:
      // 继承构造函数（C++11之后的一个语法）
      using AbstractChopper::AbstractChopper;
      // 翻译：法语 ==> 熊猫语
      void translateToPanda() override
      {
          // 接收法国人消息（忏悔）
          std::string msg = m_foreigner->confession();
          // 翻译并将信息传递给熊猫对象
          m_panda->recvMessage("法国人说: " + msg);
      }
      // 翻译：熊猫语 ==> 法语
      void translateToHuman() override
      {
          // 接收熊猫的信息
          std::string msg = m_panda->sendMessage();
          // 翻译并将熊猫的话转发给法国人
          m_foreigner->setResult("熊猫说: 法国佬, " + msg);
      }
  };
  ```

- `main函数`

  ```c++
  int main()
  {
      // 构建一个熊猫对象
      Panda* panda = new Panda();
  
      // 美国人 <==> 熊猫
      Foreigner* human = new American;
      EnglishChopper* american_adaptation = new EnglishChopper(panda,human);
      american_adaptation->translateToPanda();
      american_adaptation->translateToHuman();
      delete human;
      delete american_adaptation;
      
      // 法国人 <==> 熊猫
      human = new French;
      FrenchChopper* french_adaptation = new FrenchChopper(panda,human);
      french_adaptation->translateToPanda();
      french_adaptation->translateToHuman();
      delete human;
      delete french_adaptation;
      
      delete panda;
  
      return 0;
  }
  ```



## 桥接模式

> `桥接模式`：将`抽象`部分和它的`实现`部分**分离**，使它们可以独立的变化

关于桥接模式的使用对应的应用场景也有很多，比如：

- 空调、电视机等和它们对应的遥控器

  空调、电视机是**抽象**，遥控器是**实现**

- 手机品牌和手机软件

  手机品牌是**抽象**，手机软件是**实现**

- 跨平台的GUI在不同平台上运行

  程序的GUI层是**抽象**，操作系统的API是**实现**



### 组建海贼团

海军的最高统帅也就是海军元帅是赤犬，假设现在赤犬想要将现在已知的所有的海贼团全部记录在册，那么肯定得写个程序，关于如何能够高效的记录和管理这些信息，隶属海军的程序猿们展开了讨论：

如果只记录海贼船的名字肯定的不完整的，这个海贼团内部还有一个完整的组织结构，每个海贼团有若干船员，每个船员有不同的分工，也就是他们的职责不同。

比如草帽海贼团目前一共**十个人**，分别是：**船长**、**剑士**、**厨师**、**航海士**、**考古学家**、**船医**、**音乐家**、**船工**、**狙击手**、**舵手**。

#### 方案1

因为**每个船员都具有所属海贼团的一些特性**，所以可以让每个船员都从对应的海贼团类`派生`，如下图，它描述的某一个海贼团中类和类之间的关系：

![方案1](./assets/image-20220906181917313.png)

#### 方案2

将海贼团的船员和海贼团之间的继承关系，改为`聚合关系`，如下图：

![方案2](./assets/image-20220913084352840.png)



#### 哪个方案更合适？

很明显是`第二种`

- **第一种解决方案**
  - 每个船员都是当前海贼团的子类，这样船员就继承了海贼团的属性，合情合理。
  - 如果当前海贼团添加了一个成员就需要给当前海贼团类添加一个子类。拿路飞举个例子，他在德雷斯罗萨王国打败多弗朗明哥之后，组成了草帽大船团，小弟一下子扩充了5640人，难道要给草帽团添加五千多个子类吗？如果这样处理，海贼船和船员的耦合度就比较高了。

- **第二种解决方案**
  - 海贼团之间是继承关系，但是此时的**海贼团也只是一个`抽象`**，因为**组成海贼团的人已经被抽离了**，船员已经和所属的海贼团没有了继承关系。
  - 关于海贼世界的船员在船上对应不同的职责担任不同的职务，他们是一个团队，所以可以给船员抽象出一个团队类，用于管理船上的成员。
  - 抽象的海贼团只有一个空壳子，所以要赋予其灵魂也就是给它添加船员，此时的海贼团和船员团队可以通过`聚合`的方式组合成为一个整体。
  - 这种解决方案不仅适用于管理海贼团，用于管理海军的各个舰队也是没有问题的。



### 类图

- `AbstractShip`：船的抽象类，是桥接模式中的`抽象`
- `Merry`, `HaiJunShip`：具体的船实现类（继承船的抽象类）
- `AbstractTeam`：海贼团的抽象类，是桥接模式中的`实现`
- `CaoMaoTeam`, `SmokerTeam`：具体的海贼团类（继承海贼团的抽象类）
- `Person`：描述人信息的**结构体**

```mermaid
classDiagram

class Person{
    +string name
    +string job
    +string ability
    +string reward
    +string beizhu
    +Person(name:string, job:string, ability:string, reward:string, beizhu:string)
    +~Person()
}

class AbstractTeam{
    #string m_teamName
    #map<string,Person*> m_infoMap
    +AbstractTeam(name:string)
    +string getTeamName()
    +void addMember(Person* p)
    +void show()
    +void executeTask()
    +~AbstractTeam()
}

class CaoMaoTeam{
    +void executeTask()
}

class SmokerTeam{
    +void executeTask()
}

class AbstractShip{
    #AbstractTeam* m_team
    +AbstractShip(team:AbstractTeam*)
    +void showTeam()
    +string getName()
    +void feature()
    +~AbstractShip()
}

class Merry{
    +string getName()
    +void feature()
}

class HaiJunShip{
    +string getName()
    +void feature()
}

AbstractTeam --> "0..*" Person : contains
AbstractShip o-- AbstractTeam : bridge

AbstractTeam <|-- CaoMaoTeam
AbstractTeam <|-- SmokerTeam

AbstractShip <|-- Merry
AbstractShip <|-- HaiJunShip

```



### 代码实现

路飞受到香克斯的影响决定出海，他要做的第一件事儿就是找一艘船并找一些伙伴一起去冒险，下面我们通过`桥接模式`来记录下草帽团的信息。

#### 伙伴

- 每个船员都有自己的个人身份信息，为了将这些信息记录下来，先定一个存储数据的`结构体`

  ```c++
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
  ```



#### 海贼团

##### 抽象海贼团类

- 团队的成员组成可以是`海贼`，也可以是`海军`，所以可以先定义一个`团队的抽象类`

  ```c++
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
  ```



##### 具体海贼团实现1——路飞海贼团类

```c++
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
```



##### 具体海贼团实现2——斯摩格海贼团类

```c++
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
```



#### 海上交通工具——船

##### 船的抽象类

不论是海军还是海贼在大海上航行都需要船，虽然他们驾驶的船只不同，但是有很多属性还是一致的，所以我们可以先定义一个`船的抽象类`：

> [!NOTE]
>
> 对于一个海贼团或者一支海军部队来说，光有船是不完整的。
>
> **船只是这个团队的`抽象`，如果想要让它鲜活起来就必须要有由人组成的海贼团，也就是`抽象的具体实现`。**
>
> 所以，在这个抽象类中包含了一个**海贼团对象**，**船和海贼团**二者之间的关系可以看做是`聚合关系`。

```c++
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
    // 这里不是Ship 继承 Team，而是Ship 持有 Team
    // 这就是 “桥”：Ship(抽象) --> Team(实现)
    AbstractTeam* m_team = nullptr;
};
```



##### 船的具体实现1——梅利号

路飞来到东海的西罗布村，得到梅利号，这是草帽海贼团的第一艘船，下面把梅利号对应的类定义出来：

```c++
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
```



##### 船的具体实现2——海军无敌战舰

```c++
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
```



#### main函数

```c++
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
```



## 组合模式

### 好大一棵树

路飞在德雷斯罗萨打败多弗朗明哥之后，一些被路飞解救的海贼团自愿加入路飞麾下，自此组成了`草帽大船团`，旗下有7为船长，分别是：

- 俊美海贼团75人
- 巴托俱乐部56人
- 八宝水军1000人
- 艾迪欧海贼团4人
- 咚塔塔海贼团200人
- 巨兵海贼团5人
- 约塔玛利亚大船团4300人

小弟数量总计5640人。

对于`草帽大船团`的结构组成，很像一棵`树`：**路飞是这棵树的根节点**，旗下的七个船长是路飞的**子节点**。在这七个船长的旗下可能还有若干个船长。。。

![https://subingwen.cn/design-patterns/composite/composite.png](./assets/composite.png)

> [!NOTE]
>
> 像**草帽大船团**这样，能将**多个对象组成一个树状结构**，用以描述`部分—整体的层次关系`，使得用户对单个对象和组合对象的`使用具有一致性`**（你不用关心它是一个对象，还是一堆对象，调用方式完全一样）**，这样的结构性设计模式叫做`组合模式`

现实生活中能够和组合模式对应的场景也有很多，下面举例说明：

- Linux 的树状目录结构
- 国家的行政区划分（省级、地级、县级、乡级）
- 解放军编制（军、师、旅、团、营、连、排、班）
- 公司的组织结构（树状）



### 类图

- `继承关系`：对节点的操作使用的是抽象类中提供的接口，以保证`操作的一致性`
- `聚合关系`：**ManagerTeam类型**的节点还可以有子节点，父节点和子节点的之间的关系需要具体问题具体分析
  - 子节点跟随父节点一起销毁，二者就是`组合关系`
  - 子节点**不**跟随父节点一起销毁，二者就是`聚合关系`
  - 上面的程序中，在父节点的析构函数中销毁它管理的子节点，所以在上图中标记的是**组合关系**
- `AbstractTeam`：抽象节点类
- `ManagerTeam`：带子节点的节点
- `LeafTeam`：叶子节点（不带子节点）

```mermaid
classDiagram

class AbstractTeam {
    # string m_name
    # AbstractTeam* m_parent
    + AbstractTeam(name: string)
    + setParent(node: AbstractTeam*)
    + getParent() AbstractTeam*
    + getName() string
    + hasChild() bool
    + add(node: AbstractTeam*) void
    + remove(node: AbstractTeam*) void
    + fight() void
    + display() void
    + ~AbstractTeam()
}

class LeafTeam {
    + fight() void
    + display() void
    + ~LeafTeam()
}

class ManagerTeam {
    + list~AbstractTeam*~ m_children
    + fight() void
    + display() void
    + hasChild() bool
    + add(node: AbstractTeam*) void
    + remove(node: AbstractTeam*) void
    + ~ManagerTeam()
}

AbstractTeam <|-- LeafTeam
AbstractTeam <|-- ManagerTeam
AbstractTeam "1" *-- "0..1" AbstractTeam : parent
ManagerTeam "1" *-- "0..*" AbstractTeam : children

```





### 大决战

为了让路飞成为海贼王，我决定使用组合模式为路飞写一个`管理草帽大船团的程序`，其对应的主要操作是这样的：`扩充船员`、`战斗减员`、`显示各船队信息`、`加入战斗`等。

#### 团队管理

对于`组合模式`来说，操作这个集合中的任意一个节点的方式都是相同的，所以必须要先定义出**单个节点的抽象**，在这个**抽象类**中定义出**节点的行为**。

```c++
// 抽象节点
// 草帽大船团中有若干个番队，这个抽象类对应的就是以船为单位的一个团队（一艘船就是一个节点）
class AbstractTeam
{
public:
    // 构造函数，设置当前船队的名字
    AbstractTeam(std::string name) :m_name(name) {}

    // 虚析构函数
    virtual ~AbstractTeam() {}
    
    // 获取当前船队的名字
    std::string getName()
    {
        return m_name;
    }

    // 设置父节点
    void setParent(AbstractTeam* node)
    {
        m_parent = node;
    }

    // 得到父节点
    AbstractTeam* getParent()
    {
        return m_parent;
    }

    // 给当前船队添加一个子船队节点
    virtual void add(AbstractTeam* node) {}

    // 给当前船队删除一个子船队节点
    virtual void remove(AbstractTeam* node) {}

    // 判断当前船队是否有子节点
    virtual bool hasChild()
    {
        return false;
    }

    // 当前船队和敌人战斗
    virtual void fight() = 0;

    // 显示当前船队的信息
    virtual void display() = 0;

protected:
    std::string m_name;
    AbstractTeam* m_parent = nullptr;
};
```



#### 叶子节点

- 草帽大船团是一种`组合模式`，也就是一种`树状结构`
- `叶子节点`：没有子节点的节点。因为**树的最末端的节点**都没有子节点，所以都是叶子节点

- **叶子节点**也是一个**船队**，所以它肯定是需要**继承抽象节点类**的。

```c++
// 叶子节点
// 叶子节点对应的番队由于没有子节点，所以在其对应的类中就不需要重写父类的add(AbstractTeam* node)和remove(AbstractTeam* node)方法
class LeafTeam : public AbstractTeam
{
public:
    // 使用父类的构造函数
    using AbstractTeam::AbstractTeam;

    // 重写析构函数
    ~LeafTeam() override
    {
        std::cout << "我是" << m_parent->getName() << "下属的" << m_name  << ", 战斗已经结束, 拜拜..." << std::endl;
    }

    // 当前船队和敌人战斗
    void fight() override
    {
        std::cout << m_parent->getName() + m_name + "与黑胡子的船员进行近距离肉搏战..." << std::endl;
    }

    // 显示当前船队的信息
    void display() override
    {
        std::cout << "我是" << m_parent->getName() << "下属的" << m_name << std::endl;
    }
};
```



#### 管理者节点

* `管理者节点`：就是`非叶子节点`，所以这些节点拥有子节点，所以这些节点的实现是需要继承抽象节点类的

```c++
// 管理者节点，拥有子节点
class ManagerTeam : public AbstractTeam
{
public:
    // 使用父类的构造函数
    using AbstractTeam::AbstractTeam;

    // 重写析构函数
    ~ManagerTeam() override
    {
        for (auto child : m_children)
        {
            delete child;
        }
        std::cout << "我是【" << m_name << "】战斗结束, 拜拜..." << std::endl;
    }

    // 当前船队和敌人战斗
    void fight() override
    {
        std::cout << m_name + "和黑胡子的恶魔果实能力者战斗!!!" << std::endl;
    }

    // 添加子节点（把当前番队的子节点存储到list中）
    void add(AbstractTeam* node) override
    {
        auto it = std::find(m_children.begin(),m_children.end(),node);
        if (it!=m_children.end())
            std::cout << "该节点已是该父节点的子节点！跳过添加";
        else
        {
            node->setParent(this);
            m_children.push_back(node);
        }
    }

    // 移除子节点（把某一个子节点从当前番队的list中删除）
    void remove(AbstractTeam* node) override
    {
        auto it = std::find(m_children.begin(),m_children.end(),node);
        if (it!=m_children.end())
        {
            node->setParent(nullptr);
            m_children.remove(node);
        }
        else
            std::cout<<"找不到该子节点！跳过移除"<<std::endl;
    }

    // 判断有没有子节点
    bool hasChild() override
    {
        return !m_children.empty();
    }

    // 获取子节点列表
    std::list<AbstractTeam*> getChildren()
    {
        return m_children;
    }

    // 显示当前船队的信息（遍历list容器中的节点）
    void display() override
    {
        std::string info = std::string();
        for (const auto item : m_children)
        {
            // 判断该元素是不是最后一个
            if (item == m_children.back())
            {
                info += item->getName();
            }
            else
            {
                // 优先级: + > +=
                info += item->getName() + ", ";
            }
        }
        std::cout << m_name + "的船队是【" << info << "】" << std::endl;
    }
private:
    std::list<AbstractTeam*> m_children;
};
```



#### 主程序——战斗

```c++
// 主程序部分
// 和黑胡子战斗
void fighting()
{
    // 根节点
    ManagerTeam* root = new ManagerTeam("草帽海贼团");

    // 为根节点添加子节点
    std::vector<std::string> nameList = {
        "俊美海贼团", "巴托俱乐部", "八宝水军", "艾迪欧海贼团",
        "咚塔塔海贼团", "巨兵海贼团", "约塔玛利亚大船团"
    };
    for (int i = 0; i < nameList.size(); ++i)
    {
        // 管理者节点
        ManagerTeam* child = new ManagerTeam(nameList.at(i));
        root->add(child);

        // 给最后一个番队添加子船队
        if (i == nameList.size() - 1)
        {
            for (int j = 0; j < 9; ++j)
            {
                LeafTeam* leaf = new LeafTeam("第" + std::to_string(j + 1) + "番队");
                child->add(leaf);
                leaf->fight();
                leaf->display();
            }
        }

        child->fight();
        child->display();
    }
    root->fight();
    root->display();

    std::cout << "================ 战斗结束 ================" << std::endl;
    delete root;   // 自动递归释放所有节点
}

int main()
{
    fighting();
    return 0;
}
```



## 装饰模式（封装模式）

### 什么是装饰模式

- 在海贼王的世界观里，黑胡子的恶魔果实能力是**后天获得**的，不是他原本实力的一部分。
- 因此，这些能力更像是对他“基础角色”的**增强与扩展**，而不是改变他本身的核心属性。

> `装饰模式`:在不改变对象结构的情况下**动态**地为对象**添加功能**
>
> **核心**是：
>
> - 不修改原有对象结构
>
> - 在保持原行为的前提下进行功能扩展
>
> - **动态**叠加新职责或能力

比如说：

- `网络通信`：数据是基于IOS七层或四层网络模型进行传输，并且层层封装

  ![https://subingwen.cn/design-patterns/decorator/20201215084159468.png](./assets/20201215084159468.png)

- `数据加密`：**A端** 和 **B端** 进行**网络通信**，默认数据是在网络环境中裸奔的，如果想要对数据进行装饰（也就是**封装**）就可以在发送数据之前对其加密，接收端收到数据之后对其解密。**加解密是对数据的装饰，但是没有改变数据的本质**。



### 类图

- `Soldier`：战士的抽象类，也是被装饰对象统一接口
- `Teach`：战士的实例——黑胡子类，是`原始对象`，不带增强
- `DevilFruit`：抽象的恶魔果实类，是`抽象装饰器`
- `DarkFruit`、`QuakeFruit`、`PieFruit`：具体的恶魔果实，是具体`装饰器`

- 恶魔果实类`DevilFruit`就是装饰模式中的装饰类的基类，并且恶魔果实类和`父类 Soldier`之间还是聚合关系，通过它的派生类`DarkFruit`、`QuakeFruit`、`PieFruit`最终实现了对`Teach 类`的装饰，使黑胡子这个主体有了三种恶魔果实能力，最终是战力`fight()`得到了加成效果。


```mermaid
classDiagram

class Soldier {
    <<abstract>>
    # string m_name = string()
    + Soldier()
    + Soldier(string name)
    + string getName()
    + fight()*
    + virtual ~Soldier()
}

class Teach {
    + fight()
}

class DevilFruit {
    <<abstract>>
    # Soldier* m_human = nullptr
    + fight()*
    + enchantment(Soldier* soldier)
    + virtual ~DevilFruit()
}

class DarkFruit {
    + fight()
    - warning()
}

class QuakeFruit {
    + fight()
}

class PieFruit {
    + fight()
    + ability()
}

%% 继承关系
Soldier <|-- Teach
Soldier <|-- DevilFruit

DevilFruit <|-- DarkFruit
DevilFruit <|-- QuakeFruit
DevilFruit <|-- PieFruit

%% 聚合 / 持有关系（弱拥有，指针）
Soldier o-- DevilFruit


```





### 解构黑胡子

从概念上对装饰模式有了一定的了解之后，继续分析黑胡子的个人战斗力，根据文章开头对他的介绍，可以知道他的能力来自三个不同的方向：

- 与生俱来加上后天努力练就的本领
- 来自自然系·暗暗果实的能力
- 来自超人系·震震果实的能力

所以这两个恶魔果实的能力就是对黑胡子个人战力的装饰（加成）。另外，还需要明确一点，对于恶魔果实来说不是只有黑胡子能吃，谁吃了都会拥有对应的果实能力，这样这个人的战斗力也就提升了。

#### 战士的抽象类

人自身是拥有战斗力的，而恶魔果实又可以给人附加战斗力，所以我们就可以定义一个`战士的抽象类`（这个抽象类不能被实例化）。

```c++
// 战士的抽象类
class Soldier
{
public:
    Soldier() {}
    Soldier(std::string name) : m_name(name) {}
    virtual ~Soldier() {}
    
    // 获取名字
    std::string getName()
    {
        return m_name;
    }
    
    // 战斗
    virtual void fight() = 0;
protected:
    std::string m_name = "";
};
```

有了这个抽象类就可以对某个人，或者某个恶魔果实的战力进行具体的实现，也就是说它们需要继承这个抽象类。

- 所有的战士都可以战斗 – `fight()`
- 所有的战士都有自己的名字
  - 设置名字 – 构造函数`Soldier(string name)`
  - 获取名字 – `string getName() `



##### 战士的实例——黑胡子类

```c++
// 黑胡子(Marshall·D·Teach)
class Teach : public Soldier
{
public:
    // 子类自动拥有所有父类的构造函数（无参和有参和更多）
    using Soldier::Soldier;
    
    // 重写战斗函数
    void fight() override
    {
        std::cout << m_name << "依靠惊人的力量和高超的体术战斗..." << std::endl;
    }
};
```



#### 附魔——抽象的恶魔果实类

- 黑胡子吃恶魔果实，就可以增强自身力量
- 恶魔果实的作用是对战士的战力进行`装饰`，使其战力得到大大的提升，所以恶魔果实类也可以先继承`战士的抽象类`这个类。

```c++
// 抽象的恶魔果实类
class DevilFruit : public Soldier
{
public:
    // 指定要给哪个人吃恶魔果实 -- 附魔
    void enchantment(Soldier* soldier)
    {
        m_human = soldier;
        m_name = m_human->getName();
    }
    virtual ~DevilFruit() {}
protected:
    Soldier* m_human = nullptr;
};
```

上面的恶魔果实类`DevilFruit`继承了战士类`Soldier`之后还是一个抽象类，关于这个类有以下几点需要说明：

- 在`DevilFruit 类`中没有重写父类`Soldier`的纯虚函数`fight()`，所以它还是**抽象类**
- 恶魔果实有很多种类，每种恶魔果实能力不同，所以战斗方式也不同，因此需要在恶魔果实的子类中根据每种果实能力去重写作战函数`fight()`的行为。
- 恶魔果实`DevilFruit 类`的作用是给某个`Soldier`的子类对象附魔，所以在类内部提供了一个附魔函数`enchantment(Soldier* soldier)`，参数就是即将要得到恶魔果实能力的那个战士。







##### 恶魔果实类的具体实现——暗暗果实类,震震果实类,大饼果实类

> 注意以下几点：
>
> - 在重写父类的`fight()`函数的时候，用当前恶魔果实能力和战士的自身能力进行了加成，调用了战士对象的作战函数 `m_human->fight()`，在原有基础上提升了其战斗力。
> - 在两个恶魔果实子类中，可以根据实际需要定义类独有的方法，比如：`DarkFruit 类中有 warning() 方法，QuakeFruit 类中却没有`。
> - 再次强调，这两个子类都继承了父类的附魔函数`enchantment(Soldier* soldier)`，这样就可以完成对战士战力的加成（装饰）了。

- `震震果实类`：

  ```c++
  // 震震果实
  class QuakeFruit : public DevilFruit
  {
  public:
      void fight() override
      {
          // 战斗！
          m_human->fight();
  
          // 使用当前恶魔果实的能力
          std::cout << m_human->getName() << "吃了震震果实, 可以在任意空间引发震动, 摧毁目标...!" << std::endl;
  
          // 这里没有警告
      }
  };
  ```

- `暗暗果实类`：

  ```c++
  // 暗暗果实
  class DarkFruit : public DevilFruit
  {
  public:
      void fight() override
      {
          // 战斗！
          m_human->fight();
  
          // 使用当前恶魔果实的能力
          std::cout << m_human->getName() << "吃了暗暗果实, 可以拥有黑洞一样的无限吸引力..." << std::endl;
  
          // 发出警告
          warning();
      }
  private:
      void warning()
      {
          std::cout << m_human->getName() << "你要注意: 吃了暗暗果实, 身体元素化之后不能躲避攻击，会吸收所有伤害!" << std::endl;
      }
  };
  ```

- `大饼果实`：

  ```c++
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
  ```



#### 主程序

```c++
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
```

- `程序输出`：

  ```bash
  马歇尔·D·蒂奇依靠惊人的力量和高超的体术战斗...
  马歇尔·D·蒂奇吃了暗暗果实, 可以拥有黑洞一样的无限吸引力...
  马歇尔·D·蒂奇你要注意: 吃了暗暗果实, 身体元素化之后不能躲避攻击，会吸收所有伤害!
  马歇尔·D·蒂奇吃了震震果实, 可以在任意空间引发震动, 摧毁目标...!
  马歇尔·D·蒂奇吃了大饼果实, 获得大饼铠甲...!
  最强辅助 -- 大饼果实可以将身边事物变成大饼, 帮助自己和队友回血...
  ```



## 外观模式

桑尼号有一个狮吼炮，想要发射狮吼炮，**操作很简单：瞄准目标，拉动拉杆就可以发射了**。

但是看似简单的加农炮发射，其底层是需要很多个系统协同配合才能完成的：

- 可乐注入系统
- 能量转换系统，将注入的可乐转换成能量
- 瞄准系统
- 目标锁定系统
- 加农炮控制系统
- 风来炮稳定系统，抵消后坐力，让船体稳定。

但是这么**复杂的系统**对于`使用者`来说其实就是`一个按钮加一个拉杆`。这就是`外观模式`。

> `外观模式`：给很多复杂的**子系统**提供一个**简单的上层接口**，并`在这些接口中包含用户真正关心的功能`。



### 类图

我们用类图来描述以下`狮吼炮`：

- `上层接口 LionCannon`：狮吼炮类
- `子系统 CokeSystem`：可乐注入系统类
- `子系统 EnergySystem`：能量转换系统类
- `子系统 AimLockSystem`：目标锁定系统
- `子系统 WindCannon`：风来炮稳定系统
- `子系统 Cannon`：加农炮控制系统

```mermaid
classDiagram

class CokeSystem {
    + immitCoke() void
}

class EnergySystem {
    + energyConvert() void
}

class AimLockSystem {
    + aimLock() void
}

class Cannon {
    + cannonFire() void
}

class WindCannon {
    + windCannonFire() void
}

class LionCannon {
    - CokeSystem* m_coke
    - EnergySystem* m_energy
    - AimLockSystem* m_aimLock
    - Cannon* m_cannon
    - WindCannon* m_windCannon
    + LionCannon()
    + ~LionCannon()
    + aimAndLock() void
    + fire() void
}

%% 依赖 / 持有关系（has-a）
LionCannon --> CokeSystem : uses
LionCannon --> EnergySystem : uses
LionCannon --> AimLockSystem : uses
LionCannon --> Cannon : owns
LionCannon --> WindCannon : owns

```



### 代码实现

#### 各种子系统

> [!NOTE]
>
> 这些子系统都是可以独立工作的，并且都提供了`供外部调用的接口`。

- `可乐系统`

  ```c++
  // 可乐系统
  class CokeSystem
  {
  public:
      void immitCoke()
      {
          std::cout << "狮吼炮原料<可乐>已经注入完毕..." << std::endl;
      }
  };
  ```

- `能量转换系统`

  ```c++
  // 能量转换系统
  class EnergySystem
  {
  public:
      void energyConvert()
      {
          std::cout << "已经将所有的可乐转换为了能量..." << std::endl;
      }
  };
  ```

- `目标锁定系统`

  ```c++
  // 目标锁定系统
  class AimLockSystem
  {
  public:
      void aimLock()
      {
          std::cout << "已经瞄准并且锁定了目标..." << std::endl;
      }
  };
  ```

- `加农炮发射系统`

  ```c++
  // 加农炮发射系统
  class Cannon
  {
  public:
      void cannonFire()
      {
          std::cout << "狮吼炮正在向目标开火..." << std::endl;
      }
  };
  ```

- `风来炮稳定系统`

  ```c++
  // 风来炮稳定系统
  class WindCannon
  {
  public:
      void windCannonFire()
      {
          std::cout << "发射风来炮抵消后坐力稳定船身..." << std::endl;
      }
  };
  ```



#### `上层接口`——狮吼炮

> [!NOTE]
>
> - `狮吼炮`是`上层接口`，需要协调上面的这些`子系统`使它们能够**相互配合协同工作**。
> - 在`狮吼炮上层接口类`中只提供了**两个方法**：`瞄准锁定 aimAndLock()` 和`开火 fire()`。这样对于狮吼炮的操作难度瞬间变成了傻瓜级，只要有手并且眼睛不瞎就可以操作。
>

```c++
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
```



#### 主程序

```c++
int main()
{
    LionCannon* lion_cannon = new LionCannon;
    // 发射狮吼炮
    lion_cannon->aimAndLock();
    lion_cannon->fire();
    delete lion_cannon;
    return 0;
}
```



## 享元模式

`拳骨陨石·流星群`是卡普的战斗招式之一，即**连续不断地向敌人投掷炮弹，其效果就如流星砸向敌人一般**。我们用程序来复刻这个场景，**其中出现频率最高的是`炮弹`**，我们需要考虑`内存的消耗问题`

- 每个炮弹都是一个对象，每个对象都会占用一块内存
- 炮弹越多，占用的内存就越大，如果炮弹足够多可能会出现内存枯竭问题
- 假设内存足够大，频繁的创建炮弹对象，会影响游戏的流畅度，性能低

关于游戏中的炮弹，应该有以下一些需要处理的`属性`：

- 炮弹的坐标

- 炮弹的速度

- 炮弹的颜色渲染

- 炮弹的精灵图**（就是一张大图上有很多小的图片，通过进行位置的控制，从大图中取出想要的某一张小的图片）**

  ![https://subingwen.cn/design-patterns/flyweight/bom.png](./assets/bom.png)

上面就是一张关于炮弹爆炸过程的精灵图片，假设一张炮弹的精灵图片有200k，那么1000个这样的炮弹占用的内存就是200M，这对于内存的消耗是非常惊人的。

游戏中制作一个炮弹需要的数据在上面已经分析出来了，在这**四部分数据**中有些属性是`动态`的，有些属性是`静态`的

- `静态资源`：**精灵图**和**渲染的颜色**
- `动态属性`：**坐标**和**速度**

对应的`动态资源`肯定是不能被复用，所有炮弹可共享的就是这些`静态资源`，**不论有多少炮弹，它们对应的精灵图和渲染颜色数据可以只有一份**，这样对于内存的开销就大大降低了。

这种设计思路就是`享元模式`

> `享元模式`：摒弃了**在每个对象中都保存所有的数据**的这种方式，通过`数据共享`（缓存）让有限的内存可以加载更多的对象。



用图片来解释`享元模式`：

- 在跷跷板的**左侧**每个对象使用的都是**独立内存**
- 而**右侧**所有对象都**共同使用了某一部分内存**

- 所以**左侧重右侧轻**，左侧占用内存多，右侧占用内存少。

![https://subingwen.cn/design-patterns/flyweight/flyweight-zh.png](./assets/flyweight-zh.png)

`享元模式`和`线程池`比较类似：

- **线程池**可以**复用线程**，有效避免了线程的频繁创建和销毁，减少了性能的消耗并提高了工作效率。
- **享元模式**中的**共享内存**也可以将其称之为缓存，这种模式中共享的是`对象`。

享元模式的`内在状态`与`外部状态`：

- 对象的常量数据通常被称为`内在状态`，其位于对象中，**其他对象只能读取但不能修改其数值**。
- 而对象的其他状态常常能**被其他对象“从外部”改变**，因此被称为`外在状态`。

> [!NOTE] 
>
> 使用享元模式一般建议**将内在状态和外在状态分离**，**将内在状态单独放到一个类中**，这种类我们可以将其称之为`享元类`。



### 类图

- `FlyweightBody`：享元基类

- `UniqueBomb`：彩蛋类
- `SharedBombBody`：炸弹类
- `BombBodyFactory`：享元工厂
- `LaunchBomb`：发射炸弹类

```mermaid
classDiagram

class UniqueBomb {
    +move(x:int, y:int, speed:int) void
    +draw(x:int, y:int) void
}

class FlyweightBody {
    #m_sprite : string
    #m_color : string
    +FlyweightBody(sprite:string)
    +move(x:int, y:int, speed:int) void
    +draw(x:int, y:int) void
    +~FlyweightBody()
}

class SharedBombBody {
    +move(x:int, y:int, speed:int) void
    +draw(x:int, y:int) void
}

class LaunchBomb {
    -m_x : int
    -m_y : int
    -m_speed : int
    -m_bomb : FlyweightBody*
    +LaunchBomb(body:FlyweightBody*)
    +getX() int
    +getY() int
    +getSpeed() int
    +setSpeed(speed:int) void
    +move(x:int, y:int) void
    +draw() void
}

class BombBodyFactory {
    -m_sharedMap : map~string, SharedBombBody*~
    +getSharedData(name:string) SharedBombBody*
    +~BombBodyFactory()
}

UniqueBomb --|> FlyweightBody
SharedBombBody --|> FlyweightBody
LaunchBomb o-- FlyweightBody
BombBodyFactory --> SharedBombBody

```





### 代码实现

#### 设计共享数据——炮弹

##### 享元基类——炸弹弹体

- 炮弹的共享数据其实就是享元模式中的`享元数据`

- 提供一个抽象的基类并在这个类中提供一套虚操作函数，这样在子类中就可以重写父类提供的虚函数，提供不同的处理动作了


```c++
// 享元基类
class FlyweightBody
{
public:
    FlyweightBody(std::string sprite) : m_sprite(sprite) {}
    virtual void move(int x, int y, int speed) = 0;
    virtual void draw(int x, int y) = 0;
    virtual ~FlyweightBody() {}
protected:
    // 这些都是享元数据
    std::string m_sprite;    // 精灵图片
    std::string m_color = std::string("black");     // 渲染颜色
};
```

###### 炸弹类

炸弹继承炸弹弹体，就可以使用炸弹弹体的`共享数据`

```c++
// 炸弹类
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
```

###### 彩蛋类

在很多游戏中，由于玩家触发了某个条件，此时系统会赠送给玩家一个彩蛋，这个彩蛋一般都是独一无二的。假设卡普在投掷炸弹的过程中，路飞通过自己的橡胶果实能力连续接住了10个炸弹，并将其反弹出去，这个时候卡普投出的某一个炸弹就会变成一个彩蛋**（卡普最后扔出的超巨型炸弹也可以视为是一个彩蛋）**，对于彩蛋的处理我们的分析如下：

- 这个彩蛋拥有和炸弹**不一样的外观**（使用的精灵图不同）
- 不论是炸弹还是彩蛋，对于卡普来说对它们的**处理动作是一样的**
- 炸弹爆炸会造成伤害，彩蛋爆炸会给玩家提供奖励或者造成非常严重的伤害或开启一段支线剧情等

通过上述的三点分析，我们可以得出结论，彩蛋和炸弹有相同的处理动作，只不过在细节处理上略有不同，所以彩蛋也继承炸弹弹体类

```c++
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
```

##### 发射炸弹类

- 有了`享元基类`，卡普就可以基于这部分**静态资源**扔一枚炮弹出去了，定义一个**发射炸弹的类**

- 由于发射出的每一枚**型号相同的炮弹**它们的**外形都是相同的**，所以这些炸弹可以**共享同一个弹体对象**（在类内部没有创建`SharedBombBody 类对象`）。

  对于炸弹被发射出去之后它的**坐标以及速度肯定是会变化的**，所以在上面的`LaunchBomb 类`中添加了对应的`get`和`set`方法。

```c++
// 发射炮弹
class LaunchBomb
{
public:
    // 依赖注入：注入享元基类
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
```

##### 享元工厂

- 假设**炮弹有很多种型号**，此时就需要有很多张精灵图，也就是说`SharedBombBody 类型`的对象对应也应该有很多个，此时我们就可以再添加一个`享元工厂类`，专门用来**生产这些共享的享元类对象**。
- 在享元工厂内部有一个`map 容器`，用于存储各种型号的炮弹的享元数据，这个享元工厂就相当于一个`对象池`，当调用了`getSharedData(string name)`函数之后，如果能够从`map 容器`找到`name`对应的享元对象就返回该对象，如果找不到就创建一个新的享元对象并储存起来，这样就可以实现对象的复用了。

```c++
// 享元工厂类
class BombBodyFactory
{
public:
    SharedBombBody* getSharedData(string name)
    {
        SharedBombBody* data = nullptr;
        // 遍历容器
        for (auto item : m_bodyMap)
        {
            if (item.first == name)
            {
                // 找到了
                data = item.second;
                cout << "正在复用 <" << name << ">..." << endl;
                break;
            }
        }
        if (data == nullptr)
        {
            data = new SharedBombBody(name);
            cout << "正在创建 <" << name << ">..." << endl;
            m_bodyMap.insert(make_pair(name, data));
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
    map<string, SharedBombBody*> m_bodyMap;
};
```

##### 主程序

最后就可以把炮弹制作出来并让其在游戏中按照指定的轨迹运动了:

```c++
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
```



## 代理模式

> `代理模式`：为其他对象提供一种代理，以控制对这个对象的访问



### 类图

如果我们想要用代理模式来描述一下电话虫的行为，里边有如下几个细节：

- **说话的人**是一个对象，**电话虫**也是一个对象，电话虫模拟的是说话的人
- 说话的人和电话虫有**相同的行为**，所以需要为二者提供一个**抽象类**
- **电话虫**是在为**说话的人**办事，所以电话虫和说话人应该有`关联关系`。

所以得到类图：

- `Communication`：通话的抽象类
- `Speaker`：`说话的人`类
- `DenDenMushi`：电话虫类

```mermaid
classDiagram

class Communication {
    <<abstract>>
    +communicate() void
    +~Communication()
}

class Speaker {
    +communicate() void
}

class DenDenMushi {
    -m_isStart : bool
    -m_speaker : Speaker*
    +DenDenMushi()
    +~DenDenMushi()
    +isStart() bool
    +communicate() void
}

Speaker --|> Communication
DenDenMushi --|> Communication
DenDenMushi --> Speaker

```





### 代码实现

- `通话的抽象类`

  ```c++
  // 抽象通信类
  class Communication
  {
  public:
      virtual void communicate() = 0; //通话
      virtual ~Communication() = default;
  };
  ```

- 根据这个抽象类，派生出两个子类：`讲话者类`和`电话虫类`

  ```c++
  // 讲话的人
  class Speaker : public Communication
  {
  public:
      void communicate() override
      {
          cout << "开始说话..." << endl;
          cout << "通话时发生了一些列的表情变化..." << endl;
      }
  };
  ```

  ```c++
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
  ```

- `主函数`：

  ```c++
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
  ```

  上面的测试程序中一共使用了两种方式进行通信，第二种使用的是代理模式，**我们可以在代理类中有效的管理被代理的对象的工作的时机，但是并没有改变被代理的对象的行为**。




# 行为模式

## 责任链模式

巴洛克工作社是个犯罪公司，其组织结构是：

![https://subingwen.cn/design-patterns/chain/image-20220914113334747.png](./assets/image-20220914113334747.png)

巴洛克工作社是个犯罪公司，但是其内部的组织结构和分工是非常明确的。假设大聪明是这个组织中最卑微的`百万长者`，那么有任何需求都需要向上级汇报等待审批，比如`请假、涨工资、离职`等，对于不同的请求，各个层级的领导也有不同的审批权限：

- **请假**：直接上级有权进行处理
- **涨工资**：只有副社长和社长有权利进行处理
- **离职**：只有社长有权利进行处理

也就是说对于某个员工的请求可能需要一级一级向上传递，如果有权处理那就将其处理掉，如果无权处理还需继续向上传递该请求。**像上面这种将对象连成一条链，并沿着这条链传递请求，直到链上有一个对象将请求处理掉为止，这种处理数据的模式叫做`责任链模式`。使用这种模式有一个好处：处理者可以决定不再沿着链传递请求，这可高效地取消所有后续处理步骤。**

`责任链`会将特定行为转换为被称作`处理者`的独立对象。在巴洛克工作社这个例子中，**每个审批步骤都可被抽取为仅有单个方法的类**，并执行审批操作，请求及其数据则会被作为参数传递给该方法。



### 类图

大聪明是巴洛克工作社最底层的一个小坏蛋，因为总干坏事儿受到了良心的谴责，所以要请假，被顶头上司批准，随后提出涨工资，被罗宾（副社长）拒绝，最后提出离职被克洛克达尔（社长）拒绝。下面作为程序猿的我基于责任链模式写一段代码来描述一下大聪明的遭遇。

- `RequestType`：请求类型，包括请假、涨薪、辞职
- `AbstractManager`：抽象的管理者节点类
- `Manager`、`CEO`、`BOSS`：管理者节点类的具体实现类，**有上下级关系**

- `DaCongMing`：给管理者节点发送请求(请假、涨薪、辞职)，相当于一个`测试类`

```mermaid
classDiagram

class DaCongMing {
    +request(type: RequestType, manager: AbstractManager) void
}

class AbstractManager {
    #m_next : AbstractManager*
    +setNext(next: AbstractManager*) void
    +handleRequest(type: RequestType) void
    +~AbstractManager()
}

class Manager {
    +handleRequest(type: RequestType) void
}

class Boss {
    +handleRequest(type: RequestType) void
}

class CEO {
    +handleRequest(type: RequestType) void
}

class RequestType {
    <<enumeration>>
    QingJia
    ZhangXin
    CiZhi
}

DaCongMing ..> AbstractManager
DaCongMing ..> RequestType
AbstractManager ..> RequestType

AbstractManager <|-- Manager
AbstractManager <|-- Boss
AbstractManager <|-- CEO

AbstractManager --> AbstractManager : 上一个关联下一个

```





### 代码实现

#### 执剑人

在**责任链模式**中，**每个节点都有相同的处理动作（处理函数）**，只不过因为每个节点的权限、地位不同，（在处理函数内部）这个请求可能被处理了，也可能没有被处理，所以这些节点应该有一个共同的基类，也就是一个`抽象的管理者节点类`：

```c++
// 请求类型
enum class RequestType:char
{
    QingJia,    // 请假
    ZhangXin,   // 涨薪
    CiZhi       // 辞职
};

// 抽象的管理者节点类
class AbstractManager
{
public:
    virtual ~AbstractManager() {}

    // 用于将各个节点连接起来
    void setNext(AbstractManager* manager)
    {
        m_next = manager;
    }

    // 处理请求
    virtual void handleRequest(RequestType type) = 0;
protected:
    AbstractManager* m_next = nullptr;
};
```

- 在巴洛克工作社中`不同等级的管理者`权利也不同，下面需要根据管理者的权限将处理任务的函数实现出来：

  - **初级管理员**

    ```c++
    // 初级管理者
    class Manager : public AbstractManager
    {
    public:
        void handleRequest(RequestType type)
        {
            switch (type)
            {
            case RequestType::QingJia:
                std::cout << "请假: 同意请假，好好休息~~~" << std::endl;
                break;
            case RequestType::ZhangXin:
                std::cout << "涨薪: 这个我得请示一下咱们CEO..." << " ====> ";
                m_next->handleRequest(type);
                break;
            case RequestType::CiZhi:
                std::cout << "辞职: 我给你向上级反应一下..." << " ====> ";
                m_next->handleRequest(type);
                break;
            default:
                break;
            }
        }
        // 定义上下级关系在主函数
    };
    ```

  - **CEO**

    ```c++
    // CEO
    class CEO : public AbstractManager
    {
    public:
        void handleRequest(RequestType type)
        {
            switch (type)
            {
            case RequestType::QingJia:
                std::cout << "请假: 同意请假, 下不为例..." << std::endl;
                break;
            case RequestType::ZhangXin:
                std::cout << "涨薪: 你工资不少了, 给你个购物券吧..." << std::endl;
                break;
            case RequestType::CiZhi:
                std::cout << "辞职: 这个我得问问咱们老板..." << " ====> ";
                m_next->handleRequest(type);
                break;
            default:
                break;
            }
        }
        // 定义上下级关系在主函数
    };
    ```

  - **老板**

    ```c++
    // 老板
    class Boss : public AbstractManager
    {
    public:
        void handleRequest(RequestType type)
        {
            switch (type)
            {
            case RequestType::QingJia:
                std::cout << "请假: 只有工作才能实现人生价值，回去好好坚守岗位！！！" << std::endl;
                break;
            case RequestType::ZhangXin:
                std::cout << "涨薪: 钱财乃身外之物, 要视其如粪土!!!" << std::endl;
                break;
            case RequestType::CiZhi:
                std::cout << "辞职: 巴洛克工作社就是你的家, 这次把你留下, 下次别再提了!!!" << std::endl;
                break;
            default:
                break;
            }
        }
        // 定义上下级关系在主函数
    };
    ```

#### 大聪明

大聪明作为巴洛克工作社中一个身份卑微的小弟，也对应一个类，通过这个类中提供的函数就可以向领导提出请求了:

```c++
// 卑微的大聪明
class DaCongMing
{
public:
    // 发送请求
    void request(RequestType type, AbstractManager* manager)
    {
        manager->handleRequest(type);
    }
};
```

#### 主程序——大聪明请假

```c++
int main()
{
    Manager* manager = new Manager;
    CEO* ceo = new CEO;
    Boss* boss = new Boss;
    // 设置关联关系
    manager->setNext(ceo);
    ceo->setNext(boss);

    // 卑微的大聪明的请求
    DaCongMing* boy = new DaCongMing;
    std::cout << "========== 大聪明向顶头上司提要求 ==========" << std::endl;
    boy->request(RequestType::QingJia, manager);
    boy->request(RequestType::ZhangXin, manager);
    boy->request(RequestType::CiZhi, manager);
    std::cout << "========== 大聪明越级找CEO提要求 ==========" << std::endl;
    boy->request(RequestType::QingJia, ceo);
    boy->request(RequestType::ZhangXin, ceo);
    boy->request(RequestType::CiZhi, ceo);
    std::cout << "========== 大聪明直接找BOSS提要求 ==========" << std::endl;
    boy->request(RequestType::QingJia, boss);
    boy->request(RequestType::ZhangXin, boss);
    boy->request(RequestType::CiZhi, boss);

    delete boy;
    delete manager;
    delete ceo;
    delete boss;

    return 0;
}
```

**执行结果**：

```bash
========== 大聪明向顶头上司提要求 ==========
请假: 同意请假，好好休息~~~
涨薪: 这个我得请示一下咱们CEO... ====> 涨薪: 你工资不少了, 给你个购物券吧...
辞职: 我给你向上级反应一下... ====> 辞职: 这个我得问问咱们老板... ====> 辞职: 巴洛克工作社就是你的家, 这次把你留下, 下次
别再提了!!!
========== 大聪明越级找CEO提要求 ==========
请假: 同意请假, 下不为例...
涨薪: 你工资不少了, 给你个购物券吧...
辞职: 这个我得问问咱们老板... ====> 辞职: 巴洛克工作社就是你的家, 这次把你留下, 下次别再提了!!!
========== 大聪明直接找BOSS提要求 ==========
请假: 只有工作才能实现人生价值，回去好好坚守岗位！！！
涨薪: 钱财乃身外之物, 要视其如粪土!!!
辞职: 巴洛克工作社就是你的家, 这次把你留下, 下次别再提了!!!
```



## 命令模式

我们来写一个在餐厅点餐的小程序，分析需求：

- 允许顾客点多个菜，点餐完毕后，厨师才开始制作
- 点餐过程中需要及时提醒顾客，这个菜现在是不是可以制作（可能原材料用完了）
- 需要有点餐记录，结账的时候用
- 顾客可以取消已下单但是还没有制作的菜

![https://subingwen.cn/design-patterns/command/command-comic-1.png](./assets/command-comic-1.png)

如果想要实现上述的需求，需要在程序中准备如下几个对象：

- 顾客（命令的创建者）

- 替顾客下单的`服务员路飞`（命令的调用者）
- 给顾客炒菜的`厨师哲普`（命令的执行者）
- 由路飞写好的`顾客点餐列表`（命令数据结构）

我们可以将**顾客的点餐列表**看作是一个`待执行的命令的列表`，这样就可以总结出三者之间的关系了：`厨师哲普`是这些**命令的接收者和执行者**，`路飞是`这些**命令的调用者**。如果没有这张点餐列表，路飞需要非常频繁地穿梭在餐厅与厨房之间，而且哪个顾客点了什么菜也容易弄混，从某种程度上讲这个点餐列表就相当于一个任务队列。

> `命令模式`：将**请求**转换为一个包含与请求相关的所有信息的独立对象，通过这个转换能够让使用者根据不同的请求将客户参数化、 延迟请求执行或将请求放入队列中或记录请求日志， 且能实现可撤销操作



### 类图

命令模式最大的特点就是`松耦合`设计，它有以下几个优势：

- 使用这种模式可以很容易地设计出一个**命令队列**（对应路飞类中的点餐列表）
- 可以很容易的**将命令记录到日志中**（对应例子中的账单信息）、
- 允许**接收请求的一方**决定是否要**否决请求**（对应例子中的鱼香肉丝）
- 可以很容易的实现对**请求的撤销和重做**（对应例子中的撤单函数）

其中：

- `CookerZeff`：**命令接收者**（Receiver），提供具体做菜的业务函数，是命令最终执行者
- `WaiterLuffy`：**命令调用者**（Invoker），负责保存订单并在合适时机统一执行命令

- `AbstractCommand`：**抽象命令类**（Command），定义统一执行接口并保存接收者引用

- `DSXCommand`, `GBJDCommand`, `YXRSCommand`, `HSPGCommand`：**具体命令类**（ConcreteCommand）

```mermaid
classDiagram

class CookerZeff {
    +makeDSX() void
    +makeGBJD() void
    +makeYXRS() void
    +makeHSPG() void
}

class WaiterLuffy {
    -m_cmdList : map<int, list<AbstractCommand*>>
    +setOrder(index:int, cmd:AbstractCommand*) void
    +cancelOrder(index:int, cmd:AbstractCommand*) void
    +checkOut(index:int) void
    +notify(index:int) void
}

class AbstractCommand {
    #m_cooker : CookerZeff*
    +AbstractCommand(receiver:CookerZeff*)
    +excute() void
    +name() string
}

class DSXCommand {
    +excute() void
    +name() string
}

class GBJDCommand {
    +excute() void
    +name() string
}

class YXRSCommand {
    +excute() void
    +name() string
}

class HSPGCommand {
    +excute() void
    +name() string
}

CookerZeff <-- AbstractCommand : receiver
WaiterLuffy --> AbstractCommand : use

AbstractCommand <|-- DSXCommand
AbstractCommand <|-- GBJDCommand
AbstractCommand <|-- YXRSCommand
AbstractCommand <|-- HSPGCommand

```





### 代码实现

> 在命令模式中，
>
> 服务员类是`命令的调用者`，
>
> 顾客`（创建命令的人）`点餐完成之后服务员调用这些命令，
>
> `命令的接收者`也是执行者 – 厨师就开始给顾客做菜了。

#### 命令的执行者——厨师哲普

> 厨师类是命令模式中`命令的接收者`，收不到**命令**厨师是不能工作的。

```c++
// 厨师哲普
class CookerZeff
{
public:
    void makeDSX()
    {
        std::cout << "开始烹饪地三鲜...";
    }
    void makeGBJD()
    {
        std::cout << "开始烹饪宫保鸡丁...";
    }
    void makeYXRS()
    {
        std::cout << "开始烹饪鱼香肉丝...";
    }
    void makeHSPG()
    {
        std::cout << "开始烹饪红烧排骨...";
    }
};
```

#### 点餐`命令的抽象类`

命令模式中顾客每点一道美食对应的就是一个命令，

虽然每次点的食物不同，但**点餐这个动作是不变的**。

因此我们可以先定义一个关于`点餐命令的基类`

```c++
// 点餐的命令 - 抽象类
class AbstractCommand
{
public:
    AbstractCommand(CookerZeff* receiver) : m_cooker(receiver) {}
    virtual void excute() = 0;
    virtual string name() = 0;
    ~AbstractCommand() {}
protected:
    CookerZeff* m_cooker = nullptr;
};
```

##### 具体的命令——地三鲜

```c++
// 地三鲜的命令
class DSXCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeDSX();
    }

    std::string name() override
    {
        return "地三鲜";
    }
};
```

##### 具体的命令——鱼香肉丝

```c++
// 鱼香肉丝的命令
class YXRSCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeYXRS();
    }

    std::string name() override
    {
        return "鱼香肉丝";
    }
};
```

##### 具体的命令——红烧排骨

```c++
// 红烧排骨的命令
class HSPGCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeHSPG();
    }

    std::string name() override
    {
        return "红烧排骨";
    }
};
```

可以看到在这四个子类中，分别重写父类的纯虚函数`excute()`，在该函数内部通过关联的厨师对象分别制作出了**地三鲜、宫保鸡丁、鱼香肉丝、红烧排骨**。



#### 命令的调用者——服务员路飞

顾客点餐并不直接和厨师产生交集，而是通过服务员完成的，所以通过服务员类需要实现`点餐、沟通、取消订单、结账`等功能，下面是关于路飞这个服务员类的定义：

```c++
// 服务器路飞 - 命令的调用者
class WaiterLuffy
{
public:
    // 下单
    void setOrder(int index, AbstractCommand* cmd)
    {
        std::cout << index << "号桌点了" << cmd->name() << std::endl;
        if (cmd->name() == "鱼香肉丝")
        {
            std::cout << "没有鱼了, 做不了鱼香肉丝, 点个别的菜吧..." << std::endl;
            return;
        }
        // 没找到该顾客
        if (m_cmdList.find(index) == m_cmdList.end())
        {
            std::list<AbstractCommand*> mylist{ cmd };
            m_cmdList.insert(make_pair(index, mylist));
        }
        else
        {
            m_cmdList[index].push_back(cmd);
        }
    }
    // 取消订单
    void cancelOrder(int index, AbstractCommand* cmd)
    {
        if (m_cmdList.find(index) != m_cmdList.end())
        {
            m_cmdList[index].remove(cmd);
            std::cout << index << "号桌, 撤销了" << cmd->name() << std::endl;
        }
    }
    // 结账
    void checkOut(int index)
    {
        std::cout << "第[" << index << "]号桌的顾客点的菜是: 【";
        for (const auto& item : m_cmdList[index])
        {
            std::cout << item->name();
            if (item != m_cmdList[index].back())
            {
                std::cout << ", ";
            }
        }
        std::cout << "】" << std::endl;
    }
    // 为几号桌上菜
    void notify(int index)
    {
        for (const auto& item : m_cmdList[index])
        {
            item->excute();
            std::cout << index << "号桌" << std::endl;
        }
    }
private:
    // 存储顾客的下单信息
    std::map<int, std::list<AbstractCommand*>> m_cmdList;
};
```

在路飞对应的服务员类中，通过一个`map 容器`保存了所有顾客的下单信息，`key 值是顾客就餐的餐桌编号, value 值存储的是顾客所有的点餐信息。并且这个 value 是一个 list 容器，用于存储某个顾客的所有的点餐信息`。

顾客点餐的时候，每点一个菜都会对应一个`AbstractCommand* 类型的命令对象`，这个类有很多子类，在容器中实际存储的是这个类的子类对象，此处用到了多态。



#### 主函数

```c++
int main()
{
    CookerZeff* cooker = new CookerZeff;
    WaiterLuffy* luffy = new WaiterLuffy;

    YXRSCommand* yxrs = new YXRSCommand(cooker);
    DSXCommand* dsx = new DSXCommand(cooker);
    HSPGCommand* hspg = new HSPGCommand(cooker);

    std::cout << "=================== 开始点餐 ===================" << std::endl;
    luffy->setOrder(1, yxrs);
    luffy->setOrder(1, dsx);
    luffy->setOrder(1, hspg);
    luffy->setOrder(2, dsx);
    luffy->setOrder(2, hspg);
    std::cout << "=================== 撤销订单 ===================" << std::endl;
    luffy->cancelOrder(1, dsx);
    std::cout << "=================== 开始烹饪 ===================" << std::endl;
    luffy->notify(1);
    luffy->notify(2);
    std::cout << "=================== 结账 ===================" << std::endl;
    luffy->checkOut(1);
    luffy->checkOut(2);

    return 0;
}
```



## 迭代器模式

百兽海贼团的结构是一个树状结构，而且人员众多。假设我们要将百兽海贼团中的成员逐一遍历一遍，应该如何处理呢？

![https://subingwen.cn/design-patterns/iterator/problem2.png](./assets/problem2.png)

如果按照海贼团的等级划分来存储这些团员信息，遍历他们有两种方式：`深度优先搜索`和`广度优先搜索`；如果存储海贼团成员信息的时候使用的是线性表或者其他结构，现有的遍历算法可能就不再适用了，`最优的解决方案就是将集合与它对应的遍历算法解耦`。

> `迭代器模式`：能够**顺序访问一个集合对象中的各个元素**，而又不**暴露该集合底层的表现形式**（列表、栈、树、图等）。


![https://subingwen.cn/design-patterns/iterator/iterator-zh.png](./assets/iterator-zh.png)



### 类图

- `Node`：最基本的数据结构，用于存放每个船员的信息
- `MyList`：双向链表类，与Iterator是双向包含的关系

- `Iterator`：抽象的迭代器类，与Iterator是双向包含的关系
- `ForwardIterator`, `ReverseIterator`：具体的迭代器实现

```mermaid
classDiagram

class Node {
    +string name
    +Node* next
    +Node* prev
    +Node(name:string)
}

class MyList {
    +int m_count
    +Node* m_head
    +Node* m_tail
    +getCount() int
    +head() Node*
    +tail() Node*
    +insert(item:Node*, data:string) Node*
    +pushFront(data:string) Node*
    +pushBack(data:string) Node*
    +getIterator(isReverse:bool) Iterator*
}

class Iterator {
    #MyList* m_list
    #Node* m_current
    +Iterator(mylist:MyList*)
    +current() Node*
    +first() Node*
    +next() Node*
    +isDone() bool
    +~Iterator()
}

class ForwardIterator {
    +first() Node*
    +next() Node*
    +isDone() bool
}

class ReverseIterator {
    +first() Node*
    +next() Node*
    +isDone() bool
}

MyList ..> Iterator

Node <-- MyList
MyList <-- Iterator
Node <-- Iterator

Iterator <|-- ForwardIterator
Iterator <|-- ReverseIterator

```





### 代码实现

#### 定义数据结构——集结部队

迭代器模式主要是用来进行数据的遍历，对于凯多的百兽海贼团来说，需要有一个容器将海贼团的成员存储起来，这里我们选择使用`双向链表`**（因为STL容器都携带了各自的迭代器，不需要我们再为其提供新的迭代器）**。

- `数据结构 Node.h`

  ```c++
  #pragma once
  #include <string>
  
  // 定义一个链表节点
  struct Node
  {
      Node(std::string n) : name(n) {}
      std::string name;
      Node* next = nullptr;
      Node* prev = nullptr;
  };
  ```

- `双向链表 MyList.h`

  ```c++
  #pragma once
  #include <string>
  using namespace std;
  
  // 双向链表
  class MyList
  {
  public:
      // 插入到某个中间节点之前
      Node* insert(Node* item, string data);
  
      // 插入到链表头部
      Node* pushFront(string data);
  
      // 插入到链表尾部
      Node* pushBack(string data);
  
      inline int getCount()
      {
          return m_count;
      }
  
      inline Node* head()
      {
          return m_head;
      }
  
      inline Node* tail()
      {
          return m_tail;
      }
  private:
      Node* m_head = nullptr; // 头节点指针
      Node* m_tail = nullptr; // 尾节点指针
      int m_count = 0;
  };
  ```

- `MyList.cpp`

  ```c++
  #include "IteratorMode/MyList.h"
  
  // 在链表中间插入
  Node* MyList::insert(Node* item, string data)
  {
      Node* node = nullptr;
      // 如果插入的位置是头部
      if (item == m_head)
      {
          node = pushFront(data);
      }
      else
      {
          node = new Node(data);
          node->next = item;
          node->prev = item->prev;
          // 重新连接item节点
          item->prev->next = node;
          item->prev = node;
          m_count++;
      }
  
      m_count++;
      return node;
  }
  
  // 插入到链表头部
  Node* MyList::pushFront(string data)
  {
      Node* node = new Node(data);
      // 空链表
      if (m_head == nullptr)
      {
          m_head = m_tail = node;
      }
      else
      {
          node->next = m_head;
          m_head->prev = node;
          m_head = node;
      }
      m_count++;
      return node;
  }
  
  Node* MyList::pushBack(string data)
  {
      Node* node = new Node(data);
      // 空链表
      if (m_tail == nullptr)
      {
          m_head = m_tail = node;
      }
      else
      {
          m_tail->next = node;
          node->prev = m_tail;
          m_tail = node;
      }
      m_count++;
      return node;
  }
  ```



#### 定义迭代器——准备检阅

如果想要遍历上面的链表集合，有两种方式：一种是`正向遍历`，一种是`逆向遍历`，**不论哪一种遍历方式它们都对应相同的操作接口，所以需要先提供一个`抽象的迭代器基类`。通过代器接口访问上面的双向链表的时候，我们只知道它是一个容器，至于其内部的数据结构已经全部被隐藏了。**

- `抽象的迭代器类 Iterator.h`

  ```c++
  #pragma once
  #include <IteratorMode/MyList.h>
  
  // 抽象的迭代器类
  class Iterator
  {
  public:
      Iterator(MyList* mylist) : m_list(mylist) {}
      virtual ~Iterator()  = default;
  
      // 得到遍历到的当前节点
      Node* current()
      {
          return m_current;
      }
  
      // 正向遍历时：得到链表的头结点
      // 逆向遍历时：得到链表的尾结点
      virtual Node* first() = 0;
  
      // 正向遍历时：得到当前节点的后继节点
      // 逆向遍历时：得到当前节点的前驱节点
      virtual Node* next() = 0;
  
      // 判断遍历是否结束了
      virtual bool isDone() = 0;
  
  protected:
      MyList* m_list = nullptr;   // 要遍历的数据结构（这里是双向链表）
      Node* m_current = nullptr;  // 遍历到的当前节点
  };
  ```

- `迭代器类的实现类`

  - **正向迭代器**

    ```c++
    // 正向迭代器
    class ForwardIterator : public Iterator
    {
    public:
        using Iterator::Iterator;
        Node* first() override
        {
            m_current = m_list->head();
            return m_current;
        }
        Node* next() override
        {
            m_current = m_current->next;
            return m_current;
        }
        bool isDone() override
        {
            return m_current == m_list->tail()->next;
        }
    };
    ```

  - **逆向迭代器**

    ```c++
    // 逆向迭代器
    class ReverseIterator : public Iterator
    {
    public:
        using Iterator::Iterator;
        Node* first() override
        {
            m_current = m_list->tail();
            return m_current;
        }
        Node* next() override
        {
            m_current = m_current->prev;
            return m_current;
        }
        bool isDone() override
        {
            return m_current == m_list->head()->prev;
        }
    };
    ```

由于现在`迭代器类Iterator`和`链表类MyList`是**相互包含**的关系，所以尽量不要让这两个类的头文件互相包含，在上面的`MyList 类`中**第13行**只是对 `Iterator 迭代器类`进行了声明，保证编译器能够识别出第36行的返回值类型即可。

- 在 `源文件 MyList.cpp`中添加：

  ```c++
  // 获取迭代器
  Iterator* MyList::getIterator(bool isReverse)
  {
      Iterator* iterator = nullptr;
      if (isReverse)
      {
          iterator = new ReverseIterator(this);
      }
      else
      {
          iterator = new ForwardIterator(this);
      }
      return iterator;
  }
  ```

#### 主程序

```c++
#include <iostream>
#include <vector>

#include "IteratorMode/MyList.h"
#include "IteratorMode/Iterator.h"

int main()
{
    std::vector<std::string> nameList{
        "烬", "奎因", "杰克", "福兹·弗", "X·德雷克",
        "黑色玛利亚", "笹木", "润媞", "佩吉万",
        "一美", "二牙", "三鬼", "四鬼", "五鬼",
        "六鬼", "七鬼", "八茶", "九忍","十鬼"
    };
    MyList mylist;
    for (int i = 0; i < nameList.size(); ++i)
    {
        mylist.pushBack(nameList.at(i));
    }
    // 遍历
    Iterator* it = mylist.getIterator(true);
    std::cout << "检阅开始, 凯多: 同志们辛苦啦~~~~~" << std::endl;
    for (auto begin = it->first(); !it->isDone(); it->next())
    {
        std::cout << "   " << it->current()->name << "say: 为老大服务!!! " << std::endl;
    }
    std::cout << std::endl;
    delete it;
    return 0;
}
```



## 中介者模式

> `中介者模式`可以减少对象之间混乱无序的依赖关系，从而使其**耦合松散**，限制对象之间的直接交互，迫使它们通过一个中介者对象进行合作

如果不使用**中介者模式**，各个国家之间的关系就是一个**网状结构**，关系错综复杂，这样的系统也很难容易维护。有了中介者对象，可以将系统的网状结构变成**以中介者为中心的放射形结构**。每个具体的对象不再通过直接的联系与另一对象发生相互作用，而是通过中介者对象与另一个对象发生相互作用。

> [!IMPORTANT]
>
> 当一些对象和其他对象`紧密耦合`以致难以对其进行修改时；
>
> 当组件因过于依赖其他组件而无法在不同应用中复用时；
>
> 当为了能在不同情景下复用一些基本行为，导致需要被迫创建大量组件子类时
>
> 都可使用`中介者模式`。

### 类图

假设我们要实现一个`世界政府（这就是一个中介者）`，世界政府有170个以上加盟国

- `Country`：国家抽象类
- `Alabasta`, `Dressrosa`, `Lulusia`, `Kamabaka`：国家抽象类的具体实现（真实的国家）
- `MediatorOrg`：抽象的中介机构
- `WorldGovt`、`GeMingArmy`：中介机构的具体实现

```mermaid
classDiagram

class Country {
    #MediatorOrg* m_mediator
    +declare(msg:string, country:string) void
    +setMessage(msg:string) void
    +getName() string
    +~Country()
}

class Alabasta {
    +declare(msg:string, country:string) void
    +setMessage(msg:string) void
    +getName() string
}

class Dressrosa {
    +declare(msg:string, country:string) void
    +setMessage(msg:string) void
    +getName() string
}

class Kamabaka {
    +declare(msg:string, country:string) void
    +setMessage(msg:string) void
    +getName() string
}

class Lulusia {
    +declare(msg:string, country:string) void
    +setMessage(msg:string) void
    +getName() string
}

class MediatorOrg {
    #map~string,Country*~ m_countryMap
    +addMember(country:Country*) void
    +declare(msg:string, country:Country*, name:string) void
    +~MediatorOrg()
}

class WorldGovt {
    +declare(msg:string, country:Country*, name:string) void
}

class GeMingArmy {
    +declare(msg:string, country:Country*, name:string) void
}

Alabasta --|> Country
Dressrosa --|> Country
Kamabaka --|> Country
Lulusia --|> Country

MediatorOrg <|-- WorldGovt
MediatorOrg <|-- GeMingArmy

Country --> MediatorOrg
MediatorOrg --> Country
```



### 代码实现

#### 国家抽象类

因为每个国家都有自己的诉求，所以必须得给这些`国家`提供一个**抽象的基类**：

- `抽象国家类 Country.h`：

  ```c++
  // 声明抽象的中介机构类
  class MediatorOrg;
  
  // 抽象国家类
  class Country
  {
  public:
      Country(MediatorOrg* mediator) : m_mediator(mediator) {}
  
      virtual ~Country() {}
  
      // 各个国家可以通过这个函数发表不同的声明，强调立场，维护自身利益
      virtual void declare(std::string msg, std::string country) = 0;
  
      // 通过这个函数向外界发布的关于自己国家的信息
      virtual void setMessage(std::string msg) = 0;
  
      // 得到当前国家的名字
      virtual std::string getName() = 0;
  
  protected:
      // 加入的中介者组织
      MediatorOrg* m_mediator = nullptr;
  };
  ```



#### 中介者抽象类

- 海贼王世界有很多个`中介者`

  - `世界政府`：充当了一个中间人的角色，用于调解各个国家之间的关系。

  - `革命军组织`：有一些国家并没有屈服于世界政府的淫威，他们走到了世界政府的对立面加入到了路飞的老爸蒙奇·D·龙领导的**革命军组织**，试图推翻世界政府的统治。

不论是革命军还是世界政府他们都属于某一个组织，都可以充当中介者的角色，所以关于`中介者类`也可以定义出一个**抽象的基类**：

```c++
// 声明抽象的国家类
class Country;

// 抽象的中介机构
class MediatorOrg
{
public:
    // 添加国家对象到中介者对象中并保存起来
    void addMember(Country* country)

    // 在世中介机构类中，通过declare() 会将一个国家的声明转发给另一个国家
    // msg：发布声明的国家发布的信息
    // country：发布声明的国家的对象
    // name：中介者需要将声明转达给这个国
    virtual void declare(std::string msg, Country* country, std::string name = std::string()) = 0;

    virtual ~MediatorOrg() {}
protected:
    // 加入中介机构的国家的map
    // key 值存储的是国家的名字，value 值存储的是国家的对象
    std::map<std::string, Country*> m_countryMap;
};
```



#### 中介者的具体实现

世界政府就是一个中介者实例，所以可以让世界政府类继承上面的中介者抽象类，关于这个类的定义如下：

- `头文件 Mediator.h`

  ```c++
  // 声明Country类
  class Country;  // 在头文件中只需要对Country 国家类 进行声明即可, 不要包含它的头文件，否则会造成两个类的头文件交叉互相包含。
  
  // 中介机构的具体实现——世界政府
  class WorldGovt : public MediatorOrg
  {
  public:
      // 在世界政府类中，通过declare() 会将一个国家的声明转发给另一个国家
      // msg：发布声明的国家发布的信息
      // country：发布声明的国家的对象
      // name：中介者需要将声明转达给这个国家
      void declare(std::string msg, Country* country, std::string name = std::string()) override;
  };
  
  // 中介机构的具体实现——革命军
  class GeMingArmy : public MediatorOrg
  {
  public:
      void declare(std::string msg, Country* country, std::string name = std::string()) override;
  };
  ```

- `源文件 Mediator.cpp`

  ```c++
  /*
   * 基类，抽象的中介机构
  */
  // 基类的成员添加函数
  void MediatorOrg::addMember(Country* country)
  {
      m_countryMap.insert(make_pair(country->getName(), country));
  }
  
  /*
   * 世界政府
  */
  // 在子类中重写发表声明的函数
  void WorldGovt::declare(string msg, Country* country, string name)
  {
      if (m_countryMap.find(name) != m_countryMap.end())
      {
          string str = msg + "【来自: " + country->getName() + "】";
          m_countryMap[name]->setMessage(str);
      }
  }
  
  /*
   * 革命军
  */
  // 在子类中重写发表声明的函数
  void GeMingArmy::declare(string msg, Country* country, string name)
  {
      string str = msg + "【来自: " + country->getName() + "】";
      for (const auto& item : m_countryMap)
      {
          if (item.second->getName() == name)
          {
              item.second->setMessage(str);
              break;
          }
      }
  }
  ```



#### 国家类的具体实现

一共定义了四个字国家类分别是`Alabasta`、`Dressrosa`、`Lulusia`、`Kamabaka`，这四个国家在发布声明的时候不是直接发布，而是将消息给到了他们所信任的中介者对象，通过这个中介者对象将消息发布给对应的其他国家，这样国家和国家直接就实现了解耦合，更利于程序的维护和扩展。

```c++
// 阿拉巴斯坦
class Alabasta : public Country
{
public:
    using Country::Country;
    void declare(string msg, string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(string msg) override
    {
        cout << "阿拉巴斯坦得到的消息: " << msg << endl;
    }
    string getName() override
    {
        return "阿拉巴斯坦";
    }
};

// 德雷斯罗萨
class Dressrosa : public Country
{
public:
    using Country::Country;
    void declare(string msg, string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(string msg) override
    {
        cout << "德雷斯罗萨得到的消息: " << msg << endl;
    }
    string getName() override
    {
        return "德雷斯罗萨";
    }
};

// 露露西亚王国
class Lulusia : public Country
{
public:
    using Country::Country;
    void declare(string msg, string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(string msg) override
    {
        cout << "露露西亚得到的消息: " << msg << endl;
    }
    string getName() override
    {
        return "露露西亚";
    }
};

// 卡玛巴卡王国
class Kamabaka : public Country
{
public:
    using Country::Country;
    void declare(string msg, string country) override
    {
        m_mediator->declare(msg, this, country);
    }
    void setMessage(string msg) override
    {
        cout << "卡玛巴卡得到的消息: " << msg << endl;
    }
    string getName() override
    {
        return "卡玛巴卡";
    }
};
```



#### 主程序

```c++
#include "MediatorMode/Country.h"
#include "MediatorMode/Mediator.h"

int main()
{
    // 世界政府
    WorldGovt* world = new WorldGovt;
    Alabasta* alaba = new Alabasta(world);
    Dressrosa* dresa = new Dressrosa(world);
    // 世界政府添加成员
    world->addMember(alaba);
    world->addMember(dresa);
    // 世界政府成员发声
    alaba->declare("德雷斯罗萨倒卖军火, 搞得我国连年打仗, 必须给个说法!!!", dresa->getName());
    dresa->declare("天龙人都和我多弗朗明哥做生意, 你算老几, 呸!!!", alaba->getName());

    std::cout << "======================================" << std::endl;

    // 革命军
    GeMingArmy* geming = new GeMingArmy;
    Lulusia* lulu = new Lulusia(geming);
    Kamabaka* kama = new Kamabaka(geming);
    geming->addMember(lulu);
    geming->addMember(kama);
    lulu->declare("我草, 我的国家被伊姆毁灭了!!!", lulu->getName());

    delete world;
    delete alaba;
    delete dresa;
    delete geming;
    delete lulu;
    delete kama;
    return 0;
}
```

结果：

```bash
德雷斯罗萨得到的消息: 德雷斯罗萨倒卖军火, 搞得我国连年打仗, 必须给个说法!!!【来自: 阿拉巴斯坦】
阿拉巴斯坦得到的消息: 天龙人都和我多弗朗明哥做生意, 你算老几, 呸!!!【来自: 德雷斯罗萨】
======================================
露露西亚得到的消息: 我草, 我的国家被伊姆毁灭了!!!【来自: 露露西亚】
```



## 备忘录模式

> `备忘录模式`：在不破坏封装性的前提下，捕获一个对象的内部状态，并在该对象之外保存这个状态，这样以后在需要的时候就可以将该对象恢复到原先保存的状态。

关于备忘录模式在现实生活场景中也比较常用，比如：

- 游戏的进度存档

- 文本编辑器

  ![https://subingwen.cn/design-patterns/memento/problem1-zh.png](./assets/problem1-zh.png)

- 数据库的事务（出现错误时可以进行数据的回滚操作）



### 类图

比如说我们要给历史做存档，历史的进程有一定的脉络，作为程序猿的我们可以把历史拆分为这么几个部分：

- 历史中的亲历者（个人或群体）`【事件的主体】`
- 历史中发生的事情的来龙去脉`【事件的内容】`
- 记录历史的人`【事件的记录者】`

事务逻辑就是：

- 在**事件主体**上发生的事情就是**事件的内容**，
- **事件的内容**通过**事件记录者**进行`备份`。

**类图**：

- `Japanese `：事件的主体
- `History`：事件的内容
- `Recorder`：事件的记录者

```mermaid
classDiagram

class Japanese  {
    - string m_msg
    + void setState(string msg)
    + string getState()
    + History* saveHistory()
    + void getStateFromHistory(History* history)
    + void beiDaddyDa()
}

class History {
    - string m_msg
    + History(string msg)
    + string getHistory()
}

class Recorder {
    - map<int, History*> m_history
    + History* getHistory()
    + void addHistory(int index, History* history)
}

Japanese  ..> History
History <-- Recorder

```



### 代码实现

#### 历史类

> `历史类`并不需要记录所有的历史事件，而是用于**记录某一个历史事件**，原因很简单，这些事件是一个个发生的，所以就可以发生一件记录一件

```c++
// 历史备忘录类
class History
{
public:
    History(std::string msg) : m_msg(msg) {}

    std::string getHistory()
    {
        return m_msg;
    }
private:
    std::string m_msg;
};
```



#### 鬼子类

```c++
// 鬼子
class Japanese
{
public:
    // 代表鬼子在我国犯下了某一个罪行，参数对应的就是相关的描述
    void setState(std::string msg)
    {
        m_msg = msg;
    }

    // 得到鬼子犯下的罪行的相关信息
    std::string getState()
    {
        return m_msg;
    }

    void beiDaddyDa()
    {
        std::cout << "脚盆鸡被兔子狠狠地揍了又揍, 终于承认了它们之前不承认的这些罪行: " << std::endl;
    }

    // 将鬼子的罪行封装成一个历史对象，并通过返回值传出
    History* saveHistory()
    {
        return new History(m_msg);
    }

    // 从一个历史对象中，读出相关的历史信息
    void getStateFromHistory(History* history)
    {
        m_msg = history->getHistory();
    }
private:
    std::string m_msg;
};
```



#### 记录者类

对于发生的历史事件，需要记录者将其一条条保存下来，使其得以保存和被后人所知

`记录者`可以将其理解为一部被**拟人化的史书**，我们可以往里边**添加历史信息**也可以从中**获取历史信息**

```c++
// 记录者
class Recorder
{
public:
    // 添加历史信息，并保存
    void addHistory(int index, History* history)
    {
        m_history.insert(std::make_pair(index, history));
    }

    // 从备份信息中得到想要的历史信息
    History* getHistory(int index)
    {
        if (m_history.find(index) != m_history.end())
        {
            return m_history[index];
        }
        return nullptr;
    }
private:
    // 记录 历史信息 的数据结构
    std::map<int, History*> m_history;
};
```



#### 主程序

```c++
int main()
{
    // 事件的内容
    std::vector<std::string> msg{
        "不承认偷了中国的中医!!!",
        "不承认发动了侵华战争!!!",
        "不承认南京大屠杀!!!!",
        "不承认琉球群岛和钓鱼岛是中国的领土!!!",
        "不承认731部队的细菌和人体试验!!!",
        "不承认对我国妇女做出畜生行为!!!",
        "不承认从中国掠夺的数以亿计的资源和数以万计的文物!!!",
        "我干的龌龊事儿罄竹难书, 就是不承认......"
    };
    Japanese* japanese = new Japanese;
    Recorder* recorder = new Recorder;
    // 把小日本的罪行记录下来
    for (int i = 0; i < msg.size(); ++i)
    {
        // 事件主体 发生 【事件】
        japanese->setState(msg.at(i));      // 鬼子在我国犯下了某一个罪行
        History* history = japanese->saveHistory(); // 将鬼子的罪行封装成一个历史对象

        // 事件记录者 备份 事件的内容
        recorder->addHistory(i, history);
    }
    // 小日本被中国爸爸打
    japanese->beiDaddyDa();
    for (int i = 0; i < msg.size(); ++i)
    {
        japanese->getStateFromHistory(recorder->getHistory(i));
        std::cout << "  -- " << japanese->getState() << std::endl;
    }

    return 0;
}
```



## 观察者模式（发布-订阅模式）

摩根斯是海贼世界中一个比较神秘的人物，他是世界经济新闻社的社长，人称“大新闻摩根斯”。他总是能非常轻松地搞到第一手情报，将其印成报纸，并由自家的送报鸟把报纸送到世界各地：

- `消息的发布者`：摩根斯的新闻社
- `消息的观察者or订阅者`：于购买报纸的各国人民或者是海上的海贼

> `观察者模式`：允许我们定义一种**订阅机制**，可在对象事件发生时通知所有的**观察者对象**，使它们能够**自动更新**。观察者模式还有另外一个名字叫做“发布-订阅”模式

### 类图

- `NewAgency`：抽象发布者类**（新闻社）**
- `Morgans`, `Gossip`：发布者类的具体实现
- `Observer`：抽象订阅者类
- `Dragon`, `Shanks`, `Bartolomeo`：订阅者类的具体实现

```mermaid
classDiagram

class NewAgency {
    # list<Observer*> m_list
    + void attach(Observer* ob)
    + void detach(Observer* ob)
    + void notify(string msg)
    + ~NewAgency()
}

class Observer {
    # string m_name
    # NewsAgency* m_news = nullptr
    + Observer(string name, NewsAgency* news)
    + void unsubscribe()
    + void update(string msg)
    + ~Observer()
}

class Morgans {
    + void notify(string msg)
}

class Gossip {
    + void notify(string msg)
}

class Dragon {
    + void update(string msg)
}

class Shanks {
    + void update(string msg)
}

class Bartolomeo {
    + void update(string msg)
}

NewAgency --> Observer
Observer --> NewAgency
Morgans --|> NewAgency
Gossip --|> NewAgency

Observer <|-- Dragon
Observer <|-- Shanks
Observer <|-- Bartolomeo
```





### 代码实现

#### 抽象发布者类

- 发布者应该要满足以下需求：

  - **添加订阅者**，将所有的订阅者存储起来
  - **删除订阅者**，将其从订阅者列表中删除

  - 将消息发送给订阅者（发通知）

- 根据这些消息，我们应该先创建一个`发布者的抽象类`：

  - `头文件 NewsAgency.h`：

    ```c++
    // 声明订阅者类, 只是做了声明, 并没有包含这个类的头文件
    class Observer;
    
    // 发布者的抽象类——新闻社
    class NewsAgency
    {
    public:
        // 添加一个订阅者到list 容器中
        void attach(Observer* ob);
        // 从list 容器中删除一个订阅者
        void deatch(Observer* ob);
        // 将通知信息发送给list 容器中的所有订阅者
        virtual void notify(std::string msg) = 0;
    
        virtual ~NewsAgency() = default;
    protected:
        // 订阅者列表，将所有的订阅者对象存储进来
        std::list<Observer*> m_list;
    };
    ```

  - `源文件 NewsAgency.cpp`：

    ```c++
    #include "ObserverMode/Observer.h"
    #include "ObserverMode/NewsAgency.h"
    
    // 添加一个订阅者到list 容器中
    void NewsAgency::attach(Observer* ob)
    {
        m_list.push_back(ob);
    }
    
    // 从list 容器中删除一个订阅者
    void NewsAgency::deatch(Observer* ob)
    {
        m_list.remove(ob);
    }
    ```



##### 发布者的具体实现——摩根斯的新闻社

- `头文件 NewsAgency.h`：

  ```c++
  // 发布者的具体实现——摩根斯的新闻社
  class Morgans : public NewsAgency
  {
  public:
      void notify(std::string msg) override;
  };
  ```

- `源文件 NewsAgency.cpp`：

  ```c++
  /*
   * 发布者的具体实现——摩根斯的新闻社
  */
  // 将通知信息发送给list 容器中的所有订阅者
  void Morgans::notify(std::string msg)
  {
      std::cout << "摩根斯新闻社报纸的订阅者一共有<" << m_list.size() << ">人" << std::endl;
      for (const auto& item : m_list)
      {
          item->update(msg);
      }
  }
  ```



##### 发布者的具体实现——八卦新闻社

`八卦新闻社`的处理思路和摩根斯新闻社的处理思路是完全一样的

- `头文件 NewsAgency.h`：

  ```c++
  // 发布者的具体实现——八卦新闻社
  class Gossip : public NewsAgency
  {
  public:
      void notify(std::string msg) override;
  };
  ```

- `源文件 NewsAgency.cpp`：

  ```c++
  /*
   * 发布者的具体实现——八卦新闻社
  */
  // 将通知信息发送给list 容器中的所有订阅者
  void Gossip::notify(std::string msg)
  {
      std::cout << "八卦新闻社报纸的订阅者一共有<" << m_list.size() << ">人" << endl;
      for (const auto& item : m_list)
      {
          item->update(msg);
      }
  }
  ```



#### 抽象订阅者类

- `头文件 Observer.h`：

  ```c++
  #pragma once
  #include <string>
  #include <iostream>
  #include "NewsAgency.h"
  using namespace std;
  
  // 抽象的订阅者类
  class Observer
  {
  public:
      // 构造函数: 给观察者类提供一个信息的发布者
      // name: 订阅者的名字
      // news: 发布者指针
      Observer(string name, NewsAgency* news) :m_name(name), m_news(news)
      {
          // 通过 发布者对象 将 观察者对象 存储了起来，这样就可以收到发布者推送的消息了
          m_news->attach(this);
      }
  
      virtual ~Observer() {}
  
      // 观察者取消订阅，取消之后将不再接收订阅消息。
      void unsubscribe()
      {
          m_news->deatch(this);
      }
  
      // 观察者得到最新消息之后，用于更新自己当前的状态。
      virtual void update(string msg) = 0;
  
  protected:
      string m_name;
      NewsAgency* m_news;
  };
  ```



##### 订阅者类的具体实现——蒙奇·D·龙

- `头文件 Observer.h`：

  ```c++
  // 订阅者类的具体实现——蒙奇·D·龙
  class Dragon : public Observer
  {
  public:
      using Observer::Observer;
      void update(string msg) override
      {
          cout << "@@@路飞的老爸革命军龙收到消息: " << msg << endl;
      }
  };
  ```



##### 订阅者类的具体实现——香克斯

- `头文件 Observer.h`：

  ```c++
  // 订阅者类的具体实现——香克斯
  class Shanks : public Observer
  {
  public:
      using Observer::Observer;
      void update(string msg) override
      {
          cout << "@@@路飞的引路人红发香克斯收到消息: " << msg << endl;
      }
  };
  ```

  

##### 订阅者类的具体实现——巴托洛米奥

- `头文件 Observer.h`：

  ```c++
  // 订阅者类的具体实现——巴托洛米奥
  class Bartolomeo : public Observer
  {
  public:
      using Observer::Observer;
      void update(string msg) override
      {
          cout << "@@@路飞的头号粉丝巴托洛米奥收到消息: " << msg << endl;
      }
  };
  ```



#### 主程序

- `main.cpp`：

  ```c++
  #include "ObserverMode/NewsAgency.h"
  #include "ObserverMode/Observer.h"
  
  int main()
  {
      // 发布者（新闻社）
      Morgans* ms = new Morgans;      // 摩根斯的新闻社
      Gossip* gossip = new Gossip;    // 八卦新闻社
      
      // 订阅者
      Dragon* dragon = new Dragon("蒙奇·D·龙", ms);              // 订阅 摩根斯的新闻社
      Shanks* shanks = new Shanks("香克斯", ms);                 // 订阅 摩根斯的新闻社
      Bartolomeo* barto = new Bartolomeo("巴托洛米奥", gossip);   // 订阅 八卦新闻社
      
      // 发布者发布消息
      ms->notify("蒙奇·D·路飞成为新世界的新的四皇之一, 赏金30亿贝里!!!");
      cout << "======================================" << endl;
      gossip->notify("女帝汉库克想要嫁给路飞, 给路飞生猴子, 哈哈哈...");
  
      delete ms;
      delete gossip;
      delete dragon;
      delete shanks;
      delete barto;
  
      return 0;
  }
  ```

- 结果输出：

  ```bash
  摩根斯新闻社报纸的订阅者一共有<2>人
  @@@路飞的老爸革命军龙收到消息: 蒙奇·D·路飞成为新世界的新的四皇之一, 赏金30亿贝里!!!
  @@@路飞的引路人红发香克斯收到消息: 蒙奇·D·路飞成为新世界的新的四皇之一, 赏金30亿贝里!!!
  ======================================
  八卦新闻社报纸的订阅者一共有<1>人
  @@@路飞的头号粉丝巴托洛米奥收到消息: 女帝汉库克想要嫁给路飞, 给路飞生猴子, 哈哈哈...
  ```

> [!IMPORTANT]
>
> 当一个对象的状态发生变化，并且需要改变其它对象的时候；或者当应用中一些对象必须观察其它对象的时候可以使用`观察者模式`。
>



## 策略模式

路飞在战斗的时候需要制定策略，在设计模式中也有一种和策略相关的模式叫做策略模式。

> `策略模式`需要我们定义一系列的算法，并且将每种算法都放入到**独立的类**中，在实际操作的时候使这些**算法对象**可以**相互替换**

在日常生活中很多时候都需要制定策略，在程序中就可用使用策略模式来处理这些场景，比如：

- 出行策略，可以选择不同的交通工具：自行车、公交、地铁、自驾等

- 战国时期秦国的外交政策：远交近攻

- 收复台湾的策略：武统、文统、恩威并施 。。。

- 电商平台的打折策略：买二赠一、满300减50、购买VIP享8折优惠。。。

> [!NOTE]
>
> 策略模式中，一般有3个核心角色：
>
> - **Strategy（策略接口）**：定义算法接口
>
> - **ConcreteStrategy（具体策略）**：不同的实现方式
>
> - **Context（上下文）**：
>
>   - 持有一个策略对象**（通过策略接口指针传入）**
>
>   - 根据情况调用不同策略



### 类图

作为橡胶人路飞，平时白痴但战斗时头脑异常清醒，会根据敌我双方的形式做出正确的判断：

- 对手战力弱，使用1档并根据实际情况使用相应的招式
- 对手战力一般，切换2档并根据实际情况使用相应的招式
- 对手战力强，切换3档并根据实际情况使用相应的招式
- 对手战力无敌，切换4档并根据实际情况使用相应的招式
- 对手战力逆天，切换5档并根据实际情况使用相应的招式

假设将所有的策略都写到一个类中就会使得路飞这个类过于复杂，而且不容易维护，

<p style="color:red;">如果基于策略模式来处理路飞这个类，可以把关于在什么场景下使用什么策略的判断去除，把处理逻辑分散到多个不同的策略类中，这样就可以将复杂的逻辑简化了。</p>

得到类图：

- `AbstractStrategy`：抽象策略类【策略接口】
- `YiDang`, `ErDang`, `SanDang`, `SiDang`, `WuDang`：抽象策略类的具体实现【具体策略】
- `Luffy`：上下文类

```mermaid
classDiagram

class Luffy {
    - AbstractStrategy* m_strategy
    + void fight()
    + ~Luffy()
}

class AbstractStrategy {
    <<abstract>>
    + void fight(bool isfar)
    + ~AbstractStrategy()
}

class YiDang {
    + void fight(bool isfar)
}

class SanDang {
    + void fight(bool isfar)
}

class SiDang {
    + void fight(bool isfar)
}

class ErDang {
    + void fight(bool isfar)
}

class WuDang {
    + void fight(bool isfar)
}

Luffy *-- AbstractStrategy

AbstractStrategy <|-- YiDang
AbstractStrategy <|-- ErDang
AbstractStrategy <|-- SanDang
AbstractStrategy <|-- SiDang
AbstractStrategy <|-- WuDang

```



### 代码实现

####  抽象策略类

- **变化**：路飞一共有**五种形态**
- **不变**：不论使用哪种形态都需要制定战斗策略

我们根据这两点定义一个`抽象的策略类`：

```c++
// 抽象的策略类
class AbstractStrategy
{
public:
    // isfar: 表示在当前这个状态下是要进行近距离攻击还是远程攻击，参数不同，在这种状态下使用的招式也不同
    virtual void fight(bool isfar = false) = 0;
    virtual ~AbstractStrategy() {}
};
```



##### 抽象策略类的实现——具体策略

- **五个子类**分别对应的路飞的`一档`、`二挡`、`三挡`、`四挡`、`五档`，也就是五种不同的策略，在它们内部都重写了从基类继承的纯虚函数`fight()`，并根据函数的参数做了不同的处理。

- 通过这种方式的拆分就把复杂的问题简单化了，有种兄弟分家的感觉，本来是在同一个屋檐下，分家之后都有了自己的房子，各过各的互不干涉。

```c++
#pragma once
#include <iostream>
using namespace std;

// 抽象的策略类
class AbstractStrategy
{
public:
    // isfar: 表示在当前这个状态下是要进行近距离攻击还是远程攻击，参数不同，在这种状态下使用的招式也不同
    virtual void fight(bool isfar = false) = 0;
    virtual ~AbstractStrategy() {}
};

// 一档
class YiDang : public AbstractStrategy
{
public:
    void fight(bool isfar = false) override
    {
        cout << "*** 现在使用的是一档: ";
        if (isfar)
        {
            // 招式1
            cout << "橡胶机关枪" << endl;
        }
        else
        {
            // 招式2
            cout << "橡胶·攻城炮" <<endl;
        }
    }
};

// 二挡
class ErDang : public AbstractStrategy
{
public:
    void fight(bool isfar = false) override
    {
        cout << "*** 切换成二挡: ";
        if (isfar)
        {
            // 招式1
            cout << "橡胶Jet火箭" << endl;
        }
        else
        {
            // 招式2
            cout << "橡胶Jet·铳乱打" << endl;
        }
    }
};

// 三挡
class SanDang : public AbstractStrategy
{
public:
    void fight(bool isfar = false) override
    {
        cout << "*** 切换成三挡: ";
        if (isfar)
        {
            // 招式1
            cout << "橡胶巨人回旋弹" << endl;
        }
        else
        {
            // 招式2
            cout << "橡胶巨人战斧" << endl;
        }
    }
};

// 四挡
class SiDang : public AbstractStrategy
{
public:
    void fight(bool isfar = false) override
    {
        cout << "*** 切换成四挡: ";
        if (isfar)
        {
            // 招式1
            cout << "橡胶狮子火箭炮" << endl;
        }
        else
        {
            // 招式2
            cout << "橡胶犀牛榴弹炮" << endl;
        }
    }
};

// 五档
class WuDang : public AbstractStrategy
{
public:
    void fight(bool isfar = false) override
    {
        // 招式1
        cout << "*** 切换成五挡: 变成尼卡形态可以把物体变成橡胶, 并任意改变物体的形态对其进行攻击!!!" << endl;
    }
};
```



#### 上下文类——路飞

在`Luffy 类`中的`fight()`方法里边根据参数传递进来的难度级别，路飞在战斗的时候就可以选择开启对应的档位使用相关的招式来击败对手。

```c++
#pragma once
#include "Strategy.h"

// 难度级别
enum class Level:char {Easy, Normal, Hard, Experts, Professional};

// 路飞
class Luffy
{
public:
    void fight(Level level, bool isfar = false)
    {
        if (m_strategy)
        {
            delete m_strategy;
            m_strategy = nullptr;
        }
        switch (level)
        {
        case Level::Easy:
            m_strategy = new YiDang;
            break;
        case Level::Normal:
            m_strategy = new ErDang;
            break;
        case Level::Hard:
            m_strategy = new SanDang;
            break;
        case Level::Experts:
            m_strategy = new SiDang;
            break;
        case Level::Professional:
            m_strategy = new WuDang;
            break;
        default:
            break;
        }
        m_strategy->fight(isfar);
    }
    ~Luffy()
    {
        delete m_strategy;
    }
private:
    AbstractStrategy* m_strategy = nullptr;
};
```



#### 主程序

```c++
#include <iostream>
#include "include/StrategyMode/Luffy.h"
using namespace std;

int main()
{
    Luffy* luffy = new Luffy;
    cout << "--- 在香波地群岛遇到了海军士兵: " << endl;
    luffy->fight(Level::Easy);
    cout << "--- 在魔谷镇遇到了贝拉米: " << endl;
    luffy->fight(Level::Normal);
    cout << "--- 在司法岛遇到了罗布·路奇: " << endl;
    luffy->fight(Level::Hard);
    cout << "--- 在德雷斯罗萨遇到了多弗朗明哥: " << endl;
    luffy->fight(Level::Experts);
    cout << "--- 在鬼岛遇到了凯多: " << endl;
    luffy->fight(Level::Professional);

    delete luffy;
    return 0;
}
```

结果输出：

```bash
--- 在香波地群岛遇到了海军士兵:
*** 现在使用的是一档: 橡胶·攻城炮
--- 在魔谷镇遇到了贝拉米:
*** 切换成二挡: 橡胶Jet·铳乱打
--- 在司法岛遇到了罗布·路奇:
*** 切换成三挡: 橡胶巨人战斧
--- 在德雷斯罗萨遇到了多弗朗明哥:
*** 切换成四挡: 橡胶犀牛榴弹炮
--- 在鬼岛遇到了凯多:
*** 切换成五挡: 变成尼卡形态可以把物体变成橡胶, 并任意改变物体的形态对其进行攻击!!!
```



## 状态模式

在海上航行的每一天里，最忙的应该就是山治了。他需要准备食材、做早饭、做午饭、做下午茶、做晚饭，一整天都在不同的状态之间忙碌。在设计模式中有一种和山工作治状态类似的模式叫做`状态模式`。

> `状态模式`：在一个类的内部会有多种状态的变化，因为状态变化从而导致其行为的改变，在类的外部看上去这个类就像是自身发生了改变一样。
>
> <p style="color:red; text-align:center">简而言之，就是内部状态变化导致外在事物变化</p>

在日常生活中由于内部属性的变化导致外在样貌或者行为发生改变的例子比比皆是，比如：

- 人在幼年、童年、少年、中年、老年各个使其的形态都是不一样的

- 工作期间，上午、中午、下午、傍晚、深夜的工作状态也不一样

- 人的心情不同时，会有喜、怒、哀、乐

- 手机在待机、通话、充电、游戏时的状态也不一样

- 文章的发表会有草稿、审阅、发布状态

  ![https://subingwen.cn/design-patterns/state/problem2-zh.png](./assets/problem2-zh.png)

> [!WARNING]
>
> <p style="color:red;">状态模式和策略模式比较类似，策略模式中的各个策略是独立的不关联的，但是状态模式下的对象的各种状态可以是独立的也可以是相互依赖的</p>
>
> 比如上面关于文章的发布的例子：
>
> - 普通用户的文章草稿发表之后被审阅，审阅失败重新变成草稿
> - 管理用户的文章操作发布成功变成已发表状态, 发布失败重新变成草稿

> [!NOTE]
>
> 状态模式中，一般有4个核心角色：
>
> - **State（抽象状态）**：定义所有状态共有的接口。
>
> - **ConcreteState（具体状态）**：真正实现不同状态的行为。
>
> - **Context（上下文）**：
>
>   - 持有一个当前状态对象**（通过抽象状态指针传入）**
>
>   - 对外提供统一接口
>   - 在合适的时候切换状态
>
> - **State Transition（状态切换机制）**：不是类，而是业务逻辑，表示在什么时候切换什么状态

### 类图

> [!IMPORTANT]
>
> 如果对象需要根据当前自身状态进行不同的行为，同时状态的数量非常多且与状态相关的代码会频繁变更或者类对象在改变自身行为时需要使用大量的条件语句时，可使用状态模式。

- `AbstractState`：抽象状态类
- `ForenoonState`, `NoonState`, `AfternoonState`, `EveningState`：具体状态类
- `Sanji`：上下文类——山治

```mermaid
classDiagram

class Sanji {
    - int m_clock = 0
    - AbstractState* m_state = nullptr
    + Sanji()
    + ~Sanji()
    + void working()
    + int getClock()
    + void setClock(int time)
    + void setState(AbstractState* state)
}

class AbstractState {
    <<abstract>>
    + void working(Sanji* sanji)
    + ~AbstractState()
}

class ForenoonState {
    + void working(Sanji* sanji)
}

class NoonState {
    + void working(Sanji* sanji)
}

class AfternoonState {
    + void working(Sanji* sanji)
}

class EveningState {
    + void working(Sanji* sanji)
}

Sanji <-- AbstractState

AbstractState <|-- ForenoonState
AbstractState <|-- NoonState
AbstractState <|-- AfternoonState
AbstractState <|-- EveningState

```



### 代码实现

#### 抽象状态类

山治作为厨师一整天都在忙碌，我们在这里简单的把他的工作状态划分一下：`上午的状态`、`中午的状态`、`下午的状态`、`晚上的状态`。不论哪种状态他都是在认真的在完成自己的本职工作，只不过在不同的时间点工作的内容是不一样的。所以，我们可以给这些状态定义一个基类：

- `State.h`

  ```c++
  // 声明山治类
  class Sanji;
  
  // 抽象状态类
  class AbstractState
  {
  public:
      virtual void working(Sanji* sanji) = 0;
      virtual ~AbstractState() {}
  };
  ```



##### 具体状态类

<p style="color:red; text-align:center">状态模式下各个模式之间是可以有依赖关系的，这一点和策略模式是有区别的，策略模式下各个策略都是独立的，当前策略不知道有其它策略的存在。</p>

- 山治的具体状态有：`上午的状态`、`中午的状态`、`下午的状态`、`晚上的状态`。

- `头文件 State.h`

  ```c++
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
  ```

- `源文件 State.cpp`

  ```c++
  #include <iostream>
  #include "StateMode/State.h"
  #include "StateMode/Sanji.h"
  using namespace std;
  
  // 上午状态
  void ForenoonState::working(Sanji* sanji)
  {
      int time = sanji->getClock();
      if (time < 8)
      {
          cout << "当前时间<" << time << ">点, 准备早餐, 布鲁克得多喝点牛奶..." << endl;
      }
      else if (time > 8 && time < 11)
      {
          cout << "当前时间<" << time << ">点, 去船头钓鱼, 储备食材..." << endl;
      }
      // 可以看到，每个状态之间是有关联的
      else
      {
          sanji->setState(new NoonState);
          sanji->working();
      }
  }
  
  // 中午状态
  void NoonState::working(Sanji* sanji)
  {
      int time = sanji->getClock();
      if (time < 13)
      {
          cout << "当前时间<" << time << ">点, 去厨房做午饭, 给路飞多做点肉..." << endl;
      }
      else
      {
          sanji->setState(new AfternoonState);
          sanji->working();
      }
  }
  
  // 下午状态
  void AfternoonState::working(Sanji* sanji)
  {
      int time = sanji->getClock();
      if (time < 15)
      {
          cout << "当前时间<" << time << ">点, 准备下午茶, 给罗宾和娜美制作爱心甜点..." << endl;
      }
      else if (time > 15 && time < 18)
      {
          cout << "当前时间<" << time << ">点, 和乔巴去船尾钓鱼, 储备食材..." << endl;
      }
      else
      {
          sanji->setState(new EveningState);
          sanji->working();
      }
  }
  
  // 晚上状态
  void EveningState::working(Sanji* sanji)
  {
      int time = sanji->getClock();
      if (time < 19)
      {
          cout << "当前时间<" << time << ">点, 去厨房做晚饭, 让索隆多喝点汤..." << endl;
      }
      else
      {
          cout << "当前时间<" << time << ">点, 今天过得很高兴, 累了睡觉了..." << endl;
      }
  }
  
  ```



#### 上下文类——山治类

上面定义的一系列的状态都是属于山治这个对象的，只不过通过状态模式来处理山治全天的工作状态变化的时候，把他们都分离出去了，成了独立的个体

- 从逻辑上讲他们之间是**包含和被包含的关系**
- 从UML类图的角度来讲他们之间是**组合（整体和部分）关系**。

关于山治这个类我们可以这样定义：

- `Sanji.h`：

  ```c++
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
  ```



#### 主程序（内含状态切换机制）

我们可以修改山治类内部的时钟的值来模拟时间的流逝，这样山治的状态就会不停地发生变化了：

```c++
#include <vector>
#include "StateMode/Sanji.h"
using namespace std;

int main()
{
    Sanji* sanji = new Sanji;
    // 时间点
    vector<int> data{7, 10, 12, 14, 16, 18, 22};
    
    // 状态切换机制
    for (const auto& item : data)
    {
        sanji->setClock(item);
        sanji->working();
    }
    delete sanji;

    return 0;
}

```

结果输出：

```bash
当前时间<7>点, 准备早餐, 布鲁克得多喝点牛奶...
当前时间<10>点, 去船头钓鱼, 储备食材...
当前时间<12>点, 去厨房做午饭, 给路飞多做点肉...
当前时间<14>点, 准备下午茶, 给罗宾和娜美制作爱心甜点...
当前时间<16>点, 和乔巴去船尾钓鱼, 储备食材...
当前时间<18>点, 去厨房做晚饭, 让索隆多喝点汤...
当前时间<22>点, 今天过得很高兴, 累了睡觉了...
```



## 模板方法模式

> `模板方法模式`：模板方法模式就是在基类中定义一个算法的框架，允许子类在不修改结构的情况下重写算法的特定步骤。
>
> **解释**：
>
> - 先定义一个`基类`，在基类中把与需求相关的所有操作函数**全部**作为`虚函数`定义出来
>
> - 然后在这个基类的各个`子类`中**重写父类的虚函数**，这样子类基于父类的架构使自己有了和其他兄弟类不一样的行为

> [!NOTE]
>
> 模板方法模式核心需要 **3 种角色**：
>
> - `AbstractClass（抽象类 / 模板类）`
>   职责：
>
>   - 定义 **模板方法（template method）**
>   - 规定算法整体流程
>   - 提供：
>     - 抽象步骤（子类必须实现）
>     - 默认步骤（可继承）
>     - 钩子函数（可选覆盖）
>
> - `ConcreteClass（具体实现类）`
>   职责
>
>   - 实现抽象步骤
>   - 可以重写默认步骤
>
>   - 可以决定钩子行为
>
> - `Hook（钩子方法，可选）`
>
>   特点：
>
>   - 默认实现为空或返回默认值
>   - 子类可选覆盖
>   - 用来改变流程分支

模板方法这种模式在显示生活中的应用场景也有很多，比如：

- `盖房子`：地基、建造架构相同，但是水电安装却可以不一样

- `造车、造船`：使用相同的车、船架构可以造出很多不同型号的车、船

- `考试卷`：试题相同，但是每个人书写的答案却不尽相同。


![https://subingwen.cn/design-patterns/template-method/template-method.png](./assets/template-method.png)



### 类图



### 代码实现

#### 机器人的抽象类`（抽象类 / 模板类）`

贝加庞克在设计机器人的时候肯定是花了很多心思，尽量让他趋于完美。所以这款机器人的架构中肯定是留有很多**接口**的，以方便科学技术成熟之后对他们进行拓展和升级。

假设贝加庞克的机器人对应的是一个类，那么在这个类中肯定需要定义很多的虚函数，以方便在子类中进行实现或者是功能的改进，我们认为**在这个机器人类中提供了以下这些功能**：

- 机器人的武器系统
- 机器人的外观
- 机器人的战斗力
- 机器人的名字
- 机器人的自愈能力
- 机器人是否可以飞行
- 机器人是否能够自主控制
- 得到机器人的所有属性

根据以上描述，我们就可以把机器人的抽象类定义出来了：

**这个类包含：**

- `纯虚函数`：在子类中是必须要进行重写的，否则子类也是抽象类，这样子类就无法实例化了。
- `虚函数`：可以根据实际需求可以在子类中重写，也可以不重写。

```c++
// 抽象机器人类
class AbstractRobot
{
public:
    // 武器
    virtual void weapon() = 0;
    // 外观
    virtual void appearance() = 0;
    // 战斗能力
    virtual void fightAbility() = 0;
    // 名字
    virtual string getName() = 0;
    // 自愈能力
    virtual void selfHealing() {};
    // 是否能飞
    virtual bool canFlying()
    {
        return false;
    }
    // 是否是自动控制
    virtual bool isAuto()
    {
        return true;
    }
    // 得到机器人属性
    virtual void getProperty()
    {
        cout << "贝加庞克制造的" << getName() << "有以下属性: " << endl;
        if (canFlying())
        {
            cout << "有飞行能力!" << endl;
        }
        else
        {
            cout << "没有飞行能力!" << endl;
        }
        if (isAuto())
        {
            cout << "可以自动控制, 完全体机器人!" << endl;
        }
        else
        {
            cout << "不能自动控制, 半自动机器人!" << endl;
        }
        weapon();
        appearance();
        fightAbility();
        selfHealing();
    }
};
```



#### 机器人的具体实现类`（具体实现类）`

##### 第一代机器人：和平主义者

对于贝加庞克这个天才科学家来说在科研的道路上饭也还是得一口一口吃，所以他造出了他理想中的第一代机器人：和平主义者

```c++
// 和平主义者
class Pacifist : public AbstractRobot
{
public:
    // 武器
    void weapon() override
    {
        cout << "可以发射镭射光..." << endl;
    }
    // 外观
    void appearance() override
    {
        cout << "外部和巴索罗米·熊一样, 体型庞大，拥有呈半圆形的耳朵，内部似乎金属。" << endl;
    }
    // 能力
    void fightAbility() override
    {
        cout << "结实抗揍, 可以通过手部或者嘴部发射镭射激光, 可以融化钢铁!!!" << endl;
    }
    string getName() override
    {
        return "和平主义者";
    }
};
```



##### 第二代机器人：炽天使

又过了两年，技术更加成熟了，所以就有了第二个版本的炽天使：

- 相比第一代，新增了`自愈`和`飞行`能力

```c++
// 炽天使
class Seraphim : public AbstractRobot
{
public:
    // 武器
    void weapon() override
    {
        cout << "可以发射镭射激光, 鹰眼外形的炽天使携带者一把巨剑, 可以斩断一切!!!" << endl;
    }
    // 外观
    void appearance() override
    {
        cout << "外观和七武海小时候的外形一样, 并且拥有一对和烬一样的翅膀!!!" << endl;
    }
    // 能力
    void fightAbility() override
    {
        cout << "不仅可以发射镭射激光, 还拥有七武海的能力, 牛逼plus, 无敌了!!!!" << endl;
    }
    // 自愈能力
    void selfHealing() override
    {
        cout << "非常厚实抗揍, 并且拥有非常强的自愈能力, 开挂了!!!" << endl;
    }
    // 是否能飞
    bool canFlying() override
    {
        return true;
    }
    string getName() override
    {
        return "炽天使";
    }
};
```



#### 主程序

```c++
int main()
{
    AbstractRobot* robot = nullptr;

    // 和平主义者
    robot = new Pacifist;
    robot->getProperty();
    delete robot;

    cout << "====================================" << endl;

    // 炽天使
    robot = new Seraphim;
    robot->getProperty();
    delete robot;
    return 0;
}
```

结果展示：

```bash
贝加庞克制造的和平主义者有以下属性:
没有飞行能力!
可以自动控制, 完全体机器人!
可以发射镭射光...
外部和巴索罗米·熊一样, 体型庞大，拥有呈半圆形的耳朵，内部似乎金属。
结实抗揍, 可以通过手部或者嘴部发射镭射激光, 可以融化钢铁!!!
====================================
贝加庞克制造的炽天使有以下属性:
有飞行能力!
可以自动控制, 完全体机器人!
可以发射镭射激光, 鹰眼外形的炽天使携带者一把巨剑, 可以斩断一切!!!
外观和七武海小时候的外形一样, 并且拥有一对和烬一样的翅膀!!!
不仅可以发射镭射激光, 还拥有七武海的能力, 牛逼plus, 无敌了!!!!
非常厚实抗揍, 并且拥有非常强的自愈能力, 开挂了!!!
```



## 访问者模式

> - 如果草帽团的某些成员在面对大熊攻击时的状态反应是一样的，那么在这些子类中就会出现很多相同的**冗余代码**。
>
> - 有一种更好的处理思路就是将状态和人分开，其中**草帽团的各个成员**我们可以看做是`对象`，**草帽团成员的反应和状态**我们可以将其看做是`算法`
> - 这种将`算法`与其`所作用的对象`**隔离开来**的设计模式就叫做`访问者模式`，其实就是通过**被分离出的算法来访问对应的对象**。

> [!NOTE]
>
> **模式结构（主要角色）**
>
> 1. **Visitor（访问者接口）**
>     定义对不同元素的访问方法，例如：
>
>    ```
>    visit(ConcreteElementA*)
>    visit(ConcreteElementB*)
>    ```
>
> 2. **ConcreteVisitor（具体访问者）**
>     实现具体操作，比如统计、打印、计算等。
>
> 3. **Element（元素接口）**
>     提供 `accept(Visitor)` 方法。
>
> 4. **ConcreteElement（具体元素）**
>     实现 `accept`，在里面调用访问者。
>
> 5. **Object Structure（对象结构）**
>     一组元素的集合（比如数组、树等）。

关于访问者模式，在日常生活中对应的场景也有很多，比如：

- **旅游**：去安徽可以爬黄山，去山东可以爬泰山，去陕西可以爬华山
  - 不同的地点，人爬的山是不一样的

- **卖保险**：如果是老百姓推销医疗保险，如果是银行推销失窃保险，如果是商铺推销火灾和水灾保险。
  - 不同的受众，保险推销员推销的产品是不一样的



### 类图

- `AbstractMember`：抽象元素
- `MaleMember`, `FemaleMember`：具体元素
- `AbstractAction`：抽象访问者
- `Anger`, `Horror`：具体访问者

```mermaid
classDiagram

class AbstractMember {
    # string m_name
    + AbstractMember(name : string)
    + getName() string
    + accept(action : AbstractAction*)
}

class MaleMember {
    + accept(action : AbstractAction*)
}

class FemaleMember {
    + accept(action : AbstractAction*)
}

class AbstractAction {
    + maleDoing(male : MaleMember*)
    + femaleDoing(female : FemaleMember*)
}

class Anger {
    + maleDoing(male : MaleMember*)
    + femaleDoing(female : FemaleMember*)
    + warning()
    + fight()
}

class Horror {
    + maleDoing(male : MaleMember*)
    + femaleDoing(female : FemaleMember*)
    + help()
    + thinking()
}

AbstractMember <|-- MaleMember
AbstractMember <|-- FemaleMember


AbstractAction <|-- Anger
AbstractAction <|-- Horror
AbstractAction <.. AbstractMember

MaleMember <.. AbstractAction
FemaleMember <.. AbstractAction

```





### 代码实现

在香波地群岛的时候，草帽团的成员一共有9人，如果使用访问者模式来处理他们在遭遇大熊之后的状态，那么就需要将**状态（`算法`）**和**人（`对象`）**分离开来，关于这九个成员我们可以按照性别进行划分：`男人和女人`：

- 把`人`和`状态逻辑`拆开

  - 人 = 对象（路飞、索隆、娜美…）
  - 状态反应 = 访问者（被分离出来的算法）

  也就是说：

  > `成员类` 不再自己处理状态
  > `状态类` 去访问成员并执行逻辑

-  成员类只需要提供：

  ```c++
  accept(Visitor v)
  ```

  作用是：**允许状态对象来访问自己**

  成员类不负责逻辑，只负责 **“我接受访问者，你来决定对我做什么”**



#### 抽象成员类（元素接口）

- `Member.h`：

  ```c++
  // 声明抽象的动作类
  class AbstractAction;
  
  // 抽象的成员类
  class AbstractMember
  {
  public:
      AbstractMember(string name) : m_name(name){}
      virtual ~AbstractMember() {}
  
      // 得到当前成员的名字
      string getName()
      {
          return m_name;
      }
      // 当前成员对象接受了行为/动作类的访问
      virtual void accept(AbstractAction* action) = 0;
  protected:
      string m_name;
  };
  ```



#### 成员类的具体实现（具体元素）

- `Member.h`：

  <p style="color:red; text-align:center">关于草帽团成员类，他们的行为全部被分离出去了，所以在当前成员类中剩下的就是这个成员自身的一些属性信息，比如：性别、姓名、在船上的职务、被悬赏的金额等。</p>

  如果在成员类中调用了`accept()方法`，就可以通过参数传入的`行为/动作对象`调用它的成员函数，这个动作就是当前草帽团某个成员对象被分离出去的动作或者行为，通过这种方式**成员类**和**行为/动作类**就可以关联到一起了。

  ```c++
  // 男性成员
  class MaleMember : public AbstractMember
  {
  public:
      using AbstractMember::AbstractMember;
      void accept(AbstractAction* action) override
      {
          action->maleDoing(this);
      }
  };
  
  // 女性成员
  class FemaleMember : public AbstractMember
  {
  public:
      using AbstractMember::AbstractMember;
      void accept(AbstractAction* action) override
      {
          action->femalDoing(this);
      }
  };
  ```

在上面的代码中用到了一种`双分派技术`：

- 在调用成员类的`accept() 函数`的时候，将具体地行为状态通过参数传递给了**男性成员**或者**女性成员**。

- 在`accept() 函数`中通过行为状态对象调用行为函数的时候，将当前成员对象传递给了状态对象。

<p style="color:red;">accept() 函数是一个双分派操作，它得到执行的操作不仅取决于传入的状态类的具体状态，还取决于它访问的人的类别。</p>



#### 抽象动作类（访问者接口）

- `Visitor.h`：

  ```c++
  #pragma once
  
  // 类声明
  // 没有包含这两个类对应的头文件，目的是防止头文件重复包含。
  class MaleMember;
  class FemaleMember;
  
  // 抽象的动作类
  class AbstractAction
  {
  public:
      virtual ~AbstractAction() {}
  
      /*
      * 这两个Doing()函数之所以参数是成员类的子类类型，
      * 是因为男性成员和女性成员对象所拥有的函数可以是不一样的（除了从父类继承，可能在子类内部也会定义一些只属于这个子类的成员函数），
      * 这样才更方便进行函数的调用。
      */
      // 访问男人
      // 男性成员的行为函数，所以需要访问一个男性成员的对象
      virtual void maleDoing(MaleMember* male) = 0;
  
      // 访问女人
      // 女性成员的行为函数，所以需要访问一个女性成员的对象
      virtual void femalDoing(FemaleMember* female) = 0;
  };
  ```



#### 动作类的具体实现（访问者）

在这个两个字行为类中分别通过`maleDoing()`和`femalDoing()`函数完成了对成员类的访问，通过参数传递进来的成员对象得到了成员属性，然后在行为类中赋予这个成员对象一系列的行为，这样成员对象和成员对象的行为就又被整合到一起了。

- `Visitor.h`：

  ```c++
  // 动作类的具体实现——愤怒
  class Anger : public AbstractAction
  {
  public:
      using AbstractAction::AbstractAction;
      void maleDoing(MaleMember* male) override;
      void femalDoing(FemaleMember* female) override;
      void warning();
      void fight();
  };
  
  // 动作类的具体实现——恐惧
  class Horror : public AbstractAction
  {
  public:
      using AbstractAction::AbstractAction;
      void maleDoing(MaleMember* male) override;
      void femalDoing(FemaleMember* female) override;
      void help();
      void thinking();
  };
  ```

- `Visitor.cpp`：

  ```c++
  void Anger::maleDoing(MaleMember* male)
  {
      cout << "我是草帽海贼团的" << male->getName() << endl;
      fight();
  }
  
  void Anger::femalDoing(FemaleMember* female)
  {
      cout << "我是草帽海贼团的" << female->getName() << endl;
      warning();
  }
  
  void Anger::warning()
  {
      cout << "大家块逃，我快顶不住了, 不要管我!!!" << endl;
  }
  
  void Anger::fight()
  {
      cout << "只要还活着就得跟这家伙血战到底!!!" << endl;
  }
  
  void Horror::maleDoing(MaleMember* male)
  {
      cout << "我是草帽海贼团的" << male->getName() << endl;
      thinking();
  }
  
  void Horror::femalDoing(FemaleMember* female)
  {
      cout << "我是草帽海贼团的" << female->getName() << endl;
      help();
  }
  
  void Horror::help()
  {
      cout << "这个大熊太厉害, 太可怕了, 快救救我。。。" << endl;
  }
  
  void Horror::thinking()
  {
      cout << "得辅助同伴们一块攻击这个家伙, 不然根本打不过呀!!!" << endl;
  }
  ```

  

#### 草帽团类

草帽一伙要被拍飞了，我们可以把这九个人先聚到一起，所以可以定义一个草帽团类

- `Visitor.h`：

  ```c++
  // 草帽团
  class CaoMaoTeam
  {
  public:
      CaoMaoTeam();
      void add(AbstractMember* member);
      void remove(AbstractMember* member);
      void display();
      ~CaoMaoTeam();
  private:
      // 存储草帽团成员
      list<AbstractMember*> m_members;
  
      // 存储草帽团成员的两种行为状态
      vector<AbstractAction*> m_actions;
  };
  ```

- `Visitor.cpp`：

  ```c++
  CaoMaoTeam::CaoMaoTeam()
  {
      m_actions.push_back(new Anger);
      m_actions.push_back(new Horror);
  }
  
  void CaoMaoTeam::add(AbstractMember* member)
  {
      m_members.push_back(member);
  }
  
  void CaoMaoTeam::remove(AbstractMember* member)
  {
      m_members.remove(member);
  }
  
  void CaoMaoTeam::display()
  {
      for (const auto& item : m_members)
      {
          int index = rand() % 2;
          item->accept(m_actions[index]);
      }
  }
  
  CaoMaoTeam::~CaoMaoTeam()
  {
      for (const auto& item : m_members)
      {
          delete item;
      }
      for (const auto& item : m_actions)
      {
          delete item;
      }
  }
  ```



#### 主程序

```c++
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "include/Member.h"
#include "include/Visitor.h"

int main()
{
    std::vector<std::string> male_names{
        "路飞", "索隆","山治", "乔巴", "弗兰奇", "乌索普", "布鲁克"
    };
    CaoMaoTeam* caomao = new CaoMaoTeam;
    for (const auto& item : male_names)
    {
        caomao->add(new MaleMember(item));
    }

    std::vector<std::string> female_names{
        "娜美", "罗宾"
    };
    for (const auto& item : female_names)
    {
        caomao->add(new FemaleMember(item));
    }

    caomao->display();

    // 清理资源
    delete caomao;
    return 0;
}
```

结果输出：

```bash
我是草帽海贼团的路飞
得辅助同伴们一块攻击这个家伙, 不然根本打不过呀!!!
我是草帽海贼团的索隆
得辅助同伴们一块攻击这个家伙, 不然根本打不过呀!!!
我是草帽海贼团的山治
只要还活着就得跟这家伙血战到底!!!
我是草帽海贼团的乔巴
只要还活着就得跟这家伙血战到底!!!
我是草帽海贼团的弗兰奇
得辅助同伴们一块攻击这个家伙, 不然根本打不过呀!!!
我是草帽海贼团的乌索普
只要还活着就得跟这家伙血战到底!!!
我是草帽海贼团的布鲁克
只要还活着就得跟这家伙血战到底!!!
我是草帽海贼团的娜美
大家块逃，我快顶不住了, 不要管我!!!
我是草帽海贼团的罗宾
大家块逃，我快顶不住了, 不要管我!!!
```

