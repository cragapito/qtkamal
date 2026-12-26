#include <QtTest/QtTest>
#include <cmath>
#include <sstream>

#include "src/Geo/Coordinate.h"
#include "src/Geo/Beam.h"

class TestGeo : public QObject
{
    Q_OBJECT

private slots:
    // --- Coordinate ---
    void coord_defaultConstructor();
    void coord_decimalConstructor();
    void coord_gmsConstructor_southWest();
    void coord_gmsConstructor_northEast();
    void coord_setGMS_zeroDegrees_bug();
    void coord_haversine_zero();
    void coord_haversine_knownCities();
    void coord_haversine_oneDegreeLat();
    void coord_haversine_symmetry();
    void coord_streamOperator();

    // --- Beam ---
    void beam_defaultConstructor();
    void beam_sourceConstructor();
    void beam_proj_cardinalDirections_data();
    void beam_proj_cardinalDirections();
    void beam_proj_distanceMatchesHaversine();
    void beam_azimute_withoutScope();
    void beam_azimute_roundTrip();
    void beam_proj_eastWestOnEquator_checkStraight();
    void beam_subclasses_construct();
    void beam_streamOperator();

    // --- Template para dados reais ---
    void template_realCoordinatesAndBearings();
};

void TestGeo::coord_defaultConstructor()
{
    Coordinate c;
    QCOMPARE(c.x, 0.0);
    QCOMPARE(c.y, 0.0);
    QVERIFY(c.name.empty());
}

void TestGeo::coord_decimalConstructor()
{
    // Convenção do projeto: x = latitude, y = longitude
    Coordinate c(-23.550520, -46.633308);
    QCOMPARE(c.x, -23.550520);
    QCOMPARE(c.y, -46.633308);
}

void TestGeo::coord_gmsConstructor_southWest()
{
    // -23° 33' 01.872" , -46° 37' 59.9088" (aprox. São Paulo)
    Coordinate c(-23, 33, 1.872, -46, 37, 59.9088);
    QVERIFY(std::fabs(c.x - (-23.550520)) < 1e-6);
    QVERIFY(std::fabs(c.y - (-46.633308)) < 1e-6);
}

void TestGeo::coord_gmsConstructor_northEast()
{
    Coordinate c(40, 26, 46.0, 79, 58, 56.0);
    double expLat = 40.0 + 26.0 / 60.0 + 46.0 / 3600.0;
    double expLon = 79.0 + 58.0 / 60.0 + 56.0 / 3600.0;
    QVERIFY(std::fabs(c.x - expLat) < 1e-9);
    QVERIFY(std::fabs(c.y - expLon) < 1e-9);
}

void TestGeo::coord_setGMS_zeroDegrees_bug()
{
    // DEFEITO CONHECIDO em src/Geo/Coordinate.cpp:22-28:
    // Usa (lat_gr > 0 ? ... : ...) em vez de >= 0 / sinal explícito.
    // Para 0° 30' 0" norte/leste, retorna -0.5° em vez de +0.5°!
    Coordinate c;
    c.setGMS(0, 30, 0.0, 0, 15, 0.0);

    QEXPECT_FAIL("", "DEFEITO em Coordinate::setGMS: lat_gr==0 cai no ramo negativo", Continue);
    QVERIFY(std::fabs(c.x - 0.5) < 1e-9);
    QEXPECT_FAIL("", "DEFEITO em Coordinate::setGMS: lon_gr==0 cai no ramo negativo", Continue);
    QVERIFY(std::fabs(c.y - 0.25) < 1e-9);
}

void TestGeo::coord_haversine_zero()
{
    Coordinate sp(-23.550520, -46.633308);
    QVERIFY(std::fabs(sp - sp) < 1e-9);
}

void TestGeo::coord_haversine_knownCities()
{
    // São Paulo -> Rio de Janeiro (~357-361 km na aproximação esférica WGS-84)
    Coordinate sp(-23.550520, -46.633308);
    Coordinate rj(-22.906847, -43.172896);
    double d = sp - rj;
    QVERIFY2(d > 355.0 && d < 363.0, qPrintable(QString("dist SP-RJ = %1 km").arg(d)));
}

void TestGeo::coord_haversine_oneDegreeLat()
{
    Coordinate a(0.0, 0.0);
    Coordinate b(1.0, 0.0);
    double d = a - b;
    double expected = magic; // (2 * PI * 6378.137) / 360 ≈ 111.31949 km
    QVERIFY(std::fabs(d - expected) < 1e-6);
}

void TestGeo::coord_haversine_symmetry()
{
    Coordinate a(-15.779720, -47.929720);
    Coordinate b(-25.428954, -49.267137);
    QVERIFY(std::fabs((a - b) - (b - a)) < 1e-9);
}

void TestGeo::coord_streamOperator()
{
    Coordinate sp(-23.550520, -46.633308);
    std::ostringstream oss;
    oss << &sp;
    QString out = QString::fromStdString(oss.str());
    QVERIFY(out.contains("-23"));
    QVERIFY(out.contains("-46"));
}

