# Relatório Consolidado — Análise de Defeitos e Suíte de Testes Unitários (`QtKamal`)

Este documento consolida a análise estática e dinâmica do projeto **QtKamal** (sem alterar nenhum arquivo original) e descreve como compilar, executar, interpretar e expandir a suíte de testes criada em `unit_tests/` com **QTest (`Qt5Test`)**.

---

## 1. Como executar os testes

### Pré-requisitos (Linux / Ubuntu)
- Qt 5 (`qmake`, `Qt5Core`, `Qt5Gui`, `Qt5Widgets`, `Qt5Network`, `Qt5Xml`, `Qt5Test`, plugin `offscreen`)
- `g++` (C++11) e `make`
- `libgsl` / `libgslcblas`
- `libquazip5` *(opcional — detectado automaticamente em `unit_tests/common.pri` para habilitar testes KMZ)*
- `gcov` *(opcional — para relatório de cobertura)*

### Executar todas as 11 suítes

```bash
./unit_tests/run_tests.sh
```

### Executar com cobertura de código (`gcov`)

```bash
./unit_tests/run_tests.sh --coverage
```

- Os builds ficam isolados em `unit_tests/build/` (padrão) ou `unit_tests/build-coverage/` (com `--coverage`).
- Os arquivos `.gcov` ficam em `unit_tests/build-coverage/gcov_report/`.
- O script exporta `QT_QPA_PLATFORM=offscreen` automaticamente (não exige servidor X11).
- Cada suíte usa `QTemporaryDir` + `QDir::setCurrent(...)`, evitando criar `qtkamal.ini` ou alterar arquivos `.kml`/`.kmz` no repositório.

### Executar apenas uma suíte específica (exemplo: `tst_kml` ou `tst_kamaltree`)

```bash
mkdir -p unit_tests/build-single && cd unit_tests/build-single
qmake ../unit_tests.pro
make -j"$(nproc)" sub-tst_kml sub-tst_kamaltree
QT_QPA_PLATFORM=offscreen ./tst_kml/tst_kml
QT_QPA_PLATFORM=offscreen ./tst_kamaltree/tst_kamaltree
```

### Executar um único método de teste ou saída detalhada

```bash
QT_QPA_PLATFORM=offscreen ./unit_tests/build/tst_kml/tst_kml readfile_minimalSample_parsesSinglePoint
QT_QPA_PLATFORM=offscreen ./unit_tests/build/tst_kamaltree/tst_kamaltree -v2
```

### Como interpretar os status do `QTest`
- **`PASS`**: comportamento esperado confirmado.
- **`XFAIL`** (`QEXPECT_FAIL`): defeito **real** reproduzido com sucesso. Quando o defeito for corrigido no código original, o `QTest` passará a exibir **`XPASS`** avisando que o teste já pode ser promovido para `PASS` normal.
- **`SKIP`** (`QSKIP`): teste isolado propositalmente porque o defeito atual causa **segmentation fault** ou **loop infinito** e abortaria o restante da suíte.
- **`FAIL!`**: regressão nova ou falha inesperada.

---

## 2. Visão geral da suíte e cobertura medida (`gcov`)

Resultado da última execução completa com `--coverage`: **11 suítes, 0 falhas inesperadas (exit code `0`)**.

