#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace patcher {

struct ManifestEntry
{
    std::string path;    // caminho relativo dentro do cliente
    std::string sha256;  // hash esperado apos o patch
    std::string source;  // arquivo no payload do patch
    std::uint64_t size = 0;
};

struct Manifest
{
    std::string version;
    std::vector<ManifestEntry> entries;

    static std::optional<Manifest> parse(std::string const& text);
    static std::optional<Manifest> fromFile(std::string const& path);
};

} // namespace patcher
