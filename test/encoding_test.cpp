// 编码自检：验证 BOM 写入、中文注释落盘、UTF-8 -> UTF-16 转换。
#include "../pch.hpp"
#include "../Framework/Printer.hpp"
#include "../Framework/Localization.hpp"
#include "../Engine/Engine.hpp"

#include <iostream>

int main()
{
    Loc::SetupConsole();

    // 1) UTF-8 -> UTF-16 往返校验
    const std::string zh = "SDK 生成完成，耗时 1.2345 秒！";
    const std::wstring wide = Loc::ToWide(zh);
    const std::string back = Loc::ToUtf8(wide);
    std::cout << "[1] utf8->utf16->utf8 roundtrip: " << (back == zh ? "OK" : "FAIL") << "\n";
    std::cout << "    wide length = " << wide.size() << " (expect " << zh.size() / 3 + 12 << " approx)\n";

    // 2) 中文路径支持
    const std::filesystem::path zhPath = Loc::ToPath("中文目录/测试");
    std::cout << "[2] chinese path roundtrip: "
              << (Loc::PathToUtf8(zhPath) == "中文目录/测试" ? "OK" : "FAIL") << "\n";

    // 3) 生成一个带中文注释的示例头文件
    const std::filesystem::path outFile = Loc::ToPath("自检输出_测试.hpp");
    std::ofstream file(outFile, std::ios::binary);
    if (!file.is_open())
    {
        std::cout << "[3] open output FAIL\n";
        return 1;
    }

    Printer::Header(file, "SdkHeaders", "hpp", false);
    Printer::Section(file, "结构体");
    file << "struct FExample { int32_t Value; };\n";
    Printer::Section(file, "类");
    file << "class UExample { public: void Function(); };\n";
    Printer::Footer(file, false);
    file.close();

    // 4) 校验 BOM
    std::ifstream check(outFile, std::ios::binary);
    unsigned char bom[3] = { 0, 0, 0 };
    check.read(reinterpret_cast<char*>(bom), 3);
    check.close();

    const bool bomOk = (bom[0] == 0xEF && bom[1] == 0xBB && bom[2] == 0xBF);
    std::cout << "[3] utf-8 bom written: " << (bomOk ? "OK" : "FAIL") << "\n";
    std::cout << "[4] output file: " << Loc::PathToUtf8(std::filesystem::absolute(outFile)) << "\n";

    return bomOk && (back == zh) ? 0 : 1;
}
