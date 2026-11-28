#include "Localization.hpp"

namespace Loc
{
    std::wstring ToWide(const std::string& utf8)
    {
        if (utf8.empty())
        {
            return std::wstring();
        }

        const int size = ::MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), nullptr, 0);

        if (size <= 0)
        {
            // 退化为按本地代码页解析，至少不会返回空串。
            const int ansiSize = ::MultiByteToWideChar(CP_ACP, 0, utf8.c_str(), static_cast<int>(utf8.size()), nullptr, 0);

            if (ansiSize <= 0)
            {
                return std::wstring();
            }

            std::wstring ansiBuffer(static_cast<size_t>(ansiSize), L'\0');
            ::MultiByteToWideChar(CP_ACP, 0, utf8.c_str(), static_cast<int>(utf8.size()), ansiBuffer.data(), ansiSize);
            return ansiBuffer;
        }

        std::wstring buffer(static_cast<size_t>(size), L'\0');
        ::MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), buffer.data(), size);
        return buffer;
    }

    std::string ToUtf8(const std::wstring& wide)
    {
        if (wide.empty())
        {
            return std::string();
        }

        const int size = ::WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);

        if (size <= 0)
        {
            return std::string();
        }

        std::string buffer(static_cast<size_t>(size), '\0');
        ::WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), static_cast<int>(wide.size()), buffer.data(), size, nullptr, nullptr);
        return buffer;
    }

    std::filesystem::path ToPath(const std::string& utf8)
    {
        return std::filesystem::path(ToWide(utf8));
    }

    std::string PathToUtf8(const std::filesystem::path& path)
    {
        return ToUtf8(path.wstring());
    }

    void WriteBom(std::ofstream& stream)
    {
        if (stream.is_open() && stream.tellp() == std::streampos(0))
        {
            static constexpr char bom[3] = { '\xEF', '\xBB', '\xBF' };
            stream.write(bom, 3);
        }
    }

    void WriteLine(std::ofstream& stream, const std::string& line)
    {
        if (stream.is_open())
        {
            stream << line << "\n";
        }
    }

    void SetupConsole()
    {
        if (::GetConsoleWindow() != nullptr)
        {
            ::SetConsoleOutputCP(CP_UTF8);
            ::SetConsoleCP(CP_UTF8);
        }
    }
}
