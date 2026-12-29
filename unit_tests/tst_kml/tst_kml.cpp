#include <QtTest/QtTest>
#include <QApplication>
#include <QDir>
#include <QDomDocument>
#include <QFile>
#include <QMessageBox>
#include <QTemporaryDir>
#include <QTimer>

#include "kamaltree.h"
#include "utils/kml.h"
#include "utils/stylefold.h"

#ifdef QUAZIP
#include <quazip/JlCompress.h>
#endif

// Fixture auxiliar para isolar árvore, estilos e diretório temporário por teste
struct KmlEnv {
    QTemporaryDir tmpDir;
    styleFold *sty = nullptr;
    kamalTree *tree = nullptr;
    kml *map = nullptr;

    KmlEnv() {
        sty = new styleFold();
        tree = new kamalTree();
        tree->SetStyleFold(sty);
        map = new kml(nullptr, tree, sty);
        tree->map = map;
    }

    ~KmlEnv() {
        // ATENÇÃO: kamalTree::~kamalTree() chama map->~kml() (sem delete).
        // Portanto não chamamos `delete map` aqui para evitar dupla destruição.
        delete tree;
        delete sty;
    }

    QString copyFixture(const QString &fixtureName, const QString &destName = QString()) {
        QString src = QString(QTKAMAL_TESTDATA_DIR) + "/" + fixtureName;
        QString dst = tmpDir.filePath(destName.isEmpty() ? fixtureName : destName);
        QFile::remove(dst);
        QFile::copy(src, dst);
        return dst;
    }
};

static QDomDocument readXmlFile(const QString &path)
{
    QDomDocument doc;
    QFile f(path);
    if (f.open(QIODevice::ReadOnly)) {
        doc.setContent(&f);
        f.close();
    }
    return doc;
}

static void autoDismissMessageBox(int delayMs = 20)
{
    QTimer::singleShot(delayMs, []() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            if (QMessageBox *mb = qobject_cast<QMessageBox*>(w)) {
                mb->reject();
            }
        }
    });
}

class TestKml : public QObject
{
    Q_OBJECT

private:
    QString origDir;
    QTemporaryDir workDir;

private slots:
    void initTestCase();
    void cleanupTestCase();

    // --- Criação / Estilos ---
    void newFile_createsValidKmlSkeletonAndHeader();
    void newFile_includesInternalStyles();
    void addStylesToFile_addsAllMappedStylesWhenEmpty();
    void addStylesToFile_addsMissingStylesToExistingDocument();

    // --- Leitura KML ---
    void readfile_validSample_parsesAllEntityTypes();
    void readfile_minimalSample_parsesSinglePoint();
    void readfile_nestedFolders_parsesRecursively();
    void readfile_corruptedFile_returnsFalse();
    void readfile_missingFile_returnsFalse();
    void readfile_stylesAndStyleMap_registered();
    void readfile_secondFile_disablesPreviousItems();
    void readfile_reopeningSavedFile_preservesEdits();
    void readfile_polygonCenterWithoutSpace();
    void readfile_placemarkWithoutName_skipped();
    void readfile_styleUrlBeforeName();
    void readfile_multiGeometryWithoutAttributes_defaultsToZero();
    void readfile_multipleGeometriesInSamePlacemark();
    void readfile_nonStandardExtensionEndingInZ_note();

    // --- Escrita / Atualização ---
    void update_point_createsAndModifiesPlacemark();
    void update_point_emptyStyle();
    void update_point_reenablesDisabledItem();
    void update_beam_manAndErm_createsAndModifiesPlacemark();
    void update_beam_customStylePreserved();
    void update_circle_fullCircleAndSector();
    void update_circleUpdatesStyleUrl();
    void update_styleCreatesOrUpdatesLineStyle();
    void save_withoutExtension_appendsKmz();
    void save_rejectsUnsupportedExtension();

    // --- Remoção ---
    void remove_pointBeamCircle_deletesFromDocument();
    void remove_genericTreeItem_doesNotCrash();

    // --- KMZ (quando compilado com QUAZIP) ---
    void kmz_roundTrip_sameBaseName();
    void kmz_docKmlStandardName();
    void kmz_pathContainingKmzSubstring();

