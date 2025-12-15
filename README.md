# 纸牌匹配消除游戏

基于 Cocos2d-x 3.17 开发的纸牌匹配消除游戏

## 项目概述

- **框架**: Cocos2d-x 3.17
- **语言**: C++
- **架构**: MVC (Model-View-Controller)
- **设计分辨率**: 1080 x 2080

## 游戏规则

1. 初始时从备用牌堆翻出一张牌作为托盘牌
2. 点击主牌区的卡牌，如果与托盘牌点数差为1，则匹配成功
3. 匹配成功后，点击的卡牌替换托盘牌成为新的托盘牌
4. 可以从备用牌堆翻出新牌替换托盘牌
5. 支持撤销操作，可以回退到之前的状态
6. 主牌区所有卡牌消除后通关

## 项目结构

```
CardGame/
├── Classes/              # 源代码
│   ├── configs/         # 配置相关（LevelConfig, LevelConfigLoader）
│   ├── models/          # 数据模型（CardModel, GameModel）
│   ├── views/           # 视图层（GameView, CardView）
│   ├── controllers/     # 控制器（GameController）
│   ├── managers/        # 管理器（UndoManager）
│   ├── services/        # 服务（GameModelGenerator）
│   └── utils/           # 工具类（CardDefines, CardResourceHelper）
├── Resources/           # 资源文件
│   ├── card/           # 卡牌图片
│   ├── fonts/          # 字体
│   └── levels/         # 关卡配置（JSON）
├── proj.win32/         # Windows 项目
├── proj.android/       # Android 项目
├── proj.ios_mac/       # iOS/macOS 项目
├── proj.linux/         # Linux 项目
├── 技术文档.md          # 详细技术文档
└── 验证报告.md          # 需求验证报告

```

## 核心功能

### ✅ 已实现

- [x] 关卡配置系统（JSON驱动）
- [x] 卡牌点击检测（主牌区 + 手牌区）
- [x] 匹配判断逻辑（点数差=1）
- [x] MoveTo 移动动画（EaseOut缓动）
- [x] 卡牌替换逻辑（自动删除旧托盘牌）
- [x] 撤销功能（反向动画 + 状态快照）
- [x] 多次撤销支持
- [x] 胜利检测
- [x] 错误提示动画（摇晃效果）

## 架构设计

### MVC 模式

- **Model**: 纯数据存储（CardModel, GameModel）
- **View**: UI 显示和用户输入（GameView, CardView）
- **Controller**: 业务逻辑处理（GameController）

### 辅助模块

- **Manager**: 状态管理（UndoManager）
- **Service**: 无状态服务（GameModelGenerator）
- **Loader**: 配置加载（LevelConfigLoader）
- **Utility**: 工具类（CardResourceHelper）

## 编译运行

### Windows (Visual Studio 2019)

1. 打开 `proj.win32/CardGame.sln`
2. 选择 Debug/Release 配置
3. 编译运行

### Android

```bash
cd proj.android
./build_native.py
```

### iOS/macOS

1. 打开 `proj.ios_mac/CardGame.xcodeproj`
2. 选择目标设备
3. 编译运行

## 文档

- [技术文档.md](技术文档.md) - 详细的架构设计和实现说明
- [验证报告.md](验证报告.md) - 需求验证报告

## 开发规范

### 代码规范

- 类名：大驼峰 `GameController`
- 函数/变量：小驼峰 `onCardClicked`
- 私有成员：下划线前缀 `_gameModel`
- 常量：大写+下划线 `TRAY_X`

### 注释规范

- 所有注释使用中文
- 类添加 `@brief` 职责说明
- 关键函数添加参数和返回值说明

## 技术特点

1. **配置驱动**: 关卡通过 JSON 配置，无需修改代码
2. **状态快照**: 撤销系统使用深拷贝保证数据独立
3. **动画回调**: 动画结束后通过回调修改数据，保证视觉流畅
4. **内存管理**: 明确所有权，自动清理，避免内存泄漏

## 许可证

基于 Cocos2d-x 3.17 的 MIT 许可证

---

**开发时间**: 2025-12
**版本**: 1.0
