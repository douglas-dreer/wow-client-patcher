#include "patcher/patcher.hpp"

#include <filesystem>
#include <fstream>

#include "patcher/sha256.hpp"

namespace fs = std::filesystem;

namespace patcher {

ApplyResult applyManifest(Manifest const& manifest, ApplyOptions const& options)
{
    ApplyResult result;
    for (auto const& entry : manifest.entries)
    {
        fs::path const target = fs::path(options.clientRoot) / entry.path;
        auto const current = sha256File(target.string());
        if (current && *current == entry.sha256)
        {
            result.skipped.push_back(entry.path);
            continue;
        }

        if (options.dryRun)
        {
            result.updated.push_back(entry.path);
            continue;
        }

        fs::path const source = entry.source.empty() ? fs::path(options.payloadDir) / entry.path
                                                     : fs::path(options.payloadDir) / entry.source;
        std::error_code ec;
        if (!fs::exists(source, ec))
        {
            result.failed.push_back(entry.path + " (payload ausente)");
            continue;
        }

        fs::create_directories(target.parent_path(), ec);
        if (options.backup && fs::exists(target, ec))
        {
            fs::path backup = target;
            backup += ".bak";
            fs::copy_file(target, backup, fs::copy_options::overwrite_existing, ec);
        }
        fs::copy_file(source, target, fs::copy_options::overwrite_existing, ec);
        if (ec)
        {
            result.failed.push_back(entry.path + " (" + ec.message() + ")");
            continue;
        }

        auto const after = sha256File(target.string());
        if (!after || *after != entry.sha256)
        {
            result.failed.push_back(entry.path + " (checksum pos-patch invalido)");
            continue;
        }
        result.updated.push_back(entry.path);
    }
    return result;
}

} // namespace patcher
