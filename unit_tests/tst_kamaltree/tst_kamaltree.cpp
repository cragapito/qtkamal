#include <QtTest/QtTest>
#include <QApplication>
#include <QDir>
#include <QDropEvent>
#include <QFile>
#include <QMimeData>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "kamaltree.h"
#include "utils/kml.h"
#include "utils/stylefold.h"

// Subclasse fina apenas para expor o método protegido dropEvent() sem alterar o projeto.
class TestableKamalTree : public kamalTree
{
public:
    explicit TestableKamalTree(QWidget *parent = nullptr) : kamalTree(parent) {}
    void callDropEvent(QDropEvent *ev) { kamalTree::dropEvent(ev); }
};

struct TreeEnv {
    QTemporaryDir tmpDir;
    styleFold *sty = nullptr;
    TestableKamalTree *tree = nullptr;
    kml *map = nullptr;

    TreeEnv() {
        sty = new styleFold();
        tree = new TestableKamalTree();
        tree->SetStyleFold(sty);
        map = new kml(nullptr, tree, sty);
        tree->map = map;

        tree->resize(400, 400);
        tree->show();
        QCoreApplication::processEvents();

        // Carrega um KML com styleUrl em cópia temporária para evitar diálogo QFileDialog no save()
        QString dst = tmpDir.filePath("work.kml");
        QFile::copy(QString(QTKAMAL_TESTDATA_DIR) + "/sample_single_point_styled.kml", dst);
        map->readfile(dst);
    }

    ~TreeEnv() {
        // Restaura qualquer cursor deixado preso por bugs em dropEvent
        while (QApplication::overrideCursor()) {
            QApplication::restoreOverrideCursor();
        }
        // kamalTree::~kamalTree() chama map->~kml() (sem delete)
        delete tree;
        delete sty;
    }

    qtbeamitem* addBeam(const QString &name, double lat, double lon, double az, double alcance, qtbeamitem::TYPE type) {
        auto *bi = new qtbeamitem();
        bi->setText(0, name);
        bi->beamType = type;
        bi->alcance = alcance;
        bi->bm->source->x = lat;
        bi->bm->source->y = lon;
        bi->bm->daz = az;
        bi->bm->proj(alcance);
        bi->style = (type == qtbeamitem::MAN) ? "sn_man" : "sn_erm";
        if (type == qtbeamitem::MAN) tree->groupBeans->addChild(bi);
        else tree->groupERMs->addChild(bi);
        map->update(bi);
        return bi;
    }

    qtpointitem* addPoint(const QString &name, double lat, double lon) {
        auto *pi = new qtpointitem();
        pi->setText(0, name);
        pi->pc->x = lat;
        pi->pc->y = lon;
        pi->style = "sn_place";
        tree->groupPoints->addChild(pi);
        map->update(pi);
        return pi;
    }

    qtcircleitem* addCircle(const QString &name, double lat, double lon, double radius) {
        auto *ci = new qtcircleitem();
        ci->setText(0, name);
        ci->center->x = lat;
        ci->center->y = lon;
        ci->radius = radius;
        ci->points = 12;
        ci->azimute = 0.0;
        ci->abertura = 360.0;
        ci->tipoSelect = 0;
        ci->style = "sn_cir";
        ci->calc();
        tree->groupCircles->addChild(ci);
        map->update(ci);
        return ci;
    }

    void dropOnItem(QTreeWidgetItem *source, QTreeWidgetItem *target, Qt::DropAction action) {
        tree->clearSelection();
        source->setSelected(true);
        tree->setCurrentItem(source);
        QCoreApplication::processEvents();

        QPoint pos = tree->visualItemRect(target).center();
        QMimeData mime;
        QDropEvent ev(pos, action, &mime, Qt::LeftButton, Qt::NoModifier);
        tree->callDropEvent(&ev);
        QCoreApplication::processEvents();
    }
};

