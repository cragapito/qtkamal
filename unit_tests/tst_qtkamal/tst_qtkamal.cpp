#include <QtTest/QtTest>
#include <QAction>
#include <QApplication>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QMessageBox>
#include <QMimeData>
#include <QTemporaryDir>
#include <QTimer>
#include <QUrl>

#include "kamaltree.h"
#include "qtkamal.h"

class TestableQtKamal : public qtkamal
{
public:
    explicit TestableQtKamal(QWidget *parent = nullptr) : qtkamal(parent) {}
    void callDragEnter(QDragEnterEvent *ev) { qtkamal::dragEnterEvent(ev); }
    void callDrop(QDropEvent *ev) { qtkamal::dropEvent(ev); }
};

class TestQtKamal : public QObject
{
    Q_OBJECT

private:
    QString origDir;
    QTemporaryDir tmpDir;

    QString copyFixture(const QString &fixtureName, const QString &destName) {
        QString src = QString(QTKAMAL_TESTDATA_DIR) + "/" + fixtureName;
        QString dst = tmpDir.filePath(destName);
        QFile::remove(dst);
        QFile::copy(src, dst);
        return dst;
    }

private slots:
    void initTestCase();
    void cleanupTestCase();

    void constructor_initializesActionsAndTree();
    void args_loadsKmlFile();
    void dragEnterEvent_acceptsKmlAndKmz_rejectsOthers();
    void dropEvent_loadsKml();
    void checkTargetFunction_enablesToCircleWhenPointExists();
    void checkTargetFunction_enablesTrTargetWithSufficientAngleDiff();
    void checkTargetFunction_disablesTrTargetWithParallelBeams();
    void actionToCircle_convertsAllPoints();
    void actionTrTarget_computesIntersectionPoint();
    void actionTrTarget_invalidBeams_showsWarningAndRestoresCursor();
};

void TestQtKamal::initTestCase()
{
    origDir = QDir::currentPath();
    QVERIFY(tmpDir.isValid());
    QVERIFY(QDir::setCurrent(tmpDir.path()));
}

void TestQtKamal::cleanupTestCase()
{
    QDir::setCurrent(origDir);
}

void TestQtKamal::constructor_initializesActionsAndTree()
{
    qtkamal w;
    QVERIFY(w.sty != nullptr);
    QVERIFY(w.vbeans != nullptr);
    auto *tree = w.findChild<kamalTree*>("treeWidget");
    QVERIFY(tree != nullptr);
    QCOMPARE(tree->topLevelItemCount(), 4);

    auto *toCircle = w.findChild<QAction*>("actionToCircle");
    auto *trTarget = w.findChild<QAction*>("actionTrTarget");
    QVERIFY(toCircle != nullptr && !toCircle->isEnabled());
    QVERIFY(trTarget != nullptr && !trTarget->isEnabled());
}

void TestQtKamal::args_loadsKmlFile()
{
    qtkamal w;
    QString path = copyFixture("sample_valid.kml", "args_test.kml");
    w.args(QStringList() << "qtkamal" << path);

    auto *tree = w.findChild<kamalTree*>("treeWidget");
    QCOMPARE(tree->groupPoints->childCount(), 3);
    QCOMPARE(tree->groupBeans->childCount(), 1);
    QCOMPARE(tree->groupERMs->childCount(), 1);
    QCOMPARE(tree->groupCircles->childCount(), 1);
}

