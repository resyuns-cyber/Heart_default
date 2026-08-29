#ifndef IAIPLUGIN_H
#define IAIPLUGIN_H


#include "IPlugin.h"

#include <QString>


/*
================================================

文件：

    IAIPlugin.h


模块：

    Plugins


功能：

    芸野 AI 插件接口


================================================

继承关系：

    IPlugin
        ↓
    IAIPlugin


作用：

    在基础插件接口之上，

    为插件提供参与 AI 工作的能力。


================================================

AI 插件可以：

    1. 向 AI 提供 System Prompt

    2. 向 AI 提供额外上下文

    3. 接收用户消息

    4. 接收 AI 回复


================================================

典型插件：

    人格插件

        ↓

    systemPrompt()


    长期记忆插件

        ↓

    aiContext()

        +

    onUserMessage()

        +

    onAssistantMessage()


================================================

重要：

    IAIPlugin 不直接操作：

        llama_model
        llama_context
        llama_sampler
        llama_decode


    这些仍然属于：

        LlamaCppBackend


================================================

AI 插件只是：

    提供 AI 所需要的数据。


================================================
*/


class IAIPlugin :
    public IPlugin
{

public:


    /*
    =================================================

    虚析构函数

    =================================================
    */

    ~IAIPlugin() override = default;


    /*
    =================================================

    获取 System Prompt

    =================================================

    作用：

        向 AI 提供系统级规则。

    例如人格插件：

        你叫小芸。
        你是一个温柔、可爱的女生。
        说话自然。

    返回：

        额外的 System Prompt。


    如果插件不需要：

        返回 QString();


    =================================================
    */

    virtual QString systemPrompt() const
    {
        return QString();
    }


    /*
    =================================================

    获取 AI 上下文

    =================================================

    作用：

        向当前 AI 请求提供额外上下文。


    例如长期记忆插件：

        用户喜欢猫。
        用户曾经说过喜欢某部动画。


    AIEngine 会把这里的内容加入：

        当前 Prompt


    如果插件没有额外内容：

        返回 QString();


    =================================================
    */

    virtual QString aiContext(
        const QString& userMessage
    ) const
    {
        Q_UNUSED(userMessage);

        return QString();
    }


    /*
    =================================================

    用户消息通知

    =================================================

    AIEngine 在收到用户消息后调用。


    例如：

        长期记忆插件

            ↓

        分析用户消息

            ↓

        决定是否保存


    默认：

        什么都不做。


    =================================================
    */

    virtual void onUserMessage(
        const QString& message
    )
    {
        Q_UNUSED(message);
    }


    /*
    =================================================

    AI 回复通知

    =================================================

    AIEngine 在 AI 生成完成后调用。


    例如：

        长期记忆插件

            ↓

        保存：

            用户说了什么
            AI回答了什么


    默认：

        什么都不做。


    =================================================
    */

    virtual void onAssistantMessage(
        const QString& message
    )
    {
        Q_UNUSED(message);
    }

};


#endif // IAIPLUGIN_H