#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace patcher {

// SHA-256 (FIPS 180-4) em hexadecimal minusculo.
std::string sha256Hex(std::string_view data);

// SHA-256 do conteudo de um arquivo; nullopt se o arquivo nao puder ser lido.
std::optional<std::string> sha256File(std::string const& path);

} // namespace patcher
