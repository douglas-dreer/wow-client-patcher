#include "patcher/manifest.hpp"

#include <fstream>
#include <sstream>

namespace patcher {

namespace {

std::string trim(std::string const& value)
{
    auto const begin = value.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos)
        return {};
    auto const end = value.find_last_not_of(" \t\r\n");
    return value.substr(begin, end - begin + 1);
}

} // namespace

std::optional<Manifest> Manifest::parse(std::string const& text)
{
    Manifest manifest;
    ManifestEntry current;
    bool inSection = false;

    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']')
        {
            if (inSection)
            {
                if (current.path.empty() || current.sha256.empty())
                    return std::nullopt;
                manifest.entries.push_back(current);
            }
            current = {};
            inSection = true;
            continue;
        }

        auto const equals = line.find('=');
        if (equals == std::string::npos)
            return std::nullopt;
        std::string const key = trim(line.substr(0, equals));
        std::string const value = trim(line.substr(equals + 1));

        if (!inSection)
        {
            if (key == "version")
                manifest.version = value;
            continue;
        }

        if (key == "path")
            current.path = value;
        else if (key == "sha256")
            current.sha256 = value;
        else if (key == "source")
            current.source = value;
        else if (key == "size")
            current.size = std::stoull(value);
    }

    if (inSection)
    {
        if (current.path.empty() || current.sha256.empty())
            return std::nullopt;
        manifest.entries.push_back(current);
    }

    if (manifest.version.empty())
        return std::nullopt;
    return manifest;
}

std::optional<Manifest> Manifest::fromFile(std::string const& path)
{
    std::ifstream file(path);
    if (!file)
        return std::nullopt;
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return parse(buffer.str());
}

} // namespace patcher
