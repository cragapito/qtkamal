#include <QtTest/QtTest>
#include <QTemporaryDir>
#include <QFile>

#include "utils/qxmlputget.h"

class TestQXmlPutGet : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir tmpDir;

private slots:
    void initTestCase();
    void putAndGet_primitives();
    void putAndGet_attributes();
    void putAndGet_vectorsAndContainers();
    void descendRiseAndRestricted();
    void saveAndLoad_roundTrip();
    void load_invalidAndMissingFiles();
    void findNext_iteratesSiblings();
};

void TestQXmlPutGet::initTestCase()
{
    QVERIFY(tmpDir.isValid());
}

void TestQXmlPutGet::putAndGet_primitives()
{
    QXmlPut xmlPut("root");
    xmlPut.putString("name", "QtKamal");
    xmlPut.putInt("count", 42);
    xmlPut.putDouble("ratio", 3.14159);
    xmlPut.putBool("active", true, QXmlPutGet::bfTrueFalse);
    xmlPut.putBool("flag", false, QXmlPutGet::bfYesNo);
    xmlPut.putBool("bit", true, QXmlPutGet::bf10);
    xmlPut.putSingleTag("empty");
    xmlPut.putComment("comentario");

    QXmlGet xmlGet(xmlPut);
    QVERIFY(xmlGet.find("name"));
    QCOMPARE(xmlGet.getString(), QString("QtKamal"));
    QVERIFY(xmlGet.find("count"));
    QCOMPARE(xmlGet.getInt(), 42);
    QVERIFY(xmlGet.find("ratio"));
    QVERIFY(std::fabs(xmlGet.getDouble() - 3.14159) < 1e-5);
    QVERIFY(xmlGet.find("active"));
    QCOMPARE(xmlGet.getBool(false, QXmlPutGet::bfTrueFalse), true);
    QVERIFY(xmlGet.find("flag"));
    QCOMPARE(xmlGet.getBool(true, QXmlPutGet::bfYesNo), false);
    QVERIFY(xmlGet.find("bit"));
    QCOMPARE(xmlGet.getBool(false, QXmlPutGet::bf10), true);
    QVERIFY(xmlGet.find("empty"));
    QVERIFY(!xmlGet.find("nao_existe"));
}

void TestQXmlPutGet::putAndGet_attributes()
{
    QXmlPut xmlPut("MultiGeometry");
    xmlPut.putSingleTag("Point");
    xmlPut.setAttributeString("id", "p1");
    xmlPut.setAttributeInt("tipo", 1);
    xmlPut.setAttributeDouble("alcance", 12.5);
    xmlPut.setAttributeBool("visivel", true, QXmlPutGet::bfTrueFalse);

    QXmlGet xmlGet(xmlPut);
    QVERIFY(xmlGet.find("Point"));
    QVERIFY(xmlGet.hasAttribute("id"));
    QVERIFY(!xmlGet.hasAttribute("inexistente"));
    QCOMPARE(xmlGet.getAttributeString("id"), QString("p1"));
    QCOMPARE(xmlGet.getAttributeInt("tipo"), 1);
    QCOMPARE(xmlGet.getAttributeDouble("alcance"), 12.5);
    QCOMPARE(xmlGet.getAttributeBool("visivel"), true);
    QCOMPARE(xmlGet.getAttributeString("inexistente", "padrao"), QString("padrao"));
}

void TestQXmlPutGet::putAndGet_vectorsAndContainers()
{
    QXmlPut xmlPut("root");
    QStringList sl = {"a", "b", "c"};
    QVector<int> iv = {1, 2, 3};
    QVector<double> dv = {1.5, 2.5};
    xmlPut.putStringList("strings", sl);
    xmlPut.putIntVector("ints", iv);
    xmlPut.putDoubleVector("doubles", dv);

    QXmlGet xmlGet(xmlPut);
    QVERIFY(xmlGet.find("strings"));
    QCOMPARE(xmlGet.getStringList(), sl);
    QVERIFY(xmlGet.find("ints"));
    QCOMPARE(xmlGet.getIntVector(), iv);
    QVERIFY(xmlGet.find("doubles"));
    QCOMPARE(xmlGet.getDoubleVector(), dv);
}

void TestQXmlPutGet::descendRiseAndRestricted()
{
    QXmlPut xmlPut("kml");
    xmlPut.descend("Document");
    xmlPut.putString("name", "Doc1");
    xmlPut.descend("Placemark");
    xmlPut.putString("name", "PM1");
    QVERIFY(xmlPut.rise());
    QVERIFY(xmlPut.rise());

    QXmlGet xmlGet(xmlPut);
    QVERIFY(xmlGet.find("Document"));
    xmlGet.descend();
    QXmlGet doc = xmlGet.restricted();
    QVERIFY(doc.find("name"));
    QCOMPARE(doc.getString(), QString("Doc1"));
    QVERIFY(doc.findAndDescend("Placemark"));
    QVERIFY(doc.find("name"));
    QCOMPARE(doc.getString(), QString("PM1"));
    QVERIFY(doc.rise());
    // Não deve subir além do barrier node de Document
    QVERIFY(!doc.rise());
}

void TestQXmlPutGet::saveAndLoad_roundTrip()
{
    QString path = tmpDir.filePath("roundtrip.xml");
    QXmlPut xmlPut("kml");
    xmlPut.descend("Document");
    xmlPut.putString("name", "RoundTrip");
    QVERIFY(xmlPut.save(path));
    QVERIFY(QFile::exists(path));

    QXmlGet xmlGet;
    QVERIFY(xmlGet.load(path));
    QVERIFY(xmlGet.findAndDescend("Document"));
    QVERIFY(xmlGet.find("name"));
    QCOMPARE(xmlGet.getString(), QString("RoundTrip"));
}

void TestQXmlPutGet::load_invalidAndMissingFiles()
{
    QXmlGet xmlGet;
    QString errMsg;
    QVERIFY(!xmlGet.load(tmpDir.filePath("nao_existe.xml"), &errMsg));
    QVERIFY(!xmlGet.fromString("<broken><xml", &errMsg));
    QVERIFY(!errMsg.isEmpty());
}

void TestQXmlPutGet::findNext_iteratesSiblings()
{
    QXmlGet xmlGet;
    QVERIFY(xmlGet.fromString("<root><item id='1'/><item id='2'/><item id='3'/></root>"));
    QCOMPARE(xmlGet.childCount("item"), 3);

    int count = 0;
    while (xmlGet.findNext("item")) {
        count++;
        QCOMPARE(xmlGet.getAttributeInt("id"), count);
    }
    QCOMPARE(count, 3);
}

QTEST_APPLESS_MAIN(TestQXmlPutGet)
#include "tst_qxmlputget.moc"