| Suíte | Arquivo | Resultado | Cobertura (`gcov`) dos alvos |
|---|---|---|---|
| `tst_base` | `unit_tests/tst_base/tst_base.cpp` | 18 passed | `Point.cpp` **100,00%** (10), `Straight.cpp` **76,92%** (26) |
| `tst_geo` | `unit_tests/tst_geo/tst_geo.cpp` | 25 passed | `Coordinate.cpp` **100,00%** (45), `Beam.cpp` **100,00%** (39) |
| `tst_linearsolver` | `unit_tests/tst_linearsolver/tst_linearsolver.cpp` | 9 passed, 1 skipped | `LinearSolver.cpp` **96,61%** (59) |
| `tst_config` | `unit_tests/tst_config/tst_config.cpp` | 6 passed | `config.cpp` **100,00%** (39) |
| `tst_stylefold` | `unit_tests/tst_stylefold/tst_stylefold.cpp` | 11 passed | `stylefold.cpp` **100,00%** (66) |
| `tst_qxmlputget` | `unit_tests/tst_qxmlputget/tst_qxmlputget.cpp` | 9 passed | `qxmlputget.cpp` **37,87%** (903) |
| `tst_qtitems` | `unit_tests/tst_qtitems/tst_qtitems.cpp` | 13 passed, 1 skipped | `qtcircleitem.cpp` **90,74%** (54), `qtbeamitem.cpp` **76,19%** (21), `qtpointitem.cpp` **76,19%** (21) |
| `tst_gbcoordinates` | `unit_tests/tst_gbcoordinates/tst_gbcoordinates.cpp` | 8 passed | `gbcoordinates.cpp` **71,57%** (102), `aboutdialog.cpp` **83,33%** (12), `pointdialog.cpp` **67,65%** (34), `beamdialog.cpp` **62,50%** (40), `circledialog.cpp` **59,26%** (54), `configdialog.cpp` **47,37%** (38) |
| **`tst_kml`** | `unit_tests/tst_kml/tst_kml.cpp` | **36 passed** | **`kml.cpp` 89,77%** (479), `stylefold.cpp` **80,30%** (66), `networkicon.cpp` **70,00%** (20) |
| **`tst_kamaltree`** | `unit_tests/tst_kamaltree/tst_kamaltree.cpp` | **17 passed, 1 skipped** | **`kamaltree.cpp` 63,35%** (251) |
| `tst_qtkamal` | `unit_tests/tst_qtkamal/tst_qtkamal.cpp` | 11 passed | `qtkamal.cpp` **49,77%** (213) |

> **Nota sobre `kamaltree.cpp` (63,35%):** grande parte das linhas não executadas é código atualmente **inalcançável** por causa do filtro `dynamic_cast<qtbeamitem*>(item) == nullptr` em `kamalTree::dropEvent()`, que bloqueia a conversão de `qtpointitem` e `qtcircleitem`.

> **Nota sobre `QTest`:** os casos `XFAIL` entram na contagem de `passed` do `QTest` porque confirmaram o comportamento defeituoso documentado.

### Arquivos de apoio e fixtures em `unit_tests/`
- `unit_tests/unit_tests.pro` — projeto `subdirs` ordenado com as 11 suítes.
- `unit_tests/common.pri` — configuração compartilhada (`INCLUDEPATH`, GSL, detecção automática de QuaZip, `--coverage`).
- `unit_tests/run_tests.sh` — script de build, execução offscreen e coleta opcional de `gcov`.
- `unit_tests/README.md` — guia rápido de uso.
- `unit_tests/testdata/sample_valid.kml` — KML completo (estilos, `StyleMap`, pasta, pontos, feixes MAN/ERM, área circular).
- `unit_tests/testdata/sample_single_point_styled.kml` — KML mínimo com `<styleUrl>` (contorna o bug de `parsePlaceMark` para testar outros fluxos).
- `unit_tests/testdata/sample_minimal.kml` — KML válido **sem** `<styleUrl>` (reproduz o bug crítico de `parsePlaceMark`).
- `unit_tests/testdata/sample_nested_folders.kml` — pastas aninhadas com ponto e setor circular.
- `unit_tests/testdata/sample_corrupted.kml` — XML malformado para teste de erro.
- `unit_tests/testdata/template_real_data.kml` — template pronto para dados reais do usuário.

---

## 3. Catálogo completo de defeitos encontrados

Legenda de severidade: **Crítico** (perda de dados, crash/UB ou funcionalidade quebrada), **Alto** (cálculo/persistência incorreta), **Médio** (vazamento de memória, UX ou compatibilidade), **Baixo** (detalhe/estilo/manutenibilidade).

### 3.1. `kamaltree.h` / `kamaltree.cpp` (foco especial)

