# wow-client-patcher

Patcher cross-platform (Windows, Linux, macOS) para o cliente World of Warcraft 3.3.5a (build 12340),
parte do projeto white-label do servidor AzerothCore self-hosted.

## Objetivo

- Verificar integridade dos arquivos do cliente (SHA-256) a partir de um manifesto de patch.
- Aplicar somente os arquivos necessários (idempotente), com modo `--dry-run`.
- Servir de base para distribuir o cliente white-label em múltiplas versões e sistemas operacionais.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Licença

GPL-2.0 (ver `LICENSE`).