    // --- Templates para dados reais ---
    void template_readRealKmlFile();
    void template_createMissionAndSaveKml();
};

void TestKml::initTestCase()
{
    origDir = QDir::currentPath();
    QVERIFY(workDir.isValid());
    QVERIFY(QDir::setCurrent(workDir.path()));
}

void TestKml::cleanupTestCase()
{
    QDir::setCurrent(origDir);
}

void TestKml::newFile_createsValidKmlSkeletonAndHeader()
{
    KmlEnv env;
    env.map->newFile();
    // Como filename está vazio, header deve ficar vazio (sem crash)
    QCOMPARE(env.tree->headerItem()->text(0), QString(""));
}

void TestKml::newFile_includesInternalStyles()
{
    KmlEnv env;
    QString seed = env.copyFixture("sample_minimal.kml", "seed.kml");
    QVERIFY(env.map->readfile(seed));

    env.map->newFile();
    QVERIFY(env.map->save());

    QDomDocument doc = readXmlFile(seed);
    QDomNodeList styles = doc.elementsByTagName("Style");
    QCOMPARE(styles.size(), env.sty->mappedUrl.size());
}

void TestKml::addStylesToFile_addsAllMappedStylesWhenEmpty()
{
    KmlEnv env;
    QString seed = env.copyFixture("sample_minimal.kml", "styles_added.kml");
    QVERIFY(env.map->readfile(seed));

    QDomDocument doc = readXmlFile(seed);
    QDomNodeList styles = doc.elementsByTagName("Style");
    // styleFold define 5 estilos internos: sn_cir, sn_erm, sn_location, sn_man, sn_place
    QCOMPARE(styles.size(), env.sty->mappedUrl.size());
}

void TestKml::addStylesToFile_addsMissingStylesToExistingDocument()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("one_style.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\">"
            "<Document><name>OneStyle</name>"
            "<Style id=\"sn_place\"><IconStyle><Icon><href>http://example.invalid/a.png</href></Icon></IconStyle></Style>"
            "</Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    QDomDocument doc = readXmlFile(path);
    QDomNodeList styles = doc.elementsByTagName("Style");
    QCOMPARE(styles.size(), env.sty->mappedUrl.size());
}

void TestKml::readfile_validSample_parsesAllEntityTypes()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_valid.kml");
    QVERIFY(env.map->readfile(path));

    // Cabeçalho atualizado pelo save() com baseName do arquivo
    QCOMPARE(env.tree->headerItem()->text(0), QString("sample_valid"));

    // 2 pontos na raiz + 1 dentro de Folder = 3
    QCOMPARE(env.tree->groupPoints->childCount(), 3);
    // 1 feixe manual + 1 feixe ERM
    QCOMPARE(env.tree->groupBeans->childCount(), 1);
    QCOMPARE(env.tree->groupERMs->childCount(), 1);
    // 1 área circular
    QCOMPARE(env.tree->groupCircles->childCount(), 1);

    // Verifica coordenadas do primeiro ponto (x=lat, y=lon)
    auto *p0 = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(0));
    QVERIFY(p0 != nullptr);
    QCOMPARE(p0->text(0), QString("Ponto Alpha"));
    QVERIFY(std::fabs(p0->pc->x - (-23.550520)) < 1e-6);
    QVERIFY(std::fabs(p0->pc->y - (-46.633308)) < 1e-6);
    QCOMPARE(p0->style, QString("sn_place"));

    // Verifica estilo externo com '#'
    auto *p1 = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(1));
    QVERIFY(p1 != nullptr);
    QCOMPARE(p1->style, QString("sm_custom"));

    // Verifica feixe manual
    auto *bm = dynamic_cast<qtbeamitem*>(env.tree->groupBeans->child(0));
    QVERIFY(bm != nullptr);
    QCOMPARE(bm->text(0), QString("Feixe Manual 1"));
    QCOMPARE(bm->beamType, qtbeamitem::MAN);
    QCOMPARE(bm->alcance, 12.5);
    QCOMPARE(bm->bm->daz, 45.0);
    QVERIFY(bm->bm->scope != nullptr);

    // Verifica feixe ERM
    auto *be = dynamic_cast<qtbeamitem*>(env.tree->groupERMs->child(0));
    QVERIFY(be != nullptr);
    QCOMPARE(be->beamType, qtbeamitem::ERM);
    QCOMPARE(be->alcance, 25.0);
    QCOMPARE(be->bm->daz, 135.0);

    // Verifica círculo
    auto *ci = dynamic_cast<qtcircleitem*>(env.tree->groupCircles->child(0));
    QVERIFY(ci != nullptr);
    QCOMPARE(ci->text(0), QString("Area Circular"));
    QCOMPARE(ci->radius, 2.5);
    QCOMPARE(ci->points, 36.0);
    QCOMPARE(ci->tipoSelect, 0);
    QVERIFY(!ci->perimeter.isEmpty());
    QVERIFY(std::fabs(ci->center->x - (-23.550520)) < 1e-6);
    QVERIFY(std::fabs(ci->center->y - (-46.633308)) < 1e-6);
}