| Severidade | Local | Defeito e impacto | Status na suíte | Correção sugerida |
|---|---|---|---|---|
| **Crítico** | `kamaltree.cpp:85-88` | `if (dynamic_cast<qtbeamitem*>(item) == nullptr) continue;` impede arrastar/copiar `qtpointitem` e `qtcircleitem`. Torna os blocos das linhas 102-145 e 164-171 código morto. | `XFAIL` (`dropPoint_copyToArea_blockedByDynamicCast_bug`, `dropCircle_copyToPoints_blockedByDynamicCast_bug`) | Remover o filtro exclusivo para `qtbeamitem*` e checar os 3 tipos suportados (ou rejeitar explicitamente apenas tipos desconhecidos). |
| **Crítico** | `kamaltree.cpp:184-194` | `clearOldHandler()` usa dois `QTreeWidgetItemIterator` aninhados e faz `delete *child;` durante a iteração → invalida iteradores (**Use-After-Free / Segfault**). Também começa `child` em `it` (não nos filhos), virando O(N²). | `QSKIP` (`clearOldHandler_withDisabledItems_segfaultNote`) | Coletar os itens desabilitados em uma `QList<QTreeWidgetItem*>` primeiro e só depois removê-los/deletá-los (sem deletar filhos duas vezes). |
| **Crítico** | `kamaltree.cpp:90-91` | `QTreeWidget::dropEvent(event)` é chamado **dentro** do loop `for` em `Qt::MoveAction`, mutando a árvore/seleção e `item->parent()` antes de `toPoint`/`toBeam`/`toCircle` e `removeChild(item)`. | Revisão estática | Capturar o grupo de destino antes do loop, criar os novos itens e remover os antigos após processar toda a seleção (sem chamar `QTreeWidget::dropEvent` dentro do loop). |
| **Crítico** | `kamaltree.cpp:382-385` | `~kamalTree()` chama `map->~kml()` explicitamente em vez de `delete map;`. Vaza a memória do objeto `kml`, causa crash se `map` não for inicializado e gera dupla destruição se o chamador der `delete map`. | Revisão estática (contornado no fixture) | Inicializar `map = nullptr; sty = nullptr;` no construtor e usar `delete map; map = nullptr;` (ou gerenciar propriedade fora da árvore). |
| **Alto** | `kamaltree.cpp:54-59` | `removeChild(child)` chama `takeTopLevelItem(indexOfTopLevelItem(child))`. Itens filhos não são top-level (`-1`), e não há checagem de `child == nullptr` ou `map == nullptr`. | Revisão estática | Validar ponteiros nulos, remover via `parent->takeChild(parent->indexOfChild(child))` (ou `takeTopLevelItem` se não tiver pai), chamar `map->remove(child)` e `delete child`. |
| **Médio** | `kamaltree.cpp:74-78` | Se `!itemAt(event->pos())`, retorna sem chamar `QApplication::restoreOverrideCursor()`, deixando o cursor de espera (`WaitCursor`) preso na aplicação. | `XFAIL` (`dropOnEmptySpace_ignoresEventAndLeaksCursor_bug`) | Restaurar o cursor antes de qualquer retorno antecipado (ou usar guard RAII). |
| **Médio** | `kamaltree.cpp:234, 338, 362` | `config *cnf = new config();` é alocado no heap em `toBeam` e nas duas `toCircle` e nunca é deletado (memory leak). | Revisão estática | Usar variável automática (`config cnf;`) na stack. |
| **Médio** | `kamaltree.cpp:65-72` | Iterar por `idxSelectedItems.count()` acessando `itens.at(i)` pode causar acesso fora do limite se as listas divergirem. | Revisão estática | Iterar diretamente com `for (QTreeWidgetItem *item : itens)`. |
| **Baixo** | `kamaltree.cpp:93-172` | Comparações usam strings literais em português (`"Pontos"`, `"Feixes Manuais"`, `"Feixes de Estação"`, `"Área"`), mas o construtor usa `tr(...)`. Se traduzido, o drag-and-drop falha silenciosamente. | Revisão estática | Comparar ponteiros (`targetGroup == groupPoints`, etc.) em vez de texto. |
| **Baixo** | `kamaltree.h:36` | Erro de digitação no nome do membro `groupBeans` (em vez de `groupBeams`). | Observação | Renomear apenas se for atualizar todas as referências. |

### 3.2. `utils/kml.h` / `utils/kml.cpp` (foco especial)

