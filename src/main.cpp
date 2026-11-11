#include <iostream>
#include <string>

#include "patcher/manifest.hpp"
#include "patcher/patcher.hpp"
#include "patcher/version.hpp"

namespace {

void usage(char const* program)
{
    std::cout << "Uso:\n"
              << "  " << program << " --version\n"
              << "  " << program << " apply <manifest.ini> <client-root> <payload-dir> [--dry-run]\n";
}

} // namespace

int main(int argc, char** argv)
{
    if (argc == 2 && std::string(argv[1]) == "--version")
    {
        std::cout << "wow-client-patcher " << WOW_CLIENT_PATCHER_VERSION << "\n";
        return 0;
    }

    if (argc < 5 || std::string(argv[1]) != "apply")
    {
        usage(argv[0]);
        return 1;
    }

    auto const manifest = patcher::Manifest::fromFile(argv[2]);
    if (!manifest)
    {
        std::cerr << "Manifesto invalido ou inacessivel: " << argv[2] << "\n";
        return 2;
    }

    patcher::ApplyOptions options;
    options.clientRoot = argv[3];
    options.payloadDir = argv[4];
    options.dryRun = argc > 5 && std::string(argv[5]) == "--dry-run";

    auto const result = patcher::applyManifest(*manifest, options);
    std::cout << "manifesto: " << manifest->version << "\n"
              << "atualizados: " << result.updated.size() << "\n"
              << "ja em dia:   " << result.skipped.size() << "\n"
              << "falhas:      " << result.failed.size() << "\n";
    for (auto const& failure : result.failed)
        std::cerr << "  FALHA: " << failure << "\n";
    return result.failed.empty() ? 0 : 3;
}