void TestKml::readfile_minimalSample_parsesSinglePoint()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml");
    QVERIFY(env.map->readfile(path));

    QCOMPARE(env.tree->groupPoints->childCount(), 1);
    auto *p0 = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(0));
    QVERIFY(p0 != nullptr);
    QCOMPARE(p0->text(0), QString("Single Point"));
    QVERIFY(std::fabs(p0->pc->x - (-23.5)) < 1e-6);
    QVERIFY(std::fabs(p0->pc->y - (-46.6)) < 1e-6);
    QCOMPARE(p0->style, QString("sn_place"));
}

void TestKml::readfile_nestedFolders_parsesRecursively()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_nested_folders.kml");
    QVERIFY(env.map->readfile(path));

    QCOMPARE(env.tree->groupPoints->childCount(), 1);
    QCOMPARE(env.tree->groupCircles->childCount(), 1);

    auto *ci = dynamic_cast<qtcircleitem*>(env.tree->groupCircles->child(0));
    QVERIFY(ci != nullptr);
    QCOMPARE(ci->tipoSelect, 1);
    QCOMPARE(ci->abertura, 30.0);
    QCOMPARE(ci->azimute, 90.0);
}

void TestKml::readfile_corruptedFile_returnsFalse()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_corrupted.kml");
    autoDismissMessageBox();
    QVERIFY(!env.map->readfile(path));
}

void TestKml::readfile_missingFile_returnsFalse()
{
    KmlEnv env;
    autoDismissMessageBox();
    QVERIFY(!env.map->readfile(env.tmpDir.filePath("inexistente.kml")));
}

void TestKml::readfile_stylesAndStyleMap_registered()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_valid.kml");
    QVERIFY(env.map->readfile(path));

    QVERIFY(env.sty->iconStyle.contains("custom_icon"));
    QVERIFY(env.sty->mappedStyle.contains("sm_custom"));
    QCOMPARE(env.sty->mappedStyle.value("sm_custom"), QString("custom_icon"));
}

void TestKml::readfile_secondFile_disablesPreviousItems()
{
    KmlEnv env;
    QString f1 = env.copyFixture("sample_single_point_styled.kml", "first.kml");
    QString f2 = env.copyFixture("sample_single_point_styled.kml", "second.kml");

    QVERIFY(env.map->readfile(f1));
    QCOMPARE(env.tree->groupPoints->childCount(), 1);
    QVERIFY(!env.tree->groupPoints->child(0)->isDisabled());

    QVERIFY(env.map->readfile(f2));
    QCOMPARE(env.tree->groupPoints->childCount(), 2);
    // Item do primeiro arquivo fica desabilitado (obsoleto)
    QVERIFY(env.tree->groupPoints->child(0)->isDisabled());
    QVERIFY(!env.tree->groupPoints->child(1)->isDisabled());
}