| Severidade | Local | Defeito e impacto | Status na suíte | Correção sugerida |
|---|---|---|---|---|
| **Crítico** | `utils/kml.cpp:146-154` | **Descoberto ao rodar os testes:** `xmlGet.findNextAndDescend("styleUrl")` retorna `false` (sem descer) quando não há `<styleUrl>` ou quando ele vem antes de `<name>`, mas `xmlGet.rise()` na linha 154 executa **incondicionalmente** e sobe para fora de `<Placemark>`. Resultado: pontos, feixes e áreas sem `<styleUrl>` (ou fora de ordem) são **completamente ignorados**. | `XFAIL` (`readfile_minimalSample_parsesSinglePoint`, `readfile_styleUrlBeforeName_bug`) | Só chamar `xmlGet.rise()` se `findNextAndDescend("styleUrl")` retornar `true`; buscar `styleUrl` de forma independente de `<name>` (com `findReset()`). |
| **Alto** | `utils/kml.cpp:181-247` | Os loops `while (xmlGet.findNext("MultiGeometry"))` e `while (xmlGet.findNext("Polygon"))` não fazem `xmlGet.rise()` ao final, perdendo geometrias subsequentes no mesmo `<Placemark>`. | `XFAIL` (`readfile_multipleGeometriesInSamePlacemark_bug`) | Garantir `xmlGet.rise()` balanceado para cada `descend()`/`findAndDescend()` bem-sucedido. |
| **Alto** | `utils/kml.cpp:236` | `Polygon` faz `center.split(", ")` exigindo espaço após a vírgula, enquanto `Point` e `LineString` usam `split(",")`. | `XFAIL` (`readfile_polygonCenterWithoutSpace_bug`) | Usar `split(",")` e aplicar `trimmed()` em cada parte. |
| **Alto** | `utils/kml.cpp:328-330` | `newFile()` chama `addStylesToFile()` **antes** de `*doc = xmlPut.document();`. Como `*doc` ainda é o documento anterior/vazio, os estilos adicionados são descartados. | Testado em `tst_kml` | Atribuir `*doc = xmlPut.document();` antes de chamar `addStylesToFile()`. |
| **Alto** | `utils/kml.cpp:348-350` | `addStylesToFile()` retorna imediatamente ao encontrar o **primeiro** estilo interno (ex.: `sn_place`), deixando de adicionar `sn_man`, `sn_erm`, `sn_cir` e `sn_location`. | `XFAIL` (`addStylesToFile_earlyReturnOnFirstInternalStyle_bug`) | Coletar os IDs já presentes em um `QSet<QString>` e adicionar apenas os que faltam. |
| **Alto** | `utils/kml.cpp:624-644` | `update(QString style, QString modelStyle)` cria `ecolor`, `ewidth` e `pcolor` mas **nunca chama `appendChild`** em `lineStyle`/`polyStyle`. Além disso, a linha 642 usa `mappedLineColor[modelStyle]` em vez de `mappedPolyColor[modelStyle]`. | `XFAIL` (`update_style_createsOrUpdatesLineStyle_bug`) | Anexar `ecolor`/`ewidth` a `lineStyle`, `pcolor` a `polyStyle` e corrigir para `mappedPolyColor`. |
| **Alto** | `utils/kml.cpp:653-656` | `kmz2kmltmp()` faz `filename.replace("kmz", "kml")` (todas as ocorrências, case-sensitive) e tenta abrir `<nome>.kml`, falhando para `doc.kml` (padrão do Google Earth) e para caminhos contendo `"kmz"`. | `XFAIL` (`kmz_docKmlStandardName_bug`, `kmz_pathContainingKmzSubstring_bug`) | Extrair o ZIP, localizar `doc.kml` (ou o primeiro `.kml` extraído) e não usar `replace("kmz", "kml")` no caminho completo. |
| **Alto** | `utils/kml.cpp:295-302` | `save()` chama `QApplication::quit()` diretamente em caso de erro de gravação (e retorna `true` depois). | Revisão estática | Retornar `false` em erro e deixar a camada de UI decidir como reagir. |
| **Médio** | `utils/kml.cpp:121` | `readfile()` chama `this->save()` ao final da leitura, **sobrescrevendo o arquivo original imediatamente**. | Documentado nos templates | Evitar gravar no disco durante a leitura; salvar somente após edição explícita. |
| **Médio** | `utils/kml.cpp:277-279` | `save()` valida `filename.right(4).chopped(1).toUpper() != ".KM"`, aceitando extensões inválidas como `.kmx`. Além disso, `filename = "Sem nome";` (L274) é inalcançável. | `XFAIL` (`save_extensionCheckTooPermissive_bug`) | Validar explicitamente extensão `.kml` ou `.kmz` (case-insensitive) via `QFileInfo::suffix()`. |
| **Médio** | `utils/kml.cpp:506` | `update(qtpointitem*)` escreve `<styleUrl>#</styleUrl>` quando `item->style` está vazio. | `XFAIL` (`update_point_emptyStyle_bug`) | Usar fallback `"sn_place"` quando `item->style.isEmpty()`. |
| **Médio** | `utils/kml.cpp:552-555` | `update(qtcircleitem*)` não atualiza `<styleUrl>` a partir de `item->style`. | `XFAIL` (`update_circle_doesNotUpdateStyleUrl_bug`) | Atualizar `<styleUrl>` assim como em `qtpointitem` e `qtbeamitem`. |
| **Médio** | `utils/kml.cpp:43-47` | `readfile()` trata qualquer arquivo terminado em `'z'`/`'Z'` como KMZ (`name.right(1).toLower() == 'z'`). | Nota em `tst_kml` | Checar `QFileInfo(name).suffix().toLower() == "kmz"`. |
| **Médio** | `utils/kml.cpp:32` | `readfile()` (sem argumentos) ignora o retorno de `this->readfile(filename)` e sempre retorna `true` se o nome não for vazio. | Revisão estática | Retornar `bool ok = this->readfile(filename); ... return ok;`. |
| **Médio** | `utils/kml.cpp:83-107` | Loops de `<Style>` e `<StyleMap>` fazem `rise()` sem checar se os `findAndDescend` tiveram sucesso; `StyleMap` lê apenas o primeiro `<Pair>`. | Revisão estática | Checar retornos e verificar `<key>normal</key>` em `StyleMap`. |
| **Médio** | `utils/kml.cpp:588` | `if (sty->mappedStyle[style].contains(style))` insere chave vazia no `QMap` quando ausente e testa a condição errada. | Revisão estática | Usar `if (sty->mappedStyle.contains(style))`. |
| **Médio** | `utils/kml.cpp:620-621, 636` | `removeChild(firstChild())` chamado sem verificar se existem filhos; `dirtmp` é reutilizado entre KMZs sem limpar arquivos antigos. | Revisão estática | Remover filhos em `while (hasChildNodes())` e usar um novo `QTemporaryDir` por arquivo KMZ. |
| **Médio** | `utils/kml.cpp:704-707` | `~kml()` não executa `delete doc;`. | Revisão estática | Adicionar `delete doc;` (ou armazenar `QDomDocument doc;` por valor). |
| **Baixo** | `utils/kml.cpp:17, 47, 289, 304, 323` | Uso de `zfilename = nullptr` e `zfilename == NULL` em `QString` (incompatível com Qt 6). | Revisão estática | Usar `zfilename.clear()` e `zfilename.isEmpty()`. |

