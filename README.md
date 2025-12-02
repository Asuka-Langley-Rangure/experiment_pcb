# PCB Footprint Studio

## 项目简介
PCB Footprint Studio 是一个面向对象的数据驱动 PCB 编辑器，采用 Qt Widgets 实现。项目最初用于封装设计，如今扩展为具备层组管理、元件库导入、组件拖放、自动布局、覆铜校验以及基础布线能力的轻量级 PCB 原型工具。

## 功能特性
1. **数据模型**：`Pad`、`Pin`、`GraphicShape`、`MountHole`、`TextLabel` 等类描述焊盘/引脚/丝印等物理属性；新加入的 `ComponentInstance`、`CopperPour`、`NetConnection`、`LayerGroup` 用于组件、覆铜、网络与层组建模，均支持 JSON 序列化。
2. **层组管理**：左侧 Layer Manager 可新增或勾选层组，决定 Top/Bottom/Mechanical 等层的可见性，并设置当前绘制层，画布绘图、覆铜和元件放置都会落在该层。
3. **元件库导入**：Library 面板可搜索资源目录中的 JSON 封装，点击“添加到画布”即可把现有封装实例化为 `ComponentInstance`，支持拖动、复制与属性编辑。
4. **自动布局**：选择多个组件后点击工具栏“自动布局”，系统按照网络权重在一条水平线上重新排列，尽量缩短连线总长度，便于初步排布。
5. **布线/电气连接**：启用“布线”工具后依次点选两个元件引脚，可生成 `NetConnection`，画布渲染绿色走线且实时回显连接长度；网络名称自动编号 `NET1/NET2...`。
6. **覆铜与避让**：启用“覆铜”工具拖动矩形即可生成 `CopperPour`，半透明覆铜会显示在画布前景，若覆铜压住元件或走线会以亮色描边提示需要避让。
7. **拖拽与属性联动**：所有图元、组件和覆铜都支持框选/拖拽，Property 面板可实时修改尺寸、层、钻孔等属性，操作走 `CommandStack` 可撤销/重做。
8. **元件库导出**：`FootprintLibrary` 负责 JSON 存取、版本号维护、`library.json` 汇总导出，可将现有文档同步到资源库供后续复用。

## 目录结构
- `include/core/`：核心类与序列化（Footprint、ComponentInstance、LayerGroup、CopperPour、NetConnection 等）。
- `src/core/`：对应实现与工具（CommandStack、DesignRuleChecker、数据对象实现）。
- `src/ui/`：`MainWindow`、`CanvasWidget`、`PropertyPanel`、`LayerManagerWidget`、`LibraryPanel` 等界面逻辑。
- `src/io/`：封装库加载、保存、导出。
- `resources/`：示例封装库与图标。
- `build/`：默认 CMake 构建目录，可自定义。

## 构建步骤
1. 安装 Qt 6（Widgets）、CMake、支持 C++20 的编译器（Windows 可用 MinGW 或 MSVC）。
2. 在项目根目录执行：
   ```powershell
   cmake -S . -B build
   cmake --build build
   ```
3. 运行 `build/PCBFootprintStudio.exe`，首次启动可在 Library 面板设置元件库路径。
> 若使用 MinGW，请提前安装 Vulkan 头文件或在 CMake 中禁用相关查找，否则 `cmake --build` 会提示 `WrapVulkanHeaders` 缺失。

## 使用指南
1. **基本绘制**：使用焊盘/引脚/丝印/文本/图形工具点击画布即可创建元素，矩形/圆形/线段提供拖动预览。
2. **层组/工作层**：在 Layer Manager 勾选需要显示的层组，选择“工作层”后，覆铜与组件放置都会自动落在该层。
3. **导入元件**：在 Library 面板选中封装点击“添加到画布”，然后切换到“元件”工具并在画布上点击即可实例化该封装，可多次放置。
4. **自动布局**：框选若干组件，点击“自动布局”按钮即可依据现有网络重新排列，快速得到较合理的初始布局。
5. **布线连接**：切换到“布线”工具，点击起始引脚后移动到目标引脚松开鼠标即可生成 Net，绿色连线会实时预览并记录在文档中。
6. **覆铜校验**：使用“覆铜”工具拖拉矩形，生成的覆铜会以半透明颜色显示；若覆盖到组件或走线，会在前景描边提示需调整。
7. **属性与撤销**：Property 面板可修改所选对象的数值属性；所有操作均记录在 `CommandStack`，支持快捷键撤销/重做。

## 数据/库格式
- 单个文档存为 `<name>.json`，由 `Footprint::toJson()` 输出，包含层组、组件实例、网络、覆铜及传统焊盘/丝印。
- `library.json` 是资源库的索引文件，记录导出时间、数量及元件详情，可供版本管理或外部工具读取。
- `ComponentInstance` 内含引用编号、来源封装名、引脚局部坐标、尺寸及层信息；`NetConnection` 用于描述引脚引用与线路途径点；`CopperPour` 保存矩形区域、层、避让间距。

## 后续规划
- 引入更智能的布局/布线算法（力导向、网表驱动、A* 等）。
- 支持覆铜开窗、热焊盘、阻焊桥等高级 PCB 工艺选项。
- 增加与 KiCad / Altium / EasyEDA 等工具的导入导出适配层，形成更完整的工作流。