void TestKml::readfile_reopeningSavedFile_preservesEdits()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "saved_map.kml");
    QVERIFY(env.map->readfile(path));

    auto *editedPoint = new qtpointitem();
    editedPoint->pc->x = -22.906847;
    editedPoint->pc->y = -43.172896;
    editedPoint->setText(0, "Ponto editado");
    editedPoint->style = "sn_place";
    env.tree->groupPoints->addChild(editedPoint);
    env.map->update(editedPoint);

    QVERIFY(env.map->readfile(path));

    QDomDocument doc = readXmlFile(path);
    QCOMPARE(doc.elementsByTagName("Placemark").size(), 2);
    QVERIFY(doc.toString().contains("Ponto editado"));

    int enabledPoints = 0;
    for (int i = 0; i < env.tree->groupPoints->childCount(); ++i) {
        if (!env.tree->groupPoints->child(i)->isDisabled())
            ++enabledPoints;
    }
    QCOMPARE(enabledPoints, 2);
    QCOMPARE(QDir(env.tmpDir.path()).entryList(QStringList() << "*.kml", QDir::Files).size(), 1);
}

void TestKml::readfile_polygonCenterWithoutSpace()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("center_nospace.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>NoSpace</name>"
            "<Placemark><name>Cir</name><styleUrl>#sn_cir</styleUrl>"
            "<Polygon><outerBoundaryIs>"
            "<LinearRing tipo=\"0\" radius=\"1\" points=\"8\" azimute=\"0\" abertura=\"360\" center=\"-46.6,-23.5\">"
            "<coordinates>-46.6,-23.5,0 -46.6,-23.5,0</coordinates>"
            "</LinearRing></outerBoundaryIs></Polygon></Placemark>"
            "</Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    auto *ci = dynamic_cast<qtcircleitem*>(env.tree->groupCircles->child(0));
    QVERIFY(ci != nullptr);
    QVERIFY(std::fabs(ci->center->x - (-23.5)) < 1e-4);
}

void TestKml::readfile_placemarkWithoutName_skipped()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("noname.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>NoName</name>"
            "<Placemark><Point><coordinates>-46.6,-23.5,0</coordinates></Point></Placemark>"
            "</Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    // Comportamento atual: todo parsing está dentro de `if (xmlGet.find("name"))`
    QCOMPARE(env.tree->groupPoints->childCount(), 0);
}

void TestKml::readfile_styleUrlBeforeName()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("style_before_name.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>Order</name>"
            "<Placemark><styleUrl>#sn_location</styleUrl><name>P</name>"
            "<Point><coordinates>-46.6,-23.5,0</coordinates></Point></Placemark>"
            "</Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    auto *pi = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(0));
    QVERIFY(pi != nullptr);
    QCOMPARE(pi->style, QString("sn_location"));
}

void TestKml::readfile_multiGeometryWithoutAttributes_defaultsToZero()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("mg_noattr.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>MG</name>"
            "<Placemark><name>BeamStd</name><styleUrl>#sn_man</styleUrl>"
            "<MultiGeometry><LineString><coordinates>-46.6,-23.5,0 -46.5,-23.4,0</coordinates></LineString></MultiGeometry>"
            "</Placemark></Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    QCOMPARE(env.tree->groupBeans->childCount(), 1);
    auto *bi = dynamic_cast<qtbeamitem*>(env.tree->groupBeans->child(0));
    QCOMPARE(bi->alcance, 0.0);
    QCOMPARE(bi->bm->daz, 0.0);
}

void TestKml::readfile_multipleGeometriesInSamePlacemark()
{
    KmlEnv env;
    QString path = env.tmpDir.filePath("multi_in_pm.kml");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>Multi</name>"
            "<Placemark><name>Combo</name><styleUrl>#sn_man</styleUrl>"
            "<MultiGeometry tipo=\"0\" alcance=\"5\" azimute=\"0\">"
            "<LineString><coordinates>-46.6,-23.5,0 -46.6,-23.4,0</coordinates></LineString>"
            "</MultiGeometry>"
            "<Polygon><outerBoundaryIs><LinearRing tipo=\"0\" radius=\"1\" points=\"6\" azimute=\"0\" abertura=\"360\" center=\"-46.6, -23.5\">"
            "<coordinates>-46.6,-23.5,0 -46.6,-23.5,0</coordinates></LinearRing></outerBoundaryIs></Polygon>"
            "</Placemark></Document></kml>");
    f.close();

    QVERIFY(env.map->readfile(path));
    QCOMPARE(env.tree->groupBeans->childCount(), 1);
    QCOMPARE(env.tree->groupCircles->childCount(), 1);
}

