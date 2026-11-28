#include "Configuration.hpp"
#include "PiecesOfCode.hpp"
#include "../../Framework/Localization.hpp"

/*
# ========================================================================================= #
# 文本对齐间距
# ========================================================================================= #
*/

uint32_t GConfig::m_constantSpacing = 60;

uint32_t GConfig::m_commentSpacing = 30;

uint32_t GConfig::m_enumSpacing = 50;

uint32_t GConfig::m_classSpacing = 50;

uint32_t GConfig::m_structSpacing = 50;

uint32_t GConfig::m_functionSpacing = 50;

uint32_t GConfig::GetConstSpacing()
{
    return m_constantSpacing;
}

uint32_t GConfig::GetCommentSpacing()
{
    return m_commentSpacing;
}

uint32_t GConfig::GetEnumSpacing()
{
    return m_enumSpacing;
}

uint32_t GConfig::GetClassSpacing()
{
    return m_classSpacing;
}

uint32_t GConfig::GetStructSpacing()
{
    return m_structSpacing;
}

uint32_t GConfig::GetFunctionSpacing()
{
    return m_functionSpacing;
}

/*
# ========================================================================================= #
# 生成器设置
# ========================================================================================= #
*/

// 设为 true 时，生成的 SDK 会自动包含 "Windows.h"，并重命名部分可能与 Windows 宏冲突的函数。
bool GConfig::m_useWindows = true;

// 如果你希望用对象内部整数（ObjectInternalInteger）来查找静态类和函数，设为 true；注意游戏每次更新后这些值都会变化。
bool GConfig::m_useConstants = true;

// 是否在调用 ProcessEvent 之前去掉函数上的 "iNative" 索引。
bool GConfig::m_removeNativeIndex = true;

// 是否在调用 ProcessEvent 之前去掉函数上的 "FUNC_Native" 标志位。
bool GConfig::m_removeNativeFlags = true;

// 是否在最终 SDK 中输出 EFunctionFlags、EPropertyFlags、EObjectFlags 这几个枚举。
bool GConfig::m_printEnumFlags = true;

// 是否使用强类型枚举（enum class）代替普通枚举。
bool GConfig::m_useEnumClasses = true;

// 当 "m_useEnumClasses" 为 true 时，枚举的底层类型。
std::string GConfig::m_enumClassType = "uint8_t";

// 用于计算属性大小和补齐缺失的偏移。
uint32_t GConfig::m_gameAlignment = 0x4;

// 最终 SDK 中强制使用的对齐。
uint32_t GConfig::m_finalAlignment = 0x4;

// 不希望出现在最终 SDK 中的类名或结构体名。
std::vector<std::string> GConfig::m_blacklistedTypes = { "FPointer", "FQWord", "FScriptDelegate" };

// 用你自己写的自定义结构体覆盖同名结构体。
std::map<std::string, std::string> GConfig::m_typeOverrides = {
    { "FExampleStruct", PiecesOfTypes::Example_Struct }
};

bool GConfig::UsingWindows()
{
    return m_useWindows;
}

bool GConfig::UsingConstants()
{
    return m_useConstants;
}

bool GConfig::RemoveNativeIndex()
{
    return m_removeNativeIndex;
}

bool GConfig::RemoveNativeFlags()
{
    return m_removeNativeFlags;
}

bool GConfig::PrintEnumFlags()
{
    return m_printEnumFlags;
}

bool GConfig::UsingEnumClasses()
{
    return m_useEnumClasses;
}

const std::string& GConfig::GetEnumClassType()
{
    return m_enumClassType;
}

uint32_t GConfig::GetGameAlignment()
{
    return m_gameAlignment;
}

uint32_t GConfig::GetFinalAlignment()
{
    return m_finalAlignment;
}

bool GConfig::IsTypeBlacklisted(const std::string& name)
{
    if (!m_blacklistedTypes.empty() && !name.empty())
    {
        return (std::find(m_blacklistedTypes.begin(), m_blacklistedTypes.end(), name) != m_blacklistedTypes.end());
    }

    return false;
}

bool GConfig::IsTypeOveridden(const std::string& name)
{
    if (!name.empty())
    {
        return m_typeOverrides.contains(name);
    }

    return false;
}

std::string GConfig::GetTypeOverride(const std::string& name)
{
    if (IsTypeOveridden(name))
    {
        return m_typeOverrides[name];
    }

    return "";
}

/*
# ========================================================================================= #
# ProcessEvent
# ========================================================================================= #
*/

// 如果你想用 "m_peIndex"，把这里改成 true；否则会根据 "m_peMask" 和 "m_pePattern" 生成虚函数。
bool GConfig::m_useIndex = false;