class TestKamalTree : public QObject
{
    Q_OBJECT

private:
    QString origDir;
    QTemporaryDir workDir;

private slots:
    void initTestCase();
    void cleanupTestCase();

    // --- Construção e grupos ---
    void constructor_createsFourGroupsWithIconsAndFlags();
    void constructor_invisibleRootFlags();
    void setStyleFold_acceptsValidPointer();

    // --- API pública toCircle(qtpointitem*) ---
    void toCircle_fromPoint_createsCircleWithConfigDefaults();

    // --- dropEvent (CopyAction): caminhos funcionais para qtbeamitem ---
    void dropBeam_copyToPoints_createsPointAndEmitsSignal();
    void dropBeam_copyToManualBeams_createsManBeam();
    void dropBeam_copyToErmBeams_createsErmBeam();
    void dropBeam_copyToArea_createsSectorCircle();
    void dropBeam_copyOntoChildItem_usesParentGroup();

    // --- dropEvent: regressões corrigidas ---
    void dropPoint_copyToArea_createsCircle();
    void dropCircle_copyToPoints_createsPoint();
    void dropOnEmptySpace_ignoresEventWithoutLeakingCursor();
    void dropMultiSelect_moveToErmBeams_convertsAndRemovesOriginals();
    void dropDisabledItem_moveIsIgnored();
    void dropPoint_moveOntoSameGroup_keepsItem();

    // --- removeChild ---
    void removeChild_removesItemFromGroupAndKml();

    // --- clearOldHandler ---
    void clearOldHandler_safeWhenNoDisabledItems();
    void clearOldHandler_removesDisabledItemsOnly();

    // --- Templates para dados reais ---
    void template_beamConversionsWorkflow();
};

void TestKamalTree::initTestCase()
{
    origDir = QDir::currentPath();
    QVERIFY(workDir.isValid());
    QVERIFY(QDir::setCurrent(workDir.path()));
}

void TestKamalTree::cleanupTestCase()
{
    QDir::setCurrent(origDir);
}

void TestKamalTree::constructor_createsFourGroupsWithIconsAndFlags()
{
    TreeEnv env;
    QCOMPARE(env.tree->topLevelItemCount(), 4);

    QCOMPARE(env.tree->groupPoints->text(0),  QString("Pontos"));
    QCOMPARE(env.tree->groupBeans->text(0),   QString("Feixes Manuais"));
    QCOMPARE(env.tree->groupERMs->text(0),    QString("Feixes de Estação"));
    QCOMPARE(env.tree->groupCircles->text(0), QString("Área"));

    QVERIFY(!env.tree->groupPoints->icon(0).isNull());
    QVERIFY(!env.tree->groupBeans->icon(0).isNull());
    QVERIFY(!env.tree->groupERMs->icon(0).isNull());
    QVERIFY(!env.tree->groupCircles->icon(0).isNull());

    for (QTreeWidgetItem *grp : { env.tree->groupPoints, env.tree->groupBeans,
                                  env.tree->groupERMs, env.tree->groupCircles }) {
        QVERIFY(grp->flags() & Qt::ItemIsDropEnabled);
        QVERIFY(grp->flags() & Qt::ItemIsEnabled);
        QVERIFY(grp->flags() & Qt::ItemIsUserCheckable);
    }
}

void TestKamalTree::constructor_invisibleRootFlags()
{
    TreeEnv env;
    Qt::ItemFlags flags = env.tree->invisibleRootItem()->flags();
    QVERIFY(!(flags & Qt::ItemIsDropEnabled));
    QVERIFY(flags & Qt::ItemIsEnabled);
}

void TestKamalTree::setStyleFold_acceptsValidPointer()
{
    TreeEnv env;
    styleFold another;
    env.tree->SetStyleFold(&another);
    env.tree->SetStyleFold(env.sty);
    QVERIFY(true);
}

