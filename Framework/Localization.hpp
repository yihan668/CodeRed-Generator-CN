#pragma once
#include "../pch.hpp"

/*
# ========================================================================================= #
# 中文显示支持（UTF-8 / UTF-16 转换、BOM 写入、中文路径支持）
# ========================================================================================= #
#
# 生成器内部所有字符串统一使用 UTF-8 存储：
#   - 弹窗使用 MessageBoxW + UTF-16，保证中文在任何系统区域设置下都不乱码。
#   - 生成的文件写入 UTF-8 BOM，保证 Visual Studio / VSCode / CLion 打开时中文注释正常显示。
#   - 路径使用 UTF-8 -> UTF-16 转换后再交给 std::filesystem，支持中文目录名。
#
# ========================================================================================= #
*/

namespace Loc
{
	// UTF-8 -> UTF-16
	std::wstring ToWide(const std::string& utf8);

	// UTF-16 -> UTF-8
	std::string ToUtf8(const std::wstring& wide);

	// 由 UTF-8 字符串构造文件系统路径（支持中文路径）
	std::filesystem::path ToPath(const std::string& utf8);

	// 把 UTF-8 路径转换成可打印的 UTF-8 字符串
	std::string PathToUtf8(const std::filesystem::path& path);

	// 在文件开头写入 UTF-8 BOM（EF BB BF），只应在文件刚打开时调用一次。
	void WriteBom(std::ofstream& stream);

	// 以 UTF-8 编码追加一行（自动补换行）。
	void WriteLine(std::ofstream& stream, const std::string& line);

	// 设置当前控制台的输出代码页为 UTF-8（如果存在控制台）。
	void SetupConsole();
}