### 3.3. Demais módulos do projeto

| Severidade | Arquivo e linha | Defeito e impacto | Status na suíte |
|---|---|---|---|
| **Alto** | `src/base/Point.cpp:15` | `Point::operator-` usa `fabs(b.x) - fabs(this->x)` em vez de `b.x - this->x`. Distância entre `(-1, 0)` e `(1, 0)` retorna `0` em vez de `2`. | `XFAIL` (`tst_base`) |
| **Alto** | `src/base/Straight.cpp:32` | Divisão por zero quando `A.x == B.x` (reta vertical) e `0.0/0.0 = NaN` quando `A == B`. | `XFAIL` (`tst_base`) |
| **Alto** | `src/Geo/Coordinate.cpp:22-28` | `setGMS()` usa `> 0` em vez de `>= 0` (ou flag de sinal): `0° 30' 0"` retorna `-0.5°` em vez de `+0.5°`. | `XFAIL` (`tst_geo`, `tst_gbcoordinates`) |
| **Crítico** | `src/Calc/LinearSolver.cpp:7-8, 77-82` | Se `v.size() < 2`, `sto`, `m`, `b`, `m_res`, `res` ficam não inicializados (UB/crash em `solve()` e no destrutor). Se `solve()` não for chamado, `m_res` não é inicializado antes de `gsl_vector_free(m_res)`. | `QSKIP` (`tst_linearsolver`) |
| **Médio** | `src/Calc/LinearSolver.cpp:34, 81` | `gsl_linalg_QR_decomp` muta `m` in-place (corrompe `getIncognitas()` após `solve()` e um segundo `solve()`); `// delete res;` comentado (leak). | Revisão estática |
| **Baixo** | `src/Geo/Coordinate.h:39`, `src/Calc/LinearSolver.h:26, 31` | `Coordinate::dist()`, `LinearSolver::add()` e `LinearSolver::operator<<` estão declarados nos headers mas **não implementados**. | Revisão estática |
| **Médio** | `src/Geo/Beam.cpp:25` | `Beam::proj()` aloca `scope = new Coordinate()` sem liberar o anterior; `daz` não é inicializado no construtor; `CirBeam` lê `daz` não inicializado. | Revisão estática |
| **Crítico** | `utils/qtcircleitem.cpp:39, 53` | `calc()` divide por zero quando `points == 0` (risco de loop infinito / `NaN`). Também faz `b->source = center;` vazando o `Coordinate` alocado por `new Beam()`. | `QSKIP` (`tst_qtitems`) |
| **Médio** | `utils/config.cpp:56-60` | `reset()` apaga `qtkamal.ini` mas não redefine os campos em memória do objeto atual. | `XFAIL` (`tst_config`) |
| **Médio** | `utils/stylefold.cpp:34, 80, 86` | `mappedLineWidth["sn_cir"]` usa vírgula `"1,4"` em vez de ponto `"1.4"` (inválido no schema KML); condição duplicada `if (style == "sn_man")` em `isInternalStyle()`. | `XFAIL` (`tst_stylefold`) |
| **Médio** | `utils/networkicon.cpp:31` | `finishedSlot()` chama `this->~NetworkIcon()` explicitamente em vez de `deleteLater()`, vazando `NetworkIcon`, `nam` e `reply`. | Revisão estática |
| **Médio** | `dialogs/widgets/gbcoordinates.ui` | Campo `longr` tem `inputMask="99"` e `maxLength=2`, impedindo digitar longitudes ≥ 100° (ex.: `-122°`); `dlat`/`dlon` têm `maxLength=10`. | `XFAIL` (`tst_gbcoordinates`) |
| **Alto** | `qtkamal.cpp:291, 309` | Cast inválido `(Coordinate *)c` de `Point*` para `Coordinate*` (UB/over-read); `on_actionTrTarget_triggered()` chama `b->bm->proj(a)` em vez de `b->alcance`; `args()` (L265) ignora `.kmz`; `~qtkamal()` vaza `cnf`, `sty`, `vbeans`. | Revisão estática |

