# Testes Unitários do QtKamal (`unit_tests`)

Suíte de testes criada com **Qt Test (`QTest`)** sem alterar nenhum arquivo do projeto original.

## Como executar

```bash
chmod +x unit_tests/run_tests.sh
./unit_tests/run_tests.sh
```

Com relatório de cobertura (`gcov`):

```bash
./unit_tests/run_tests.sh --coverage
```

Os binários e arquivos temporários ficam isolados em `unit_tests/build/` (ou `unit_tests/build-coverage/`). Os testes usam `QT_QPA_PLATFORM=offscreen` e diretórios temporários (`QTemporaryDir`) para não sujar o repositório com `qtkamal.ini` ou arquivos `.kml`/`.kmz`.

## Estrutura dos testes

| Suíte | Alvo principal | O que testa |
|---|---|---|
| `tst_base` | `src/base/Point`, `Straight` | Construtores, distância euclidiana (incluindo defeito `fabs`), retas por ponto+ângulo e por 2 pontos, reta vertical, pontos idênticos (`NaN`), `operator<<` e template |
| `tst_geo` | `src/Geo/Coordinate`, `Beam`, `ErmBeam`, `ManBeam`, `CirBeam` | Conversão GMS↔decimal (incluindo defeito para `0°`), Haversine, projeção cardinal e ida-e-volta de azimute, subclasses e template |
| `tst_linearsolver` | `src/Calc/LinearSolver` | Sistemas 2×2 ortogonal/diagonal, sobredeterminados (com e sem ruído), interseção de feixes reais, getters formatados e template |
| `tst_config` | `utils/config` | Valores padrão, `save()` + recarga, `reset()` em disco e defeito de atributos em memória |
| `tst_stylefold` | `utils/stylefold` | Estilos internos, `isInternalStyle`, cores/larguras (defeito `'1,4'`), `setIconStyle`, `addStyle`, `addMappedStyle`, `solvePendingIcons` |
| `tst_qxmlputget` | `utils/qxmlputget` | Primitivos, atributos, vetores, `descend`/`rise`/`restricted`, round-trip `save`/`load`, erros e `findNext` |
| `tst_qtitems` | `utils/qtpointitem`, `qtbeamitem`, `qtcircleitem` | Flags, sincronização de `setText`, `calc()` para círculo completo e setor, template |
| `tst_gbcoordinates` | `dialogs/widgets/gbcoordinates` e diálogos | Conversão S/W e N/E, sinal `editDone`, limite de máscara em longitudes >= 100°, propagação de `0°`, construção de todos os diálogos |
| **`tst_kml`** | **`utils/kml`** | **`newFile`, `addStylesToFile`, `readfile` (KML válido, mínimo, pastas aninhadas, corrompido, inexistente, segundo arquivo sobre primeiro), `Style`/`StyleMap`, `update` (ponto, feixe MAN/ERM, círculo, setor, estilo), `save`, `remove`, KMZ (`QUAZIP`), defeitos conhecidos e templates** |
| **`tst_kamaltree`** | **`kamaltree`** | **Grupos/ícones/flags, `SetStyleFold`, `toCircle` (público), `dropEvent` (`CopyAction` para pontos, feixes manuais, feixes ERM, área, sobre item filho), defeitos conhecidos (`dynamic_cast` bloqueando pontos/áreas, `WaitCursor` vazado, `clearOldHandler` segfault), `removeChild` e template** |
| `tst_qtkamal` | `qtkamal` | Inicialização, `args`, `dragEnterEvent`, `dropEvent`, `checkTargetFunction`, `actionToCircle`, `actionTrTarget` |

## Templates para dados reais

- `unit_tests/testdata/template_real_data.kml`: arquivo KML pronto com marcadores `TODO_...` (lembrete: KML usa `longitude,latitude`).
- Cada suíte principal possui métodos `template_*` onde você pode substituir coordenadas, azimutes, alcances e caminhos reais.
- **Atenção:** `kml::readfile()` chama `save()` e **sobrescreve** o arquivo aberto. Sempre teste com **cópia** dos seus arquivos reais!

## `QEXPECT_FAIL` e `QSKIP`

- Defeitos reais que não derrubam o processo estão marcados com **`QEXPECT_FAIL`**: o `QTest` registra `XFAIL` (confirmando que o defeito existe hoje) e avisará `XPASS` quando for corrigido.
- Defeitos que causam **crash/segfault ou loop infinito** (ex.: `kamalTree::clearOldHandler()` com itens desabilitados, `LinearSolver` com `< 2` retas, `qtcircleitem::calc()` com `points == 0`) estão isolados com **`QSKIP`** e comentário explicativo para não abortar o restante da suíte.