void TestKamalTree::toCircle_fromPoint_createsCircleWithConfigDefaults()
{
    TreeEnv env;
    auto *pt = env.addPoint("Ref", -23.550520, -46.633308);
    int before = env.tree->groupCircles->childCount();

    env.tree->toCircle(pt, env.tree->groupCircles);

    QCOMPARE(env.tree->groupCircles->childCount(), before + 1);
    QVERIFY(env.tree->groupCircles->isExpanded());

    auto *ci = dynamic_cast<qtcircleitem*>(env.tree->groupCircles->child(before));
    QVERIFY(ci != nullptr);
    QCOMPARE(ci->text(0), QString("Ref"));
    QCOMPARE(ci->center->x, -23.550520);
    QCOMPARE(ci->center->y, -46.633308);
    QCOMPARE(ci->tipoSelect, 0);
    QCOMPARE(ci->style, QString("sn_cir"));
    QVERIFY(!ci->perimeter.isEmpty());
    QVERIFY(!ci->icon(0).isNull());
    QVERIFY(!ci->element.isNull());
}

void TestKamalTree::dropBeam_copyToPoints_createsPointAndEmitsSignal()
{
    TreeEnv env;
    auto *bm = env.addBeam("Feixe P", -23.55, -46.63, 45.0, 10.0, qtbeamitem::MAN);
    int beforePoints = env.tree->groupPoints->childCount();

    QSignalSpy spy(env.tree, SIGNAL(itemMoved()));
    env.dropOnItem(bm, env.tree->groupPoints, Qt::CopyAction);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(env.tree->groupPoints->childCount(), beforePoints + 1);
    QVERIFY(env.tree->groupPoints->isExpanded());

    auto *created = dynamic_cast<qtpointitem*>(env.tree->groupPoints->child(beforePoints));
    QVERIFY(created != nullptr);
    QCOMPARE(created->text(0), QString("Feixe P"));
    QCOMPARE(created->pc->x, -23.55);
    QCOMPARE(created->pc->y, -46.63);
    QCOMPARE(created->style, QString("sn_place"));
}

void TestKamalTree::dropBeam_copyToManualBeams_createsManBeam()
{
    TreeEnv env;
    auto *erm = env.addBeam("Estacao 1", -23.60, -46.70, 120.0, 18.0, qtbeamitem::ERM);
    int before = env.tree->groupBeans->childCount();

    env.dropOnItem(erm, env.tree->groupBeans, Qt::CopyAction);

    QCOMPARE(env.tree->groupBeans->childCount(), before + 1);
    QVERIFY(env.tree->groupBeans->isExpanded());
    auto *copy = dynamic_cast<qtbeamitem*>(env.tree->groupBeans->child(before));
    QVERIFY(copy != nullptr);
    QCOMPARE(copy->beamType, qtbeamitem::MAN);
    QCOMPARE(copy->style, QString("sn_man"));
    QCOMPARE(copy->alcance, 18.0);
    QCOMPARE(copy->bm->daz, 120.0);
}

void TestKamalTree::dropBeam_copyToErmBeams_createsErmBeam()
{
    TreeEnv env;
    auto *man = env.addBeam("Manual 1", -23.50, -46.50, 270.0, 7.5, qtbeamitem::MAN);
    int before = env.tree->groupERMs->childCount();

    env.dropOnItem(man, env.tree->groupERMs, Qt::CopyAction);

    QCOMPARE(env.tree->groupERMs->childCount(), before + 1);
    QVERIFY(env.tree->groupERMs->isExpanded());
    auto *copy = dynamic_cast<qtbeamitem*>(env.tree->groupERMs->child(before));
    QVERIFY(copy != nullptr);
    QCOMPARE(copy->beamType, qtbeamitem::ERM);
    QCOMPARE(copy->style, QString("sn_erm"));
    QCOMPARE(copy->alcance, 7.5);
    QCOMPARE(copy->bm->daz, 270.0);
}