---

## 4. Como usar os templates com dados reais

> [!WARNING]
> **`kml::readfile()` chama `save()` e sobrescreve o arquivo aberto.** Sempre faça testes usando uma **cópia** dos seus arquivos `.kml`/`.kmz` reais (o helper `copyFixture()` já faz isso automaticamente em `QTemporaryDir`).

Locais prontos com marcadores `TODO_...`:
- `unit_tests/testdata/template_real_data.kml` — arquivo KML base (lembrete: KML usa ordem **`longitude,latitude[,altitude]`**, enquanto internamente no QtKamal `Coordinate::x` é **latitude** e `Coordinate::y` é **longitude**).
- `TestBase::template_realData()` em `unit_tests/tst_base/tst_base.cpp`
- `TestGeo::template_realCoordinatesAndBearings()` em `unit_tests/tst_geo/tst_geo.cpp`
- `TestLinearSolver::template_realTriangulation()` em `unit_tests/tst_linearsolver/tst_linearsolver.cpp`
- `TestQtItems::template_realCircleData()` em `unit_tests/tst_qtitems/tst_qtitems.cpp`
- `TestKml::template_readRealKmlFile()` e `template_createMissionAndSaveKml()` em `unit_tests/tst_kml/tst_kml.cpp`
- `TestKamalTree::template_beamConversionsWorkflow()` em `unit_tests/tst_kamaltree/tst_kamaltree.cpp`

---

## 5. Ordem recomendada para correção

```mermaid
flowchart LR
    A["1. Crashes e perda de dados\n(parsePlaceMark, clearOldHandler, LinearSolver, qtcircleitem::calc)"] --> B["2. Fluxos quebrados\n(kamalTree::dropEvent, kmz2kmltmp, addStylesToFile, update style)"]
    B --> C["3. Precisão numérica e UI\n(Point::operator-, Straight::define, Coordinate::setGMS, gbcoordinates.ui)"]
    C --> D["4. Higiene e memória\n(~kamalTree, ~kml, NetworkIcon, config, removeChild, QString/Qt6)"]
```

Ao corrigir cada item acima, basta rodar `./unit_tests/run_tests.sh`: os respectivos `XFAIL` aparecerão como **`XPASS`**, confirmando a correção com segurança.