void TestGeo::beam_defaultConstructor()
{
    Beam b;
    QVERIFY(b.source != nullptr);
    QVERIFY(b.name == &b.source->name);
    QVERIFY(b.scope == nullptr);
    delete b.source; // Beam::~Beam não libera source
}

void TestGeo::beam_sourceConstructor()
{
    Coordinate src(-23.5, -46.6);
    src.name = "EST-01";
    Beam b(src);
    QCOMPARE(b.source, &src);
    QCOMPARE(*b.name, std::string("EST-01"));
    QVERIFY(b.scope == nullptr);
}

void TestGeo::beam_proj_cardinalDirections_data()
{
    QTest::addColumn<double>("azimuth");
    QTest::addColumn<double>("km");
    QTest::addColumn<int>("latSign"); // +1 norte, -1 sul, 0 igual
    QTest::addColumn<int>("lonSign"); // +1 leste, -1 oeste, 0 igual

    QTest::newRow("norte_0")   << 0.0   << 10.0 <<  1 <<  0;
    QTest::newRow("leste_90")  << 90.0  << 10.0 <<  0 <<  1;
    QTest::newRow("sul_180")   << 180.0 << 10.0 << -1 <<  0;
    QTest::newRow("oeste_270") << 270.0 << 10.0 <<  0 << -1;
}

void TestGeo::beam_proj_cardinalDirections()
{
    QFETCH(double, azimuth);
    QFETCH(double, km);
    QFETCH(int, latSign);
    QFETCH(int, lonSign);

    Coordinate src(-23.550520, -46.633308);
    Beam b(src);
    b.daz = azimuth;
    b.proj(km);

    QVERIFY(b.scope != nullptr);
    if (latSign > 0) QVERIFY(b.scope->x > src.x);
    if (latSign < 0) QVERIFY(b.scope->x < src.x);
    if (lonSign > 0) QVERIFY(b.scope->y > src.y);
    if (lonSign < 0) QVERIFY(b.scope->y < src.y);

    delete b.scope;
}

void TestGeo::beam_proj_distanceMatchesHaversine()
{
    Coordinate src(-23.550520, -46.633308);
    Beam b(src);
    b.daz = 37.5;
    double targetKm = 25.0;
    b.proj(targetKm);

    double actualKm = src - *b.scope;
    QVERIFY2(std::fabs(actualKm - targetKm) < 1e-4,
             qPrintable(QString("esperado=%1 obtido=%2").arg(targetKm).arg(actualKm)));

    delete b.scope;
}

void TestGeo::beam_azimute_withoutScope()
{
    Coordinate src(-23.5, -46.6);
    Beam b(src);
    b.daz = 123.4;
    QCOMPARE(b.azimute(), 123.4);
}

void TestGeo::beam_azimute_roundTrip()
{
    Coordinate src(-23.550520, -46.633308);
    Beam b(src);
    for (double az : {0.0, 45.0, 90.0, 135.0, 180.0, 225.0, 270.0, 315.0, 359.0}) {
        b.daz = az;
        b.proj(15.0);
        double back = b.azimute();
        double diff = std::fabs(back - az);
        if (diff > 180.0) diff = 360.0 - diff;
        QVERIFY2(diff < 0.05,
                 qPrintable(QString("az=%1 back=%2 diff=%3").arg(az).arg(back).arg(diff)));
        delete b.scope;
        b.scope = nullptr;
    }
}

void TestGeo::beam_proj_eastWestOnEquator_checkStraight()
{
    // No equador, projeção exata a 90° mantém lat == 0 -> Straight::define divide por 0
    Coordinate src(0.0, 0.0);
    Beam b(src);
    b.daz = 90.0;
    b.proj(10.0);

    QVERIFY(std::isfinite(b.a));
    QVERIFY(std::isfinite(b.b));
    QVERIFY(std::isfinite(b.c));
    delete b.scope;
}

void TestGeo::beam_subclasses_construct()
{
    Coordinate src(-23.5, -46.6);
    ErmBeam erm(src);
    ManBeam man(src);
    CirBeam cir(src);
    cir.sync_base(); // no-op
    QCOMPARE(cir.points, 100.0);
    QCOMPARE(erm.source, &src);
    QCOMPARE(man.source, &src);
}

void TestGeo::beam_streamOperator()
{
    Coordinate src(-23.5, -46.6);
    Beam b(src);
    b.daz = 42.0;
    std::ostringstream oss;
    oss << &b;
    QString out = QString::fromStdString(oss.str());
    QVERIFY(out.contains("->"));
    QVERIFY(out.contains("42"));
}

void TestGeo::template_realCoordinatesAndBearings()
{
    // TEMPLATE: substitua pelos seus dados reais de estação / azimute / alcance
    Coordinate estacao(-23.550520, -46.633308); // TODO_LAT_EST, TODO_LON_EST
    Beam feixe(estacao);
    feixe.daz = 45.0;        // TODO_AZIMUTE_REAL
    double alcanceKm = 12.0; // TODO_ALCANCE_REAL_KM
    feixe.proj(alcanceKm);
    QVERIFY(std::fabs((estacao - *feixe.scope) - alcanceKm) < 1e-3);
    delete feixe.scope;
}

QTEST_APPLESS_MAIN(TestGeo)
#include "tst_geo.moc"
