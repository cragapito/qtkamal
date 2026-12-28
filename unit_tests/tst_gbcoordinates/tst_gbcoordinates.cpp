#include <QtTest/QtTest>
#include <QComboBox>
#include <QDir>
#include <QLineEdit>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <cmath>

#include "dialogs/widgets/gbcoordinates.h"
#include "dialogs/pointdialog.h"
#include "dialogs/beamdialog.h"
#include "dialogs/circledialog.h"
#include "dialogs/configdialog.h"
#include "dialogs/aboutdialog.h"

class TestGbCoordinates : public QObject
{
    Q_OBJECT

private:
    QString origDir;
    QTemporaryDir tmpDir;

private slots:
    void initTestCase();
    void cleanupTestCase();

    void editCoordinates_andReturnCoord_southWest();
    void editCoordinates_andReturnCoord_northEast();
    void editCoordinates_longitudeOver100_maskLimit_bug();
    void editCoordinates_zeroDegrees_bug();
    void lonseg_emitsEditDone();

    // --- Cobertura básica de diálogos ---
    void dialogs_constructCleanly();
};

void TestGbCoordinates::initTestCase()
{
    origDir = QDir::currentPath();
    QVERIFY(tmpDir.isValid());
    QVERIFY(QDir::setCurrent(tmpDir.path()));
}

void TestGbCoordinates::cleanupTestCase()
{
    QDir::setCurrent(origDir);
}

void TestGbCoordinates::editCoordinates_andReturnCoord_southWest()
{
    gbcoordinates w;
    Coordinate c(-23.550520, -46.633308);
    w.EditCoordinates(&c);

    auto *comboLat = w.findChild<QComboBox*>("comboLat");
    auto *comboLon = w.findChild<QComboBox*>("comboLon");
    QVERIFY(comboLat != nullptr && comboLon != nullptr);
    QCOMPARE(comboLat->currentIndex(), 0); // S
    QCOMPARE(comboLon->currentIndex(), 0); // W

    Coordinate *out = w.returnCoord();
    QVERIFY(std::fabs(out->x - (-23.550520)) < 0.01);
    QVERIFY(std::fabs(out->y - (-46.633308)) < 0.01);
}

void TestGbCoordinates::editCoordinates_andReturnCoord_northEast()
{
    gbcoordinates w;
    Coordinate c(40.446111, 79.982222);
    w.EditCoordinates(&c);

    auto *comboLat = w.findChild<QComboBox*>("comboLat");
    auto *comboLon = w.findChild<QComboBox*>("comboLon");
    QCOMPARE(comboLat->currentIndex(), 1); // N
    QCOMPARE(comboLon->currentIndex(), 1); // E

    Coordinate *out = w.returnCoord();
    QVERIFY(std::fabs(out->x - 40.446111) < 0.01);
    QVERIFY(std::fabs(out->y - 79.982222) < 0.01);
}

void TestGbCoordinates::editCoordinates_longitudeOver100_maskLimit_bug()
{
    // DEFEITO CONHECIDO em dialogs/widgets/gbcoordinates.ui:
    // Campo `longr` tem inputMask="99" e maxLength=2, impedindo longitudes >= 100° (ex.: -122°).
    gbcoordinates w;
    auto *longr = w.findChild<QLineEdit*>("longr");
    QVERIFY(longr != nullptr);
    QEXPECT_FAIL("", "DEFEITO em gbcoordinates.ui: longr tem maxLength=2 (não suporta >= 100°)", Continue);
    QVERIFY(longr->maxLength() >= 3);
}

void TestGbCoordinates::editCoordinates_zeroDegrees_bug()
{
    gbcoordinates w;

    // 0° 30' N, 0° 15' E
    Coordinate cNE(0.5, 0.25);
    w.EditCoordinates(&cNE);
    Coordinate *outNE = w.returnCoord();
    QVERIFY(std::fabs(outNE->x - 0.5) < 0.01);
    QVERIFY(std::fabs(outNE->y - 0.25) < 0.01);

    // 0° 30' S, 0° 15' W
    Coordinate cSW(-0.5, -0.25);
    w.EditCoordinates(&cSW);
    Coordinate *outSW = w.returnCoord();
    QVERIFY(std::fabs(outSW->x - (-0.5)) < 0.01);
    QVERIFY(std::fabs(outSW->y - (-0.25)) < 0.01);
}

void TestGbCoordinates::lonseg_emitsEditDone()
{
    gbcoordinates w;
    auto *lonseg = w.findChild<QLineEdit*>("lonseg");
    QVERIFY(lonseg != nullptr);
    QSignalSpy spy(&w, SIGNAL(editDone()));
    lonseg->setText("12.3");
    QVERIFY(spy.count() >= 1);
}

void TestGbCoordinates::dialogs_constructCleanly()
{
    pointDialog pd;
    QVERIFY(pd.pi != nullptr);

    Coordinate c(-23.5, -46.6);
    c.name = "P";
    pointDialog pdEdit(nullptr, &c, QIcon());
    QVERIFY(pdEdit.pi != nullptr);

    beamDialog bd;
    QVERIFY(bd.bi != nullptr);

    qtbeamitem bi;
    bi.alcance = 10.0;
    bi.bm->daz = 45.0;
    beamDialog bdEdit(nullptr, &bi);
    QVERIFY(bdEdit.bi == &bi);

    circleDialog cd;
    QVERIFY(cd.ci != nullptr);

    qtcircleitem ci;
    ci.radius = 2.0;
    ci.points = 12;
    ci.azimute = 0.0;
    ci.abertura = 360.0;
    ci.tipoSelect = 0;
    circleDialog cdEdit(nullptr, &ci);
    QVERIFY(cdEdit.ci == &ci);

    configDialog cfg;
    QVERIFY(cfg.isModal() == false);

    aboutDialog about;
    QVERIFY(about.isModal() == false);
}

QTEST_MAIN(TestGbCoordinates)
#include "tst_gbcoordinates.moc"
