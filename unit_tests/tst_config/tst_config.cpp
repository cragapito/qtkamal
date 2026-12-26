#include <QtTest/QtTest>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include "utils/config.h"

class TestConfig : public QObject
{
    Q_OBJECT

private:
    QString origDir;
    QTemporaryDir tmpDir;

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();

    void defaults_whenNoIniFile();
    void saveAndReload_persistsValues();
    void reset_removesIniFile();
    void reset_inMemoryFields_bug();
};

void TestConfig::initTestCase()
{
    origDir = QDir::currentPath();
    QVERIFY(tmpDir.isValid());
    QVERIFY(QDir::setCurrent(tmpDir.path()));
}

void TestConfig::cleanupTestCase()
{
    QDir::setCurrent(origDir);
}

void TestConfig::init()
{
    QFile::remove("qtkamal.ini");
}

void TestConfig::defaults_whenNoIniFile()
{
    config c;
    QCOMPARE(c.beam_reach,   5.0);
    QCOMPARE(c.beam_azimuth, 0.0);
    QCOMPARE(c.circ_radius,  0.3);
    QCOMPARE(c.circ_points,  100.0);
    QCOMPARE(c.circ_opening, 10.0);
    QCOMPARE(c.gattack,      10.0);
    QCOMPARE(c.gproj,        10.0);
}

void TestConfig::saveAndReload_persistsValues()
{
    {
        config c;
        c.beam_reach   = 18.5;
        c.beam_azimuth = 123.4;
        c.circ_radius  = 2.75;
        c.circ_points  = 64.0;
        c.circ_opening = 35.0;
        c.gattack      = 7.5;
        c.gproj        = 22.0;
        c.save();
    }

    QVERIFY(QFile::exists("qtkamal.ini"));

    config loaded;
    QCOMPARE(loaded.beam_reach,   18.5);
    QCOMPARE(loaded.beam_azimuth, 123.4);
    QCOMPARE(loaded.circ_radius,  2.75);
    QCOMPARE(loaded.circ_points,  64.0);
    QCOMPARE(loaded.circ_opening, 35.0);
    QCOMPARE(loaded.gattack,      7.5);
    QCOMPARE(loaded.gproj,        22.0);
}

void TestConfig::reset_removesIniFile()
{
    config c;
    c.beam_reach = 99.0;
    c.save();
    QVERIFY(QFile::exists("qtkamal.ini"));

    c.reset();

    config after;
    QCOMPARE(after.beam_reach, 5.0);
    QCOMPARE(after.circ_points, 100.0);
}

void TestConfig::reset_inMemoryFields_bug()
{
    // DEFEITO CONHECIDO / comportamento em utils/config.cpp:56-60:
    // reset() apaga o qtkamal.ini, mas NÃO redefine os atributos em memória do objeto atual.
    config c;
    c.beam_reach = 42.0;
    c.save();
    c.reset();

    QEXPECT_FAIL("", "config::reset() limpa o INI, mas não reseta atributos em memória", Continue);
    QCOMPARE(c.beam_reach, 5.0);
}

QTEST_APPLESS_MAIN(TestConfig)
#include "tst_config.moc"