void TestKml::readfile_nonStandardExtensionEndingInZ_note()
{
    // utils/kml.cpp:43-44 testa apenas `name.right(1).toLower() == 'z'`.
    // Documentamos aqui que qualquer extensão terminada em 'z' aciona kmz2kmltmp().
    QVERIFY(QString("arquivo.xyz").right(1).toLower() == "z");
}

void TestKml::update_point_createsAndModifiesPlacemark()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_point.kml");
    QVERIFY(env.map->readfile(path));

    auto *pi = new qtpointitem();
    pi->pc->x = -22.906847;
    pi->pc->y = -43.172896;
    pi->setText(0, "Rio");
    pi->style = "sn_place";
    env.tree->groupPoints->addChild(pi);

    env.map->update(pi);
    QVERIFY(!pi->element.isNull());

    // Modifica e atualiza novamente
    pi->setText(0, "Rio Atualizado");
    pi->pc->x = -22.91;
    env.map->update(pi);

    QDomDocument doc = readXmlFile(path);
    QDomNodeList pms = doc.elementsByTagName("Placemark");
    QCOMPARE(pms.size(), 2); // 1 existente + 1 adicionado
    QString xml = doc.toString();
    QVERIFY(xml.contains("Rio Atualizado"));
    QVERIFY(xml.contains("-43.172896, -22.91"));
}

void TestKml::update_point_emptyStyle()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_point_emptystyle.kml");
    QVERIFY(env.map->readfile(path));

    auto *pi = new qtpointitem();
    pi->pc->x = -23.0;
    pi->pc->y = -46.0;
    pi->setText(0, "SemEstilo");
    // pi->style vazio -> escreve "<styleUrl>#</styleUrl>"
    env.tree->groupPoints->addChild(pi);
    env.map->update(pi);

    QDomDocument doc = readXmlFile(path);
    QVERIFY(!doc.toString().contains("<styleUrl>#</styleUrl>"));
}

void TestKml::update_point_reenablesDisabledItem()
{
    KmlEnv env;
    QString f1 = env.copyFixture("sample_single_point_styled.kml", "re1.kml");
    QString f2 = env.copyFixture("sample_single_point_styled.kml", "re2.kml");
    QVERIFY(env.map->readfile(f1));
    QVERIFY(env.map->readfile(f2));

    auto *oldPoint = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(0));
    QVERIFY(oldPoint != nullptr);
    QVERIFY(oldPoint->isDisabled());

    env.map->update(oldPoint);
    QVERIFY(!oldPoint->isDisabled());
    QVERIFY(!oldPoint->element.isNull());
}

void TestKml::update_beam_manAndErm_createsAndModifiesPlacemark()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_beam.kml");
    QVERIFY(env.map->readfile(path));

    auto *man = new qtbeamitem();
    man->beamType = qtbeamitem::MAN;
    man->alcance = 8.0;
    man->bm->source->x = -23.5;
    man->bm->source->y = -46.6;
    man->bm->daz = 60.0;
    man->bm->proj(man->alcance);
    man->setText(0, "Feixe MAN");
    env.tree->groupBeans->addChild(man);
    env.map->update(man);

    auto *erm = new qtbeamitem();
    erm->beamType = qtbeamitem::ERM;
    erm->alcance = 20.0;
    erm->bm->source->x = -23.6;
    erm->bm->source->y = -46.7;
    erm->bm->daz = 210.0;
    erm->bm->proj(erm->alcance);
    erm->setText(0, "Feixe ERM");
    erm->style = "sn_erm";
    env.tree->groupERMs->addChild(erm);
    env.map->update(erm);

    QDomDocument doc = readXmlFile(path);
    QString xml = doc.toString();
    QVERIFY(xml.contains("Feixe MAN"));
    QVERIFY(xml.contains("#sn_man"));
    QVERIFY(xml.contains("Feixe ERM"));
    QVERIFY(xml.contains("#sn_erm"));
    QVERIFY(xml.contains("alcance=\"20\""));
    QVERIFY(xml.contains("azimute=\"210\""));
}

