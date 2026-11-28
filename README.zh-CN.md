# CodeRed Generator 中文版

基于 [CodeRedModding/CodeRed-Generator](https://github.com/CodeRedModding/CodeRed-Generator) v1.2.1 的汉化分支。

这是一个面向 Unreal Engine 3 游戏的内部 SDK 生成器（C++20，编译产物为 DLL，需手动注入目标进程）。

## 中文版做了什么

| 项目 | 说明 |
|---|---|
| 弹窗提示 | 全部改为中文，并使用 `MessageBoxW` + UTF-16，任何系统区域设置下都不会乱码 |
| 日志文件 | 日志文本中文化，文件以 UTF-8 BOM 开头，记事本 / VSCode / Notepad++ 打开均正常 |
| 生成文件注释 | 文件头、段落标题（结构体 / 类 / 常量 / 枚举 / 参数 / 函数）全部中文 |
| 文件编码 | 所有生成的 `.hpp` / `.cpp` 自动写入 UTF-8 BOM，Visual Studio 直接识别为 UTF-8，中文注释不乱码 |
| 中文路径 | 新增 `Framework/Localization.*`，输出目录支持中文，例如 `D:/游戏SDK/输出` |
| 配置注释 | `Engine/Template/Configuration.cpp/.hpp` 的说明全部中文 |
| 工程兼容 | 移除 MSVC 专有的 `<xlocale>`；`FPointer` / `FQWord` 前置定义；补充 `<vector>` / `<stdint.h>`；工程加 `/utf-8` |

> 生成器内部的类名、函数名、偏移等一律保持英文 —— 那些是 UE3 反射数据的原始标识符，翻译后会编译不过。

## 目录结构

```
CodeRed-Generator/
├─ dllmain.cpp                # 生成核心 + 弹窗 + 日志
├─ Framework/
│  ├─ Localization.hpp/.cpp   # 新增：UTF-8/UTF-16 转换、BOM、中文路径
│  ├─ Printer.hpp/.cpp        # 生成文件头部 / 段落 / 页脚
│  └─ Member.hpp/.cpp
├─ Engine/
│  ├─ Engine.hpp/.cpp
│  ├─ Template/               # 模板工程（默认使用这个）
│  └─ Dishonored/             # 示例游戏
└─ .github/workflows/build.yml # 云端 MSVC 编译
```

## 编译

### 方式一：Visual Studio（推荐）

1. 安装 Visual Studio 2022（含「使用 C++ 的桌面开发」工作负载）。
2. 打开 `CodeRedGenerator.sln`。
3. 选择 `Release` + `x64`（或 `x86`），生成解决方案。
4. 产物：`x64/Release/CodeRedGenerator.dll` 或 `Release/CodeRedGenerator.dll`。

工程已设置 `/utf-8`，源码按 UTF-8 解析；**不要**把源码另存为 GBK，否则中文会乱码。

### 方式二：GitHub Actions（无需本地环境）

推送到 `main` 分支后自动触发，或在 Actions 页面手动 `Run workflow`。
完成后在运行详情页底部下载 `CodeRedGenerator-x64` / `CodeRedGenerator-x86` 产物。

### 方式三：命令行

```bat
msbuild CodeRedGenerator.sln /m /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143
```

## 使用

1. 复制 `Engine/Template` 为你的游戏名目录，并在 `Engine/Engine.hpp` 里改 include。
2. 打开 `Engine/Template/Configuration.cpp`，至少要改：

```cpp
// 输出目录，支持中文
std::filesystem::path GConfig::m_outputPath = Loc::ToPath("D:/游戏SDK/输出");

// 游戏名（会显示在生成文件头部，也用于子目录名）
std::string GConfig::m_gameNameLong  = "我的游戏";
std::string GConfig::m_gameNameShort = "MyGame";
std::string GConfig::m_gameVersion   = "1.0.0.0";
```

3. 按需配置对齐（`m_gameAlignment` / `m_finalAlignment`）、GObjects / GNames 的偏移或特征码、ProcessEvent。
4. 在 `GameDefines.hpp` 中用 `REGISTER_MEMBER` 填写类/结构体成员。
5. 编译出 DLL，注入游戏。注入后会依次弹出中文提示：
   - 「SDK 已开始生成，在弹出完成提示前请不要关闭游戏！」
   - 「SDK 生成完成，耗时 X 秒！」
6. 输出目录结构：

```
<输出目录>/<游戏短名>/
├─ SDK_HEADERS/            # 各包的 structs / classes / parameters / functions
├─ SdkHeaders.hpp
├─ SdkConstants.hpp
├─ GameDefines.hpp / .cpp
└─ CodeRedGenerator.log    # UTF-8 BOM，中文日志
```

## 中文显示相关说明

- 内部字符串统一 UTF-8；弹窗时转 UTF-16 交给 `MessageBoxW`。
- 写文件时先写 `EF BB BF`（UTF-8 BOM）。若你用 CLion / VSCode，无需额外设置；若用旧版 MSVC 打开生成文件，也因 BOM 而正确识别。
- 路径经 `MultiByteToWideChar(CP_UTF8)` 转成宽字符再交给 `std::filesystem`，所以中文目录、中文用户名下的桌面路径都能正常工作。

## 已知限制

- 仅在 Windows 上可编译运行。
- `m_outputPath` 使用 `Loc::ToPath(...)` 时传的是 UTF-8 字面量；如果你的源文件被存成 GBK，中文会解析错误，请保持 UTF-8。
- 生成器本身不做字符串本地化，游戏内的中文文本取决于游戏自身的 `FString` 编码（`UTF16` / `UTF16_FSTRING` 宏）。

## 许可

沿用上游 `LICENSE`。
