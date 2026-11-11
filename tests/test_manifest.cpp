#include <cstdlib>
#include <iostream>

#include "patcher/manifest.hpp"

#define CHECK(expr)                                                                  \
    do                                                                               \
    {                                                                                \
        if (!(expr))                                                                 \
        {                                                                            \
            std::cerr << "FALHOU: " #expr " em " << __FILE__ << ":" << __LINE__ << "\n"; \
            return EXIT_FAILURE;                                                     \
        }                                                                            \
    } while (false)

int main()
{
    auto const manifest = patcher::Manifest::parse(R"(# comentario
version = 1.4.0

[file]
path = Data/enUS/realmlist.wtf
sha256 = abc123
source = payload/realmlist.wtf
size = 64

[file]
path = Data/enUS/config.wtf
sha256 = def456
)");
    CHECK(manifest.has_value());
    CHECK(manifest->version == "1.4.0");
    CHECK(manifest->entries.size() == 2);
    CHECK(manifest->entries[0].path == "Data/enUS/realmlist.wtf");
    CHECK(manifest->entries[0].source == "payload/realmlist.wtf");
    CHECK(manifest->entries[0].size == 64);

    CHECK(!patcher::Manifest::parse("[file]\npath = x\n").has_value()); // sem version
    CHECK(!patcher::Manifest::parse("version = 1\n[file]\npath = x\n").has_value()); // sem sha256

    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
