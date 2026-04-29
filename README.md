# QtNotepad - 跨平台记事本

基于 C++ 和 Qt 6 的跨平台记事本应用，支持日历管理笔记和自动保存。

## 功能

- 日历视图，点击日期查看/管理笔记
- 有笔记的日期蓝色圆点高亮
- 同一日期支持多条笔记
- 3 秒无操作自动保存 + Ctrl+S/Cmd+S 手动保存
- 原子写入防止数据损坏
- 字数统计
- 保存状态实时显示

## 环境要求

- CMake 3.16+
- Qt 6.2+（需要 Widgets、Core、Gui 模块）
- C++17 编译器

## 安装依赖

### Windows

1. 下载安装 [Qt Online Installer](https://www.qt.io/download-qt-installer)
   - 安装时选择 Qt 6.x → MSVC 或 MinGW 组件
2. 下载安装 [CMake](https://cmake.org/download/)

### macOS

```bash
brew install qt@6 cmake
```

## 构建

### Windows (MSVC)

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -DCMAKE_PREFIX_PATH="C:/Qt/6.7.0/msvc2019_64"
cmake --build . --config Release
```

### Windows (MinGW)

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.7.0/mingw_64"
cmake --build .
```

### macOS

```bash
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH=$(brew --prefix qt@6)
cmake --build .
```

## 数据存储

笔记以 JSON 格式存储在：
- Windows: `C:\Users\<用户名>\Documents\QtNotepad\notes\`
- macOS: `~/Documents/QtNotepad/notes/`

## 项目结构

```
QtNotepad/
├── CMakeLists.txt          # 构建配置
├── README.md
├── src/
│   ├── main.cpp            # 应用入口
│   ├── mainwindow.h/cpp    # 主窗口（布局、交互）
│   ├── calendarwidget.h/cpp # 自定义日历（高亮标记）
│   ├── noteeditor.h/cpp    # 笔记编辑器（标题+内容+字数）
│   ├── notemanager.h/cpp   # 笔记管理（CRUD、原子写入）
│   └── autosaver.h/cpp     # 自动保存（3秒防抖）
└── resources/
    └── icons/
```
