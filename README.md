# 纸牌游戏项目

基于Cocos2d-x 3.17开发的纸牌消除游戏。

## 项目结构

```
card_game/
├── Classes/                    # 源代码目录
│   ├── configs/               # 配置层
│   │   ├── models/            # 配置数据模型
│   │   └── loaders/           # 配置加载器
│   ├── models/                # 数据模型层
│   ├── views/                 # 视图层
│   ├── controllers/           # 控制器层
│   ├── managers/              # 管理器层
│   ├── services/              # 服务层
│   ├── utils/                 # 工具类
│   ├── AppDelegate.h/cpp      # 应用程序委托
│   └── HelloWorldScene.h/cpp  # 游戏主场景
├── Resources/                  # 资源文件目录
│   └── levels/                # 关卡配置文件
│       └── level_1.json      # 关卡1配置
├── 程序设计文档.md            # 详细设计文档
└── README.md                  # 本文件
```

## 程序入口

### 执行流程

```
main.cpp (_tWinMain/main函数)
    ↓
AppDelegate::applicationDidFinishLaunching()
    ↓
HelloWorldScene::createScene()
    ↓
GameController::startGame()
    ↓
游戏运行
```

### 关键入口文件

- **`Classes/main.cpp`** - 程序主入口（Windows: `_tWinMain()`, 其他平台: `main()`）
- **`Classes/AppDelegate.cpp`** - 应用程序委托，`applicationDidFinishLaunching()`是应用启动入口
- **`Classes/HelloWorldScene.cpp`** - 游戏场景入口，`init()`中创建游戏控制器

详细说明请参考`使用说明.md`。

## 编译说明

### 快速开始

1. **准备Cocos2d-x 3.17环境**
   ```bash
   # 下载并解压Cocos2d-x 3.17
   # 运行 setup.py 配置环境
   ```

2. **集成代码到Cocos2d-x项目**
   - 将`Classes`目录复制到Cocos2d-x项目
   - 将`Resources`目录复制到项目

3. **准备资源文件**
   - 添加卡牌图片到`Resources/`目录

4. **编译运行**
   ```bash
   # Windows
   cocos compile -p win32
   cocos run -p win32
   
   # iOS
   cocos compile -p ios
   
   # Android
   cocos compile -p android
   ```

详细编译说明请参考`使用说明.md`。

## 游戏功能

### 已实现功能

1. **手牌区翻牌替换**：点击备用牌堆的卡牌，卡牌会平移到手牌区顶部并替换
2. **桌面牌匹配**：点击桌面牌，如果与手牌区顶部牌点数差1，则匹配并替换
3. **回退功能**：支持撤销之前的操作，卡牌会反方向平移回原位置

### 游戏规则

- 匹配规则：桌面牌和手牌区顶部牌点数差1即可匹配（无花色限制）
- 例如：底牌为"8"，可匹配"7"或"9"

## 架构说明

项目采用MVC架构，详细说明请参考`程序设计文档.md`。

## 资源文件

### 卡牌图片资源

需要在`Resources/`目录下放置以下资源：
- `card_back.png`：卡牌背面
- `cards/card_0_0.png`到`cards/card_13_3.png`：卡牌正面（face_suit格式）

### 关卡配置

关卡配置文件位于`Resources/levels/`目录，JSON格式如下：

```json
{
    "Playfield": [
        {
            "CardFace": 12,
            "CardSuit": 0,
            "Position": {"x": 250, "y": 1000}
        }
    ],
    "Stack": [
        {
            "CardFace": 2,
            "CardSuit": 0,
            "Position": {"x": 0, "y": 0}
        }
    ]
}
```

## 扩展开发

详细扩展指南请参考`程序设计文档.md`中的"扩展指南"章节。

