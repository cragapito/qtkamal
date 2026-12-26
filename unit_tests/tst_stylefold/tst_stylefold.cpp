#include <QtTest/QtTest>
#include <QTreeWidgetItem>

#include "utils/stylefold.h"

class TestStyleFold : public QObject
{
    Q_OBJECT

private slots:
    void constructor_registersInternalStyles();
    void isInternalStyle_checksKnownAndUnknown();
    void mappedLineWidth_decimalSeparator_bug();
    void setIconStyle_internalStyle_setsIcon();
    void setIconStyle_unknownStyle_doesNotCrash();
    void addStyle_duplicateIgnored();
    void addStyle_emptyUrl_registersPendingIcon();
    void addMappedStyle_mapsToExistingUrl();
    void solvePendingIcons_safeWhenEmpty();
};

void TestStyleFold::constructor_registersInternalStyles()
{
    styleFold sf;
    QVERIFY(sf.iconStyle.contains("sn_man"));
    QVERIFY(sf.iconStyle.contains("sn_erm"));
    QVERIFY(sf.iconStyle.contains("sn_cir"));
    QVERIFY(sf.iconStyle.contains("sn_place"));
    QVERIFY(sf.iconStyle.contains("sn_location"));

    QVERIFY(sf.mappedUrl.contains("sn_man"));
    QVERIFY(sf.mappedUrl.contains("sn_erm"));
    QVERIFY(sf.mappedUrl.contains("sn_cir"));
    QVERIFY(sf.mappedUrl.contains("sn_place"));
    QVERIFY(sf.mappedUrl.contains("sn_location"));

    QVERIFY(sf.mappedLineColor.contains("sn_man"));
    QVERIFY(sf.mappedLineColor.contains("sn_erm"));
    QVERIFY(sf.mappedLineColor.contains("sn_cir"));
    QVERIFY(sf.mappedLineWidth.contains("sn_man"));
    QVERIFY(sf.mappedLineWidth.contains("sn_erm"));
    QVERIFY(sf.mappedLineWidth.contains("sn_cir"));
    QVERIFY(sf.mappedPolyColor.contains("sn_cir"));
}

void TestStyleFold::isInternalStyle_checksKnownAndUnknown()
{
    styleFold sf;
    QVERIFY(sf.isInternalStyle("sn_man"));
    QVERIFY(sf.isInternalStyle("sn_erm"));
    QVERIFY(sf.isInternalStyle("sn_cir"));
    QVERIFY(sf.isInternalStyle("sn_place"));
    QVERIFY(sf.isInternalStyle("sn_location"));

    QVERIFY(!sf.isInternalStyle(""));
    QVERIFY(!sf.isInternalStyle("custom_style"));
    QVERIFY(!sf.isInternalStyle("SN_MAN"));
}

void TestStyleFold::mappedLineWidth_decimalSeparator_bug()
{
    // DEFEITO CONHECIDO em utils/stylefold.cpp:34:
    // Usa vírgula ("1,4") em vez de ponto ("1.4"), inválido no schema KML (xsd:float).
    styleFold sf;
    QEXPECT_FAIL("", "DEFEITO em styleFold::styleFold: largura sn_cir usa vírgula '1,4'", Continue);
    QCOMPARE(sf.mappedLineWidth.value("sn_cir"), QString("1.4"));
}

void TestStyleFold::setIconStyle_internalStyle_setsIcon()
{
    styleFold sf;
    QTreeWidgetItem item;
    sf.setIconStyle("sn_man", &item);
    QVERIFY(!item.icon(0).isNull());
}

void TestStyleFold::setIconStyle_unknownStyle_doesNotCrash()
{
    styleFold sf;
    QTreeWidgetItem item;
    sf.setIconStyle("nao_existe", &item);
    QVERIFY(item.icon(0).isNull());
}

void TestStyleFold::addStyle_duplicateIgnored()
{
    styleFold sf;
    QUrl original = sf.mappedUrl.value("sn_man");
    sf.addStyle("sn_man", QUrl("http://example.invalid/override.png"));
    QCOMPARE(sf.mappedUrl.value("sn_man"), original);
}

void TestStyleFold::addStyle_emptyUrl_registersPendingIcon()
{
    // Usa URL vazia para não disparar requisição de rede nos testes unitários
    styleFold sf;
    sf.addStyle("local_empty_style", QUrl());
    QVERIFY(sf.iconStyle.contains("local_empty_style"));
    QVERIFY(sf.mappedUrl.contains("local_empty_style"));

    QTreeWidgetItem item;
    sf.setIconStyle("local_empty_style", &item);
    QVERIFY(item.icon(0).isNull()); // fica em `pending`

    // Mesmo se resolver depois, garante que solvePendingIcons funciona sem erro
    QIcon fallback(":/icon/res/open-diamond.png");
    fallback.swap(*sf.iconStyle["local_empty_style"]);
    sf.solvePendingIcons();
    QVERIFY(!item.icon(0).isNull());
}

void TestStyleFold::addMappedStyle_mapsToExistingUrl()
{
    styleFold sf;
    sf.addStyle("base_empty", QUrl());
    sf.addMappedStyle("alias_style", "base_empty");
    QCOMPARE(sf.mappedStyle.value("alias_style"), QString("base_empty"));
    QVERIFY(sf.iconStyle.contains("alias_style"));

    // Chamada duplicada é ignorada
    sf.addMappedStyle("alias_style", "sn_man");
    QCOMPARE(sf.mappedStyle.value("alias_style"), QString("base_empty"));
}

void TestStyleFold::solvePendingIcons_safeWhenEmpty()
{
    styleFold sf;
    sf.solvePendingIcons();
    QVERIFY(true);
}

QTEST_MAIN(TestStyleFold)
#include "tst_stylefold.moc"
