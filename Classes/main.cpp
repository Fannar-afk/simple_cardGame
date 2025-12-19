#include "AppDelegate.h"
#include "cocos2d.h"

USING_NS_CC;

/**
 * 程序入口点
 * 这是Cocos2d-x应用程序的主入口函数
 */
int WINAPI _tWinMain(HINSTANCE hInstance,
                       HINSTANCE hPrevInstance,
                       LPTSTR    lpCmdLine,
                       int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // 创建应用程序实例
    AppDelegate app;
    
    // 运行应用程序
    return Application::getInstance()->run();
}

// iOS平台入口（如果编译iOS版本）
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
int main(int argc, char * argv[])
{
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass([AppDelegate class]));
    }
}
#endif

// Android平台入口（Android使用JNI，入口在Java层）
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
// Android的入口在Java代码中，通过JNI调用
#endif

// macOS/Linux平台入口
#if (CC_TARGET_PLATFORM == CC_PLATFORM_MAC || CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
int main(int argc, char *argv[])
{
    AppDelegate app;
    return Application::getInstance()->run();
}
#endif








