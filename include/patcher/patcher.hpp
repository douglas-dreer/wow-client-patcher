#pragma once

#include <string>
#include <vector>

#include "patcher/manifest.hpp"

namespace patcher {

struct ApplyOptions
{
    std::string clientRoot;
    std::string payloadDir;
    bool dryRun = false;
    bool backup = true; // salva <arquivo>.bak antes de sobrescrever
};

struct ApplyResult
{
    std::vector<std::string> updated;
    std::vector<std::string> skipped;
    std::vector<std::string> failed;
};

// Aplica o manifesto no cliente de forma idempotente:
// - arquivo ausente ou com hash diferente -> copia source do payload;
// - arquivo com hash correto -> ignorado;
// - falha de copia/verificacao -> registrado em failed.
ApplyResult applyManifest(Manifest const& manifest, ApplyOptions const& options);

} // namespace patcher
