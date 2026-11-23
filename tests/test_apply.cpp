#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

#include "patcher/manifest.hpp"
#include "patcher/patcher.hpp"
#include "patcher/sha256.hpp"

namespace fs = std::filesystem;

int main()
{
    fs::path const base = fs::temp_directory_path() / "wow_patcher_test";
    fs::remove_all(base);
    fs::create_directories(base / "client" / "Data");
    fs::create_directories(base / "payload" / "Data");
    std::ofstream(base / "payload" / "Data" / "realmlist.wtf") << "set realmlist 10.1.2.16\n";

    std::string const hash = patcher::sha256Hex("set realmlist 10.1.2.16\n");
    std::string const manifestText =
        "version = 0.1.0\n\n[file]\npath = Data/realmlist.wtf\nsha256 = " + hash +
        "\nsource = Data/realmlist.wtf\n";
    auto const manifest = patcher::Manifest::parse(manifestText);
    if (!manifest)
    {
        std::cerr << "manifesto invalido\n";
        return EXIT_FAILURE;
    }

    patcher::ApplyOptions options{base.string() + "/client", base.string() + "/payload", false};

    auto first = patcher::applyManifest(*manifest, options);
    if (first.updated.size() != 1 || !first.failed.empty())
    {
        std::cerr << "primeira aplicacao deveria atualizar 1 arquivo\n";
        return EXIT_FAILURE;
    }

    auto second = patcher::applyManifest(*manifest, options);
    if (!second.updated.empty() || second.skipped.size() != 1)
    {
        std::cerr << "segunda aplicacao deveria ser idempotente\n";
        return EXIT_FAILURE;
    }

    // Arquivo desatualizado -> deve ser reaplicado com backup.
    std::ofstream(base / "client" / "Data" / "realmlist.wtf") << "set realmlist 127.0.0.1\n";
    auto third = patcher::applyManifest(*manifest, options);
    if (third.updated.size() != 1)
    {
        std::cerr << "terceira aplicacao deveria atualizar 1 arquivo\n";
        return EXIT_FAILURE;
    }
    if (!fs::exists(base / "client" / "Data" / "realmlist.wtf.bak"))
    {
        std::cerr << "backup nao criado\n";
        return EXIT_FAILURE;
    }

    fs::remove_all(base);
    std::cout << "OK\n";
    return EXIT_SUCCESS;
}
