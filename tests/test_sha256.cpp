#include <cstdlib>
#include <iostream>

#include "patcher/sha256.hpp"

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
    // Vetores conhecidos (FIPS 180-4).
    CHECK(patcher::sha256Hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(patcher::sha256Hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(patcher::sha256Hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
          "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");

    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
