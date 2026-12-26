#include <QtTest/QtTest>
#include <cmath>
#include <sstream>

#include "src/base/Point.h"
#include "src/base/Straight.h"

class TestBase : public QObject
{
    Q_OBJECT

private slots:
    // --- Point ---
    void point_defaultConstructor();
    void point_parameterizedConstructor();
    void point_distance_sameQuadrant();
    void point_distance_zero();
    void point_distance_oppositeSigns_bug();
    void point_streamOperator();

    // --- Straight ---
    void straight_fromPointAndAngle_data();
    void straight_fromPointAndAngle();
    void straight_fromTwoPoints();
    void straight_fromTwoPoints_vertical();
    void straight_fromTwoPoints_identical_bug();
    void straight_streamOperator();

    // --- Template para dados reais ---
    void template_realData();
};

void TestBase::point_defaultConstructor()
{
    Point p;
    QCOMPARE(p.x, 0.0);
    QCOMPARE(p.y, 0.0);
}

void TestBase::point_parameterizedConstructor()
{
    Point p(-23.550520, -46.633308);
    QCOMPARE(p.x, -23.550520);
    QCOMPARE(p.y, -46.633308);
}

void TestBase::point_distance_sameQuadrant()
{
    Point a(0.0, 0.0);
    Point b(3.0, 4.0);
    QCOMPARE(a - b, 5.0);
    QCOMPARE(b - a, 5.0);

    Point c(-1.0, -2.0);
    Point d(-4.0, -6.0);
    QCOMPARE(c - d, 5.0);
}

void TestBase::point_distance_zero()
{
    Point a(12.34, -56.78);
    QCOMPARE(a - a, 0.0);
}

void TestBase::point_distance_oppositeSigns_bug()
{
    // DEFEITO CONHECIDO em src/base/Point.cpp:15:
    // Usa fabs(b.x) - fabs(this->x) em vez de (b.x - this->x),
    // fazendo pontos simétricos em relação à origem terem distância 0.
    Point a(-1.0, 0.0);
    Point b( 1.0, 0.0);
    double d = a - b;
    QEXPECT_FAIL("", "DEFEITO em Point::operator-: usa fabs(b.x)-fabs(this->x)", Continue);
    QCOMPARE(d, 2.0);
}

void TestBase::point_streamOperator()
{
    Point p(1.5, -2.25);
    std::ostringstream oss;
    oss << &p;
    QVERIFY(QString::fromStdString(oss.str()).contains("1.5"));
    QVERIFY(QString::fromStdString(oss.str()).contains("-2.25"));
}

void TestBase::straight_fromPointAndAngle_data()
{
    QTest::addColumn<double>("px");
    QTest::addColumn<double>("py");
    QTest::addColumn<double>("angleDeg");

    QTest::newRow("horizontal_0deg")   << 1.0 << 2.0  << 0.0;
    QTest::newRow("diagonal_45deg")    << 0.0 << 0.0  << 45.0;
    QTest::newRow("vertical_90deg")    << 3.0 << -1.0 << 90.0;
    QTest::newRow("negative_-30deg")   << -2.0 << 5.0 << -30.0;
    QTest::newRow("obtuse_135deg")     << 4.0 << 4.0  << 135.0;
}

void TestBase::straight_fromPointAndAngle()
{
    QFETCH(double, px);
    QFETCH(double, py);
    QFETCH(double, angleDeg);

    Point p(px, py);
    Straight s(p, angleDeg);

    // O ponto base deve satisfazer a.x + b.y + c = 0
    double eval = s.a * px + s.b * py + s.c;
    QVERIFY2(std::fabs(eval) < 1e-9, qPrintable(QString("resíduo = %1").arg(eval)));
}

void TestBase::straight_fromTwoPoints()
{
    Point A(1.0, 2.0);
    Point B(5.0, 10.0);
    Straight s(A, B);

    QVERIFY(std::fabs(s.a * A.x + s.b * A.y + s.c) < 1e-9);
    QVERIFY(std::fabs(s.a * B.x + s.b * B.y + s.c) < 1e-9);
}

void TestBase::straight_fromTwoPoints_vertical()
{
    // Reta vertical: B.x - A.x == 0 -> divisão por zero em Straight.cpp:32
    // No padrão IEEE 754 pode resultar em ±inf -> atan = ±pi/2.
    Point A(2.0, 1.0);
    Point B(2.0, 5.0);
    Straight s(A, B);

    QVERIFY(std::isfinite(s.a));
    QVERIFY(std::isfinite(s.b));
    QVERIFY(std::isfinite(s.c));
    QVERIFY(std::fabs(s.a * A.x + s.b * A.y + s.c) < 1e-9);
    QVERIFY(std::fabs(s.a * B.x + s.b * B.y + s.c) < 1e-9);
}

void TestBase::straight_fromTwoPoints_identical_bug()
{
    // DEFEITO CONHECIDO em src/base/Straight.cpp:32:
    // Pontos idênticos geram 0.0 / 0.0 = NaN sem validação.
    Point A(2.0, 3.0);
    Straight s(A, A);

    QEXPECT_FAIL("", "DEFEITO em Straight::define(A,B): 0/0 gera NaN quando A==B", Continue);
    QVERIFY(std::isfinite(s.a) && std::isfinite(s.b) && std::isfinite(s.c));
}

void TestBase::straight_streamOperator()
{
    Straight s(Point(0.0, 0.0), 45.0);
    std::ostringstream oss;
    oss << &s;
    QString out = QString::fromStdString(oss.str());
    QVERIFY(out.contains(".x + ("));
    QVERIFY(out.contains(".y + ("));
    QVERIFY(out.contains("= 0"));
}

void TestBase::template_realData()
{
    // TEMPLATE: substitua pelos seus pontos/retas reais
    // QSKIP("Template aguardando dados reais do usuário");
    Point origem(0.0, 0.0);     // TODO_LAT_1, TODO_LON_1
    Point destino(1.0, 1.0);    // TODO_LAT_2, TODO_LON_2
    Straight reta(origem, destino);
    QVERIFY(std::fabs(reta.a * origem.x + reta.b * origem.y + reta.c) < 1e-9);
}

QTEST_APPLESS_MAIN(TestBase)
#include "tst_base.moc"
