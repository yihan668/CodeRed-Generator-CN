#pragma once
#include <map>
#include <vector>
#include <string>
#include <filesystem>

/*
# ========================================================================================= #
# 模板配置（中文版）
# ========================================================================================= #
*/

// 取消注释可关闭生成过程中的日志文件写入。
//#define NO_LOGGING

// 如果你的游戏使用宽字符（UTF16），取消注释这一行；默认使用 UTF8。
//#define UTF16

// 如果你的游戏 FString 使用宽字符（UTF16），取消注释这一行。
//#define UTF16_FSTRING

// 以下是生成器的全局配置，请只在 cpp 文件中修改具体数值！

class GConfig
{
private: // 文本对齐间距。
	static uint32_t m_constantSpacing;
	static uint32_t m_commentSpacing; 
	static uint32_t m_enumSpacing;
	static uint32_t m_classSpacing;
	static uint32_t m_structSpacing;
	static uint32_t m_functionSpacing;

public:
	static uint32_t GetConstSpacing();
	static uint32_t GetCommentSpacing();
	static uint32_t GetEnumSpacing();
	static uint32_t GetClassSpacing();
	static uint32_t GetStructSpacing();
	static uint32_t GetFunctionSpacing();

private: // 生成器设置。
	static bool m_useWindows;
	static bool m_useConstants;
	static bool m_removeNativeIndex;
	static bool m_removeNativeFlags;
	static bool m_printEnumFlags;
	static bool m_useEnumClasses;
	static std::string m_enumClassType;
	static uint32_t m_gameAlignment;
	static uint32_t m_finalAlignment;
	static std::vector<std::string> m_blacklistedTypes;
	static std::map<std::string, std::string> m_typeOverrides;

public:
	static bool UsingWindows();
	static bool UsingConstants();
	static bool RemoveNativeIndex();
	static bool RemoveNativeFlags();
	static bool PrintEnumFlags();
	static bool UsingEnumClasses();
	static const std::string& GetEnumClassType();
	static uint32_t GetGameAlignment();
	static uint32_t GetFinalAlignment();
	static bool IsTypeBlacklisted(const std::string& name);
	static bool IsTypeOveridden(const std::string& name);
	static std::string GetTypeOverride(const std::string& name);

private: // ProcessEvent 相关。
	static bool m_useIndex;
	static int32_t m_peIndex;
	static std::string m_peMask;
	static std::pair<uint8_t*, std::string> m_pePattern;

public:
	static bool UsingProcessEventIndex();
	static int32_t GetProcessEventIndex();
	static uint8_t* GetProcessEventPattern();
	static const std::string& GetProcessEventStr();
	static const std::string& GetProcessEventMask();

private: // 全局对象与名称（GObjects / GNames）。
	static bool m_useOffsets;
	static uintptr_t m_gobjectOffset;
	static std::string m_gobjectMask;
	static std::pair<uint8_t*, std::string> m_gobjectPattern;
	static uintptr_t m_gnameOffset;
	static std::string m_gnameMask;
	static std::pair<uint8_t*, std::string> m_gnamePattern;

public:
	static bool UsingOffsets();
	static uintptr_t GetGObjectOffset();
	static uint8_t* GetGObjectPattern();
	static const std::string& GetGObjectStr();
	static const std::string& GetGObjectMask();
	static uintptr_t GetGNameOffset();
	static uint8_t* GetGNamePattern();
	static const std::string& GetGNameStr();
	static const std::string& GetGNameMask();

private: // 游戏信息。
	static std::string m_gameNameLong;
	static std::string m_gameNameShort;
	static std::string m_gameVersion;
	static std::filesystem::path m_outputPath;

public:
	static const std::string& GetGameNameLong();
	static const std::string& GetGameNameShort();
	static const std::string& GetGameVersion();
	static const std::filesystem::path& GetOutputPath();
	static bool HasOutputPath();

public:
	GConfig() = delete;
};

/*
# ========================================================================================= #
#
# ========================================================================================= #
*/