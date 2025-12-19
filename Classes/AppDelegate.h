#ifndef APP_DELEGATE_H
#define APP_DELEGATE_H

#include "cocos2d.h"

/**
 * 应用程序委托类
 * 职责：应用程序生命周期管理
 */
class AppDelegate : private cocos2d::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    virtual void initGLContextAttrs() override;

    virtual bool applicationDidFinishLaunching() override;

    virtual void applicationDidEnterBackground() override;

    virtual void applicationWillEnterForeground() override;
};

#endif // APP_DELEGATE_H








