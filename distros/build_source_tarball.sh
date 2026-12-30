#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

detect_version() {
    local ver=""
    if [[ -f "$ROOT_DIR/dialogs/aboutdialog.ui" ]]; then
        ver="$(sed -n 's/.*<string>Versão \([^<]*\)<\/string>.*/\1/p' "$ROOT_DIR/dialogs/aboutdialog.ui" | head -n 1)"
    fi
    if [[ -z "$ver" && -f "$ROOT_DIR/update_version.sh" ]]; then
        ver="$(sed -n 's/^base="\([^"]*\)".*/\1/p' "$ROOT_DIR/update_version.sh" | head -n 1)"
    fi
    if [[ -z "$ver" ]]; then
        ver="1.0"
    fi
    echo "$ver"
}

usage() {
    cat <<EOF
Uso: $(basename "$0") [opções]

Gera um source tarball limpo do QtKamal (sem artefatos de build ou binários).

Opções:
  -v, --version VERSAO   Versão do pacote (padrão: detectada em dialogs/aboutdialog.ui)
  -o, --output DIR       Diretório de saída (padrão: release)
  -f, --format FORMATO   Formato de compactação: tar.gz ou tar.xz (padrão: tar.gz)
  -h, --help             Exibe esta ajuda
EOF
}

VERSION="$(detect_version)"
OUT_DIR="$ROOT_DIR/release"
FORMAT="tar.gz"

while [[ $# -gt 0 ]]; do
    case "$1" in
        -v|--version)
            VERSION="${2:?Informe uma versão após $1}"
            shift 2
            ;;
        -o|--output)
            OUT_DIR="${2:?Informe um diretório após $1}"
            shift 2
            ;;
        -f|--format)
            FORMAT="${2:?Informe tar.gz ou tar.xz após $1}"
            shift 2
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo "Erro: opção desconhecida: $1" >&2
            usage >&2
            exit 1
            ;;
    esac
done

case "$FORMAT" in
    tar.gz)
        TAR_COMPRESS=(-z)
        ;;
    tar.xz)
        TAR_COMPRESS=(-J)
        ;;
    *)
        echo "Erro: formato inválido '$FORMAT'. Use 'tar.gz' ou 'tar.xz'." >&2
        exit 1
        ;;
esac

if ! command -v tar >/dev/null 2>&1; then
    echo "Erro: comando 'tar' não encontrado." >&2
    exit 1
fi

mkdir -p "$OUT_DIR"
OUT_DIR="$(cd "$OUT_DIR" && pwd)"

PKG_NAME="qtkamal-${VERSION}"
ARCHIVE_PATH="${OUT_DIR}/${PKG_NAME}-src.${FORMAT}"
CHECKSUM_PATH="${ARCHIVE_PATH}.sha256"

echo "Gerando source tarball: ${ARCHIVE_PATH}"

TAR_ARGS=(
    --create
    "${TAR_COMPRESS[@]}"
    --file "$ARCHIVE_PATH"
    --owner=0
    --group=0
    --numeric-owner
    --transform "s,^\.,${PKG_NAME},"
    --exclude='./.git'
    --exclude='./.git/*'
    --exclude='build'
    --exclude='build-coverage'
    --exclude='.moc'
    --exclude='.obj'
    --exclude='.rcc'
    --exclude='.ui'
    --exclude='./release'
    --exclude='./release/*'
    --exclude='./lib/gsl.tar.gz'
    --exclude='*.pro.user'
    --exclude='*.ui-e'
    --exclude='*.o'
    --exclude='*.deb'
    --exclude='*.sha256'
    --exclude='moc_*.cpp'
    --exclude='qrc_*.cpp'
    --exclude='ui_*.h'
)

if tar --help 2>&1 | grep -q -- '--sort'; then
    TAR_ARGS+=(--sort=name)
fi

tar -C "$ROOT_DIR" "${TAR_ARGS[@]}" .

if command -v sha256sum >/dev/null 2>&1; then
    (cd "$OUT_DIR" && sha256sum "$(basename "$ARCHIVE_PATH")" > "$CHECKSUM_PATH")
    echo "Checksum salvo em: ${CHECKSUM_PATH}"
fi

SIZE="$(du -h "$ARCHIVE_PATH" | cut -f1)"
echo "Concluído: ${ARCHIVE_PATH} (${SIZE})"