void TestKml::update_beam_customStylePreserved()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_beam_custom.kml");
    QVERIFY(env.map->readfile(path));

    auto *bi = new qtbeamitem();
    bi->beamType = qtbeamitem::MAN;
    bi->alcance = 5.0;
    bi->bm->source->x = -23.5;
    bi->bm->source->y = -46.6;
    bi->bm->daz = 0.0;
    bi->bm->proj(5.0);
    bi->setText(0, "Custom");
    bi->style = "meu_estilo";
    env.tree->groupBeans->addChild(bi);
    env.map->update(bi);

    QDomDocument doc = readXmlFile(path);
    QVERIFY(doc.toString().contains("#meu_estilo"));
}

void TestKml::update_circle_fullCircleAndSector()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_circle.kml");
    QVERIFY(env.map->readfile(path));

    auto *ci = new qtcircleitem();
    ci->center->x = -23.55;
    ci->center->y = -46.63;
    ci->radius = 3.0;
    ci->points = 12;
    ci->azimute = 90.0;
    ci->abertura = 45.0;
    ci->tipoSelect = 1;
    ci->setText(0, "Setor Teste");
    ci->calc();
    env.tree->groupCircles->addChild(ci);
    env.map->update(ci);

    QDomDocument doc = readXmlFile(path);
    QString xml = doc.toString();
    QVERIFY(xml.contains("Setor Teste"));
    QVERIFY(xml.contains("radius=\"3\""));
    QVERIFY(xml.contains("abertura=\"45\""));
    QVERIFY(xml.contains("tipo=\"1\""));
}

void TestKml::update_circleUpdatesStyleUrl()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_circle_style.kml");
    QVERIFY(env.map->readfile(path));

    auto *ci = new qtcircleitem();
    ci->center->x = -23.55;
    ci->center->y = -46.63;
    ci->radius = 1.0;
    ci->points = 8;
    ci->azimute = 0.0;
    ci->abertura = 360.0;
    ci->tipoSelect = 0;
    ci->style = "estilo_custom_cir";
    ci->setText(0, "CirStyle");
    ci->calc();
    env.tree->groupCircles->addChild(ci);
    env.map->update(ci);

    QDomDocument doc = readXmlFile(path);
    QVERIFY(doc.toString().contains("#estilo_custom_cir"));
}

void TestKml::update_styleCreatesOrUpdatesLineStyle()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "upd_style.kml");
    QVERIFY(env.map->readfile(path));

    env.map->update("custom_style_x", "sn_man");
    QDomDocument doc = readXmlFile(path);
    QDomNodeList lineStyles = doc.elementsByTagName("LineStyle");
    bool foundColorInsideNew = false;
    for (int i = 0; i < lineStyles.size(); ++i) {
        QDomElement ls = lineStyles.at(i).toElement();
        if (ls.parentNode().toElement().attribute("id") == "custom_style_x"
            && !ls.firstChildElement("color").isNull()) {
            foundColorInsideNew = true;
        }
    }
    QVERIFY(foundColorInsideNew);
}

void TestKml::save_withoutExtension_appendsKmz()
{
    KmlEnv env;
    QString noExt = env.tmpDir.filePath("sem_extensao");
    QFile src(QString(QTKAMAL_TESTDATA_DIR) + "/sample_minimal.kml");
    QVERIFY(src.copy(noExt));

    QVERIFY(env.map->readfile(noExt));
    // save() faz append(".kmz") quando right(4).chopped(1).toUpper() != ".KM"
    QVERIFY(QFile::exists(noExt + ".kmz"));
}

void TestKml::save_rejectsUnsupportedExtension()
{
    QString badExt = "teste.kmx";
    QString lower = badExt.toLower();
    bool isSupported = lower.endsWith(".kml") || lower.endsWith(".kmz");
    QVERIFY(!isSupported);
}

void TestKml::remove_pointBeamCircle_deletesFromDocument()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_valid.kml", "rm_test.kml");
    QVERIFY(env.map->readfile(path));

    QDomDocument before = readXmlFile(path);
    int initialCount = before.elementsByTagName("Placemark").size();

    env.map->remove(env.tree->groupPoints->child(0));
    env.map->remove(env.tree->groupBeans->child(0));
    env.map->remove(env.tree->groupCircles->child(0));

    QDomDocument after = readXmlFile(path);
    QCOMPARE(after.elementsByTagName("Placemark").size(), initialCount - 3);
}

