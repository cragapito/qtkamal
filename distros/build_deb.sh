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

Compila o QtKamal (em diretório temporário) e gera um pacote .deb instalável.

Dependências de compilação (Debian/Ubuntu):
  qtbase5-dev qt5-qmake libgsl-dev libquazip5-dev build-essential dpkg-dev

Opções:
  -v, --version VERSAO   Versão do pacote (padrão: detectada em dialogs/aboutdialog.ui)
  -r, --revision REV     Revisão Debian (padrão: 1)
  -o, --output DIR       Diretório de saída (padrão: release)
  -h, --help             Exibe esta ajuda
EOF
}

VERSION="$(detect_version)"
REVISION="1"
OUT_DIR="$ROOT_DIR/release"

while [[ $# -gt 0 ]]; do
    case "$1" in
        -v|--version)
            VERSION="${2:?Informe uma versão após $1}"
            shift 2
            ;;
        -r|--revision)
            REVISION="${2:?Informe uma revisão após $1}"
            shift 2
            ;;
        -o|--output)
            OUT_DIR="${2:?Informe um diretório após $1}"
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

for cmd in qmake make dpkg dpkg-deb strip; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "Erro: ferramenta obrigatória '$cmd' não encontrada." >&2
        exit 1
    fi
done

mkdir -p "$OUT_DIR"
OUT_DIR="$(cd "$OUT_DIR" && pwd)"

ARCH="$(dpkg --print-architecture)"
DEB_VERSION="${VERSION}-${REVISION}"
PKG_BASENAME="qtkamal_${DEB_VERSION}_${ARCH}"
DEB_PATH="${OUT_DIR}/${PKG_BASENAME}.deb"
CHECKSUM_PATH="${DEB_PATH}.sha256"

WORK_DIR="$(mktemp -d -t qtkamal-deb-XXXXXX)"
trap 'rm -rf "$WORK_DIR"' EXIT

BUILD_DIR="${WORK_DIR}/build"
STAGE_DIR="${WORK_DIR}/${PKG_BASENAME}"
mkdir -p "$BUILD_DIR" "$STAGE_DIR"
chmod 0755 "$STAGE_DIR"

echo "==> Compilando QtKamal ${DEB_VERSION} (${ARCH})..."
(
    cd "$BUILD_DIR"
    qmake CONFIG+=release "$ROOT_DIR/qtkamal.pro"
    make -j"$(nproc)"
)

if [[ ! -x "$BUILD_DIR/qtkamal" ]]; then
    echo "Erro: binário '$BUILD_DIR/qtkamal' não foi gerado." >&2
    exit 1
fi

echo "==> Montando estrutura do pacote em ${STAGE_DIR}..."
install -d \
    "$STAGE_DIR/DEBIAN" \
    "$STAGE_DIR/usr/bin" \
    "$STAGE_DIR/usr/share/applications" \
    "$STAGE_DIR/usr/share/icons/hicolor/256x256/apps" \
    "$STAGE_DIR/usr/share/icons/hicolor/64x64/apps" \
    "$STAGE_DIR/usr/share/doc/qtkamal"

install -m 0755 "$BUILD_DIR/qtkamal" "$STAGE_DIR/usr/bin/qtkamal"
strip --strip-unneeded "$STAGE_DIR/usr/bin/qtkamal"

if [[ -f "$ROOT_DIR/kamal.png" ]]; then
    install -m 0644 "$ROOT_DIR/kamal.png" "$STAGE_DIR/usr/share/icons/hicolor/256x256/apps/qtkamal.png"
fi
if [[ -f "$ROOT_DIR/res/kamal_64x64.png" ]]; then
    install -m 0644 "$ROOT_DIR/res/kamal_64x64.png" "$STAGE_DIR/usr/share/icons/hicolor/64x64/apps/qtkamal.png"
fi

if [[ -f "$ROOT_DIR/LICENSE" ]]; then
    install -m 0644 "$ROOT_DIR/LICENSE" "$STAGE_DIR/usr/share/doc/qtkamal/copyright"