void TestKamalTree::dropBeam_copyToArea_createsSectorCircle()
{
    TreeEnv env;
    auto *bm = env.addBeam("Feixe Setor", -23.55, -46.63, 90.0, 12.0, qtbeamitem::ERM);
    int before = env.tree->groupCircles->childCount();

    env.dropOnItem(bm, env.tree->groupCircles, Qt::CopyAction);

    QCOMPARE(env.tree->groupCircles->childCount(), before + 1);
    QVERIFY(env.tree->groupCircles->isExpanded());
    auto *ci = dynamic_cast<qtcircleitem*>(env.tree->groupCircles->child(before));
    QVERIFY(ci != nullptr);
    QCOMPARE(ci->text(0), QString("Feixe Setor"));
    QCOMPARE(ci->azimute, 90.0);
    QCOMPARE(ci->radius, 12.0);
    QCOMPARE(ci->tipoSelect, 1); // Setor
    QVERIFY(!ci->perimeter.isEmpty());
}

void TestKamalTree::dropBeam_copyOntoChildItem_usesParentGroup()
{
    TreeEnv env;
    auto *existingPoint = env.tree->groupPoints->child(0);
    QVERIFY(existingPoint != nullptr);
    env.tree->groupPoints->setExpanded(true);
    QCoreApplication::processEvents();

    auto *bm = env.addBeam("Sobre Filho", -23.55, -46.63, 30.0, 6.0, qtbeamitem::MAN);
    int before = env.tree->groupPoints->childCount();

    env.dropOnItem(bm, existingPoint, Qt::CopyAction);
    QCOMPARE(env.tree->groupPoints->childCount(), before + 1);
}

void TestKamalTree::dropPoint_copyToArea_createsCircle()
{
    TreeEnv env;
    auto *pt = env.addPoint("Ponto Drop", -23.55, -46.63);
    int before = env.tree->groupCircles->childCount();

    env.dropOnItem(pt, env.tree->groupCircles, Qt::CopyAction);

    QCOMPARE(env.tree->groupCircles->childCount(), before + 1);
}

void TestKamalTree::dropCircle_copyToPoints_createsPoint()
{
    TreeEnv env;
    auto *ci = env.addCircle("Area Drop", -23.55, -46.63, 2.0);
    int before = env.tree->groupPoints->childCount();

    env.dropOnItem(ci, env.tree->groupPoints, Qt::CopyAction);

    QCOMPARE(env.tree->groupPoints->childCount(), before + 1);
}