void TestQtKamal::dragEnterEvent_acceptsKmlAndKmz_rejectsOthers()
{
    TestableQtKamal w;

    {
        QMimeData mime;
        mime.setUrls({ QUrl::fromLocalFile("/tmp/teste.kml") });
        QDragEnterEvent ev(QPoint(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
        w.callDragEnter(&ev);
        QVERIFY(ev.isAccepted());
    }
    {
        QMimeData mime;
        mime.setUrls({ QUrl::fromLocalFile("/tmp/teste.KMZ") });
        QDragEnterEvent ev(QPoint(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
        w.callDragEnter(&ev);
        QVERIFY(ev.isAccepted());
    }
    {
        QMimeData mime;
        mime.setUrls({ QUrl::fromLocalFile("/tmp/teste.txt") });
        QDragEnterEvent ev(QPoint(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
        w.callDragEnter(&ev);
        QVERIFY(!ev.isAccepted());
    }
}

void TestQtKamal::dropEvent_loadsKml()
{
    TestableQtKamal w;
    QString path = copyFixture("sample_single_point_styled.kml", "drop_test.kml");

    QMimeData mime;
    mime.setUrls({ QUrl::fromLocalFile(path) });
    QDropEvent ev(QPoint(10, 10), Qt::CopyAction, &mime, Qt::LeftButton, Qt::NoModifier);
    w.callDrop(&ev);

    auto *tree = w.findChild<kamalTree*>("treeWidget");
    QCOMPARE(tree->groupPoints->childCount(), 1);
}

void TestQtKamal::checkTargetFunction_enablesToCircleWhenPointExists()
{
    qtkamal w;
    QString path = copyFixture("sample_single_point_styled.kml", "check_pts.kml");
    w.args({path});
    w.checkTargetFunction();

    auto *toCircle = w.findChild<QAction*>("actionToCircle");
    QVERIFY(toCircle->isEnabled());
}

void TestQtKamal::checkTargetFunction_enablesTrTargetWithSufficientAngleDiff()
{
    qtkamal w;
    QString path = copyFixture("sample_valid.kml", "check_tr_ok.kml");
    w.args({path});
    w.checkTargetFunction();

    auto *trTarget = w.findChild<QAction*>("actionTrTarget");
    // sample_valid.kml tem feixes a 45° e 135° (diff = 90° >= gattack/2)
    QVERIFY(trTarget->isEnabled());
    QCOMPARE(w.vbeans->size(), 2);
}

void TestQtKamal::checkTargetFunction_disablesTrTargetWithParallelBeams()
{
    qtkamal w;
    QString path = copyFixture("sample_minimal.kml", "check_tr_par.kml");
    w.args({path});
    auto *tree = w.findChild<kamalTree*>("treeWidget");

    for (int i = 0; i < 2; ++i) {
        auto *bi = new qtbeamitem();
        bi->beamType = qtbeamitem::MAN;
        bi->alcance = 10.0;
        bi->bm->source->x = -23.5 - i * 0.01;
        bi->bm->source->y = -46.6;
        bi->bm->daz = 45.0; // Mesmo azimute
        bi->bm->proj(10.0);
        tree->groupBeans->addChild(bi);
    }

    w.checkTargetFunction();
    auto *trTarget = w.findChild<QAction*>("actionTrTarget");
    QVERIFY(!trTarget->isEnabled());
}

void TestQtKamal::actionToCircle_convertsAllPoints()
{
    qtkamal w;
    QString path = copyFixture("sample_single_point_styled.kml", "to_circle_all.kml");
    w.args({path});
    w.checkTargetFunction();

    auto *toCircle = w.findChild<QAction*>("actionToCircle");
    toCircle->trigger();

    auto *tree = w.findChild<kamalTree*>("treeWidget");
    QCOMPARE(tree->groupPoints->childCount(), 0);
    QCOMPARE(tree->groupCircles->childCount(), 1);
}

void TestQtKamal::actionTrTarget_computesIntersectionPoint()
{
    qtkamal w;
    QString path = copyFixture("sample_valid.kml", "tr_target.kml");
    w.args({path});
    w.checkTargetFunction();

    auto *tree = w.findChild<kamalTree*>("treeWidget");
    int beforePoints = tree->groupPoints->childCount();

    auto *trTarget = w.findChild<QAction*>("actionTrTarget");
    QVERIFY(trTarget->isEnabled());
    trTarget->trigger();

    QCOMPARE(tree->groupPoints->childCount(), beforePoints + 1);
    auto *est = dynamic_cast<qtpointitem*>(tree->groupPoints->child(beforePoints));
    QVERIFY(est != nullptr);
    QCOMPARE(est->text(0), QString("Localização Estimada"));
}

void TestQtKamal::actionTrTarget_invalidBeams_showsWarningAndRestoresCursor()
{
    qtkamal w;
    QString path = copyFixture("sample_minimal.kml", "tr_target_invalid.kml");
    w.args({path});
    auto *tree = w.findChild<kamalTree*>("treeWidget");
    int beforePoints = tree->groupPoints->childCount();

    // Dois feixes com mesma latitude e mesmo azimute -> retas exatamente paralelas em (lat, lon)
    for (int i = 0; i < 2; ++i) {
        auto *bi = new qtbeamitem();
        bi->beamType = qtbeamitem::MAN;
        bi->alcance = 10.0;
        bi->bm->source->x = -23.5;
        bi->bm->source->y = -46.6 - i * 0.01;
        bi->bm->daz = 45.0;
        bi->bm->proj(10.0);
        tree->groupBeans->addChild(bi);
        w.vbeans->append(bi);
    }

    bool warningShown = false;
    QString warningTitle;
    QString warningText;
    QTimer::singleShot(0, [&]() {
        if (auto *msg = qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) {
            warningShown = true;
            warningTitle = msg->windowTitle();
            warningText = msg->text();
            msg->close();
        }
    });

    auto *trTarget = w.findChild<QAction*>("actionTrTarget");
    trTarget->setEnabled(true);
    trTarget->trigger();

    QVERIFY(warningShown);
    QCOMPARE(warningTitle, QString("Triangulação indisponível"));
    QVERIFY(warningText.contains("paralelas", Qt::CaseInsensitive));
    QVERIFY(QApplication::overrideCursor() == nullptr);
    QCOMPARE(tree->groupPoints->childCount(), beforePoints);
}

QTEST_MAIN(TestQtKamal)
#include "tst_qtkamal.moc"