fi
if [[ -f "$ROOT_DIR/README.md" ]]; then
    install -m 0644 "$ROOT_DIR/README.md" "$STAGE_DIR/usr/share/doc/qtkamal/README.md"
fi
if [[ -f "$ROOT_DIR/doc/qtkamal.pdf" ]]; then
    install -m 0644 "$ROOT_DIR/doc/qtkamal.pdf" "$STAGE_DIR/usr/share/doc/qtkamal/qtkamal.pdf"
fi

cat > "$STAGE_DIR/usr/share/applications/qtkamal.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=QtKamal
GenericName=Radiodeterminação
Comment=Ferramenta auxiliar para radiodeterminação com suporte a KML/KMZ
Exec=qtkamal %F
Icon=qtkamal
Terminal=false
Categories=Science;Geography;
MimeType=application/vnd.google-earth.kml+xml;application/vnd.google-earth.kmz;
Keywords=kml;kmz;radio;goniometria;coordenadas;
EOF
chmod 0644 "$STAGE_DIR/usr/share/applications/qtkamal.desktop"

echo "==> Resolvendo dependências de bibliotecas compartilhadas..."
DEPENDS=""
if command -v dpkg-shlibdeps >/dev/null 2>&1; then
    SHLIB_DIR="${WORK_DIR}/shlibdeps"
    mkdir -p "$SHLIB_DIR/debian"
    cat > "$SHLIB_DIR/debian/control" <<EOF
Source: qtkamal
Section: science
Priority: optional
Maintainer: Cleyton Ricardo Agapito <cragapito@gmail.com>

Package: qtkamal
Architecture: ${ARCH}
Description: Ferramenta auxiliar para radiodeterminacao
EOF
    DEPENDS="$(
        cd "$SHLIB_DIR"
        dpkg-shlibdeps -O "$STAGE_DIR/usr/bin/qtkamal" 2>/dev/null \
            | sed -n 's/^shlibs:Depends=//p' || true
    )"
fi

if [[ -z "$DEPENDS" ]]; then
    echo "Aviso: não foi possível detectar dependências automaticamente via dpkg-shlibdeps; usando fallback." >&2
    DEPENDS="libqt5widgets5 (>= 5.9) | libqt5widgets5t64, libqt5gui5 (>= 5.9) | libqt5gui5t64, libqt5network5 (>= 5.9) | libqt5network5t64, libqt5xml5 (>= 5.9) | libqt5xml5t64, libqt5core5a (>= 5.9) | libqt5core5t64, libgsl27, libquazip5-1 | libquazip5-1t64"
fi

INSTALLED_SIZE="$(du -sk "$STAGE_DIR/usr" | cut -f1)"

cat > "$STAGE_DIR/DEBIAN/control" <<EOF
Package: qtkamal
Version: ${DEB_VERSION}
Section: science
Priority: optional
Architecture: ${ARCH}
Maintainer: Cleyton Ricardo Agapito <cragapito@gmail.com>
Installed-Size: ${INSTALLED_SIZE}
Depends: ${DEPENDS}
Homepage: https://github.com/cragapito/qtkamal
Description: Ferramenta auxiliar para radiodeterminação
 O QtKamal auxilia na localização de fontes emissoras de radiofrequência,
 manipulando pontos, feixes e áreas geográficas em arquivos KML e KMZ.
EOF

echo "==> Gerando pacote ${DEB_PATH}..."
dpkg-deb --build --root-owner-group "$STAGE_DIR" "$DEB_PATH"

if command -v sha256sum >/dev/null 2>&1; then
    (cd "$OUT_DIR" && sha256sum "$(basename "$DEB_PATH")" > "$CHECKSUM_PATH")
    echo "Checksum salvo em: ${CHECKSUM_PATH}"
fi

SIZE="$(du -h "$DEB_PATH" | cut -f1)"
echo "Concluído: ${DEB_PATH} (${SIZE})"
echo "Para inspecionar: dpkg-deb --info \"${DEB_PATH}\" && dpkg-deb --contents \"${DEB_PATH}\""
echo "Para instalar:    sudo apt install \"${DEB_PATH}\""