void TestKamalTree::dropOnEmptySpace_ignoresEventWithoutLeakingCursor()
{
    TreeEnv env;
    auto *bm = env.addBeam("Orfao", -23.55, -46.63, 0.0, 5.0, qtbeamitem::MAN);
    env.tree->clearSelection();
    bm->setSelected(true);

    QMimeData mime;
    QDropEvent ev(QPoint(390, 390), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
    env.tree->callDropEvent(&ev);

    QVERIFY(!ev.isAccepted());
    QVERIFY(QApplication::overrideCursor() == nullptr);
}

void TestKamalTree::dropMultiSelect_moveToErmBeams_convertsAndRemovesOriginals()
{
    TreeEnv env;
    auto *pt = env.addPoint("P1", -23.55, -46.63);
    auto *ci = env.addCircle("C1", -23.56, -46.64, 3.0);
    auto *bm = env.addBeam("B1", -23.57, -46.65, 60.0, 8.0, qtbeamitem::MAN);

    int pointsBefore  = env.tree->groupPoints->childCount();
    int circlesBefore = env.tree->groupCircles->childCount();
    int mansBefore    = env.tree->groupBeans->childCount();
    int ermsBefore    = env.tree->groupERMs->childCount();

    env.tree->clearSelection();
    pt->setSelected(true);
    ci->setSelected(true);
    bm->setSelected(true);
    QCoreApplication::processEvents();

    QPoint pos = env.tree->visualItemRect(env.tree->groupERMs).center();
    QMimeData mime;
    QDropEvent ev(pos, Qt::MoveAction, &mime, Qt::LeftButton, Qt::NoModifier);
    env.tree->callDropEvent(&ev);
    QCoreApplication::processEvents();

    QVERIFY(ev.isAccepted());
    QCOMPARE(ev.dropAction(), Qt::IgnoreAction);
    QCOMPARE(env.tree->groupPoints->childCount(),  pointsBefore - 1);
    QCOMPARE(env.tree->groupCircles->childCount(), circlesBefore - 1);
    QCOMPARE(env.tree->groupBeans->childCount(),   mansBefore - 1);
    QCOMPARE(env.tree->groupERMs->childCount(),    ermsBefore + 3);
}

void TestKamalTree::dropDisabledItem_moveIsIgnored()
{
    TreeEnv env;
    auto *pt = env.addPoint("Desabilitado", -23.55, -46.63);
    pt->setDisabled(true);

    int pointsBefore = env.tree->groupPoints->childCount();
    int ermsBefore   = env.tree->groupERMs->childCount();

    env.dropOnItem(pt, env.tree->groupERMs, Qt::MoveAction);

    QCOMPARE(env.tree->groupPoints->childCount(), pointsBefore);
    QCOMPARE(env.tree->groupERMs->childCount(), ermsBefore);
}

void TestKamalTree::dropPoint_moveOntoSameGroup_keepsItem()
{
    TreeEnv env;
    auto *pt = env.addPoint("Mesmo Grupo", -23.55, -46.63);
    int pointsBefore = env.tree->groupPoints->childCount();

    env.dropOnItem(pt, env.tree->groupPoints, Qt::MoveAction);

    QCOMPARE(env.tree->groupPoints->childCount(), pointsBefore);
}

void TestKamalTree::removeChild_removesItemFromGroupAndKml()
{
    TreeEnv env;
    auto *pt = env.addPoint("Remover", -23.55, -46.63);
    int before = env.tree->groupPoints->childCount();

    env.tree->removeChild(pt);
    QCOMPARE(env.tree->groupPoints->childCount(), before - 1);
}

void TestKamalTree::clearOldHandler_safeWhenNoDisabledItems()
{
    TreeEnv env;
    int before = env.tree->groupPoints->childCount();
    env.tree->clearOldHandler();
    QCOMPARE(env.tree->groupPoints->childCount(), before);
}

void TestKamalTree::clearOldHandler_removesDisabledItemsOnly()
{
    TreeEnv env;

    auto *disabledPoint = env.addPoint("Obsoleto", -23.55, -46.63);
    disabledPoint->setDisabled(true);

    auto *activePoint = env.addPoint("Ativo", -22.90, -43.17);
    int before = env.tree->groupPoints->childCount();

    env.tree->clearOldHandler();

    QCOMPARE(env.tree->groupPoints->childCount(), before - 1);
    QCOMPARE(activePoint->isDisabled(), false);
    QCOMPARE(activePoint->parent(), env.tree->groupPoints);
}

void TestKamalTree::template_beamConversionsWorkflow()
{
    // TEMPLATE: substitua pelos dados reais da sua estação/feixe
    TreeEnv env;
    auto *realBeam = env.addBeam("TODO_ESTACAO_REAL",
                                 -23.550520, // TODO_LAT
                                 -46.633308, // TODO_LON
                                 45.0,       // TODO_AZIMUTE
                                 15.0,       // TODO_ALCANCE_KM
                                 qtbeamitem::ERM);

    env.dropOnItem(realBeam, env.tree->groupPoints, Qt::CopyAction);
    env.dropOnItem(realBeam, env.tree->groupCircles, Qt::CopyAction);
    QVERIFY(env.tree->groupPoints->childCount() >= 2);
    QVERIFY(env.tree->groupCircles->childCount() >= 1);
}

QTEST_MAIN(TestKamalTree)
#include "tst_kamaltree.moc"