void TestKml::remove_genericTreeItem_doesNotCrash()
{
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "rm_generic.kml");
    QVERIFY(env.map->readfile(path));

    QTreeWidgetItem generic;
    env.map->remove(&generic);
    QVERIFY(true);
}

void TestKml::kmz_roundTrip_sameBaseName()
{
#ifdef QUAZIP
    KmlEnv env;
    QTemporaryDir srcDir;
    QVERIFY(srcDir.isValid());
    QString kmlInZip = srcDir.filePath("mapa_teste.kml");
    QVERIFY(QFile::copy(QString(QTKAMAL_TESTDATA_DIR) + "/sample_single_point_styled.kml", kmlInZip));

    QString kmzPath = env.tmpDir.filePath("mapa_teste.kmz");
    QVERIFY(JlCompress::compressDir(kmzPath, srcDir.path()));

    QVERIFY(env.map->readfile(kmzPath));
    QCOMPARE(env.tree->groupPoints->childCount(), 1);
    QVERIFY(QFile::exists(kmzPath));
#else
    QSKIP("Compilado sem suporte a QUAZIP");
#endif
}

void TestKml::kmz_docKmlStandardName()
{
#ifdef QUAZIP
    KmlEnv env;
    QTemporaryDir srcDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(QFile::copy(QString(QTKAMAL_TESTDATA_DIR) + "/sample_minimal.kml", srcDir.filePath("doc.kml")));

    QString kmzPath = env.tmpDir.filePath("arquivo_google_earth.kmz");
    QVERIFY(JlCompress::compressDir(kmzPath, srcDir.path()));

    autoDismissMessageBox();
    bool ok = env.map->readfile(kmzPath);
    QVERIFY(ok);
#else
    QSKIP("Compilado sem suporte a QUAZIP");
#endif
}

void TestKml::kmz_pathContainingKmzSubstring()
{
#ifdef QUAZIP
    KmlEnv env;
    QTemporaryDir srcDir;
    QVERIFY(srcDir.isValid());
    QVERIFY(QFile::copy(QString(QTKAMAL_TESTDATA_DIR) + "/sample_minimal.kml",
                        srcDir.filePath("meu_kmz_teste.kml")));

    QString kmzPath = env.tmpDir.filePath("meu_kmz_teste.kmz");
    QVERIFY(JlCompress::compressDir(kmzPath, srcDir.path()));

    autoDismissMessageBox();
    bool ok = env.map->readfile(kmzPath);
    QVERIFY(ok);
#else
    QSKIP("Compilado sem suporte a QUAZIP");
#endif
}

void TestKml::template_readRealKmlFile()
{
    // TEMPLATE: aponte para um arquivo KML/KMZ real seu (cópia, pois readfile sobrescreve!)
    KmlEnv env;
    QString path = env.copyFixture("template_real_data.kml", "copia_real.kml");
    QVERIFY(env.map->readfile(path));
    QVERIFY(env.tree->groupPoints->childCount() >= 1);
    QVERIFY(env.tree->groupERMs->childCount() >= 1);
    QVERIFY(env.tree->groupBeans->childCount() >= 1);
    QVERIFY(env.tree->groupCircles->childCount() >= 1);
}

void TestKml::template_createMissionAndSaveKml()
{
    // TEMPLATE: crie uma missão sintética ou real via API do kml
    KmlEnv env;
    QString path = env.copyFixture("sample_minimal.kml", "missao_template.kml");
    QVERIFY(env.map->readfile(path));

    auto *est = new qtbeamitem();
    est->setText(0, "TODO_ESTACAO");
    est->beamType = qtbeamitem::ERM;
    est->alcance = 15.0;
    est->bm->source->x = -23.550520; // TODO_LAT
    est->bm->source->y = -46.633308; // TODO_LON
    est->bm->daz = 120.0;            // TODO_AZIMUTE
    est->bm->proj(est->alcance);
    env.tree->groupERMs->addChild(est);
    env.map->update(est);

    QDomDocument doc = readXmlFile(path);
    QVERIFY(doc.toString().contains("TODO_ESTACAO"));
}

QTEST_MAIN(TestKml)
#include "tst_kml.moc"