// ProcessEvent 在 UObject 虚函数表（VfTable）中的位置。
int32_t GConfig::m_peIndex = -1;

// 半字节掩码，未知数据用问号表示。
std::string GConfig::m_peMask = "xxx???x";

// 第一个值是实际的十六进制转义特征码，第二个值是最终打印到 SDK 中的字符串形式。
std::pair<uint8_t*, std::string> GConfig::m_pePattern = { (uint8_t*)"\x10\x11\x12\x00\x00\x00\x13", "\\x10\\x11\\x12\\x00\\x00\\x00\\x13" };

bool GConfig::UsingProcessEventIndex()
{
    return (m_useIndex && (m_peIndex != -1));
}

int32_t GConfig::GetProcessEventIndex()
{
    return m_peIndex;
}

const std::string& GConfig::GetProcessEventMask()
{
    return m_peMask;
}

uint8_t* GConfig::GetProcessEventPattern()
{
    return m_pePattern.first;
}

const std::string& GConfig::GetProcessEventStr()
{
    return m_pePattern.second;
}

/*
# ========================================================================================= #
# 全局对象与名称（GObjects / GNames）
# ========================================================================================= #
*/

// 是否使用偏移（offsets）或特征码（patterns）来初始化全局对象与名称。
bool GConfig::m_useOffsets = false;

uintptr_t GConfig::m_gobjectOffset = 0x0;

// 半字节掩码，未知数据用问号表示。
std::string GConfig::m_gobjectMask = "xxx???x";

// 第一个值是实际的十六进制转义特征码，第二个值是最终打印到 SDK 中的字符串形式。
std::pair<uint8_t*, std::string> GConfig::m_gobjectPattern = { (uint8_t*)"\x10\x11\x12\x00\x00\x00\x13", "\\x10\\x11\\x12\\x00\\x00\\x00\\x13" };

uintptr_t GConfig::m_gnameOffset = 0x0;

// 半字节掩码，未知数据用问号表示。
std::string GConfig::m_gnameMask = "xxx???x";

// 第一个值是实际的十六进制转义特征码，第二个值是最终打印到 SDK 中的字符串形式。
std::pair<uint8_t*, std::string> GConfig::m_gnamePattern = { (uint8_t*)"\x10\x11\x12\x00\x00\x00\x13", "\\x10\\x11\\x12\\x00\\x00\\x00\\x13" };

bool GConfig::UsingOffsets()
{
    return m_useOffsets;
}

uintptr_t GConfig::GetGObjectOffset()
{
    return m_gobjectOffset;
}

uint8_t* GConfig::GetGObjectPattern()
{
    return m_gobjectPattern.first;
}

const std::string& GConfig::GetGObjectStr()
{
    return m_gobjectPattern.second;
}

const std::string& GConfig::GetGObjectMask()
{
    return m_gobjectMask;
}

uintptr_t GConfig::GetGNameOffset()
{
    return m_gnameOffset;
}

uint8_t* GConfig::GetGNamePattern()
{
    return m_gnamePattern.first;
}

const std::string& GConfig::GetGNameStr()
{
    return m_gnamePattern.second;
}

const std::string& GConfig::GetGNameMask()
{
    return m_gnameMask;
}

/*
# ========================================================================================= #
# 游戏信息
# ========================================================================================= #
*/

// 主要用于每个生成文件顶部的注释标题，可以写中文。
std::string GConfig::m_gameNameLong = "模板游戏";

// 用作输出文件夹名称，同时出现在每个文件顶部的注释标题里。
std::string GConfig::m_gameNameShort = "TSDK";

// 可选，主要方便你自己区分不同版本的 SDK。
std::string GConfig::m_gameVersion = "1.0.0.0";

// 你希望 SDK 生成到哪个目录。支持中文路径，请用 Loc::ToPath 包住路径字符串，例如：
//     Loc::ToPath("D:/游戏SDK/输出")
// 直接写 "D:/游戏SDK/输出" 也可以，但用 Loc::ToPath 能保证在任何系统区域设置下都正确。
std::filesystem::path GConfig::m_outputPath = Loc::ToPath("I_FORGOT_TO_SET_A_PATH");

const std::string& GConfig::GetGameNameLong()
{
    return m_gameNameLong;
}

const std::string& GConfig::GetGameNameShort()
{
    return m_gameNameShort;
}

const std::string& GConfig::GetGameVersion()
{
    return m_gameVersion;
}

const std::filesystem::path& GConfig::GetOutputPath()
{
    return m_outputPath;
}

bool GConfig::HasOutputPath()
{
    return (!GetOutputPath().string().empty() && (GetOutputPath().string() != "I_FORGOT_TO_SET_A_PATH"));
}

/*
# ========================================================================================= #
#
# ========================================================================================= #
*/
