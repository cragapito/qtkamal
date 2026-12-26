#!/usr/bin/env bash
set -euo pipefail

# Executa todos os testes unitários em unit_tests/ usando QTest (modo offscreen)
# Uso:
#   ./unit_tests/run_tests.sh             # build + run
#   ./unit_tests/run_tests.sh --coverage  # build com gcov + run + resumo de cobertura

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"
COVERAGE=0

if [[ "${1:-}" == "--coverage" ]]; then
    COVERAGE=1
    BUILD_DIR="${SCRIPT_DIR}/build-coverage"
fi

mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

QMAKE_ARGS=("${SCRIPT_DIR}/unit_tests.pro")
if [[ ${COVERAGE} -eq 1 ]]; then
    QMAKE_ARGS+=("CONFIG+=coverage")
fi

echo "==> Gerando Makefiles com qmake..."
qmake "${QMAKE_ARGS[@]}"

echo "==> Compilando testes..."
make -j"$(nproc)"

echo "==> Executando testes (QT_QPA_PLATFORM=offscreen)..."
export QT_QPA_PLATFORM=offscreen

FAILED=0
SUITES=(
    tst_base
    tst_geo
    tst_linearsolver
    tst_config
    tst_stylefold
    tst_qxmlputget
    tst_qtitems
    tst_gbcoordinates
    tst_kml
    tst_kamaltree
    tst_qtkamal
)

for suite in "${SUITES[@]}"; do
    BIN="${BUILD_DIR}/${suite}/${suite}"
    if [[ -x "${BIN}" ]]; then
        echo ""
        echo "------------------------------------------------------------"
        echo " Executando: ${suite}"
        echo "------------------------------------------------------------"
        if ! "${BIN}"; then
            FAILED=$((FAILED + 1))
        fi
    else
        echo "AVISO: binário não encontrado: ${BIN}"
        FAILED=$((FAILED + 1))
    fi
done

if [[ ${COVERAGE} -eq 1 ]]; then
    echo ""
    echo "==> Gerando relatório rápido de cobertura (gcov)..."
    mkdir -p "${BUILD_DIR}/gcov_report"
    cd "${BUILD_DIR}/gcov_report"
    find "${BUILD_DIR}" -name "*.gcda" -exec dirname {} \; | sort -u | while read -r objdir; do
        gcov -b -o "${objdir}" "${objdir}"/*.gcda >/dev/null 2>&1 || true
    done
    echo "Arquivos .gcov gerados em: ${BUILD_DIR}/gcov_report"
    echo "Principais alvos:"
    ls -1 "${BUILD_DIR}/gcov_report" | grep -E "kamaltree|kml|stylefold|config|qt(point|beam|circle)item|Coordinate|Beam|Point|Straight|LinearSolver|gbcoordinates|qtkamal" || true
fi

echo ""
if [[ ${FAILED} -eq 0 ]]; then
    echo "==> Todos os ${#SUITES[@]} conjuntos de testes finalizaram sem falhas inesperadas."
else
    echo "==> ${FAILED} conjunto(s) de testes reportaram falha(s)."
    exit 1
fi
