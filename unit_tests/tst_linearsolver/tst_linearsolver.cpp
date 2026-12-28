#include <QtTest/QtTest>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

#include "src/Calc/LinearSolver.h"
#include "src/Geo/Beam.h"

namespace {
class StraightProbe : public Straight {
public:
    StraightProbe(double a, double b, double c) : Straight(a, b, c) {}
};
}

class TestLinearSolver : public QObject
{
    Q_OBJECT

private slots:
    void solve_twoOrthogonalLines();
    void solve_twoDiagonalLines();
    void solve_threeLinesConsistent();
    void solve_threeLinesOverdeterminedWithNoise();
    void solve_twoBeamsIntersecting();
    void getters_returnFormattedStrings();
    void getters_beforeSolve_safe();
    void solve_insufficientData_throws();
    void solve_filtersDegenerateAndInvalidLines();
    void solve_parallelLines_throws_data();
    void solve_parallelLines_throws();
    void solve_unnormalizedScaleInvariant();

    // Template para dados reais
    void template_realTriangulation();
};

void TestLinearSolver::solve_twoOrthogonalLines()
{
    // Reta 1: y = 3 (passa por (0,3), ângulo 0°)
    // Reta 2: x = 2 (passa por (2,0), ângulo 90°)
    Straight s1(Point(0.0, 3.0), 0.0);
    Straight s2(Point(2.0, 0.0), 90.0);
    std::vector<Straight*> v = { &s1, &s2 };

    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY2(std::fabs(res->x - 2.0) < 1e-6, qPrintable(QString::number(res->x)));
    QVERIFY2(std::fabs(res->y - 3.0) < 1e-6, qPrintable(QString::number(res->y)));
    delete res;
}

void TestLinearSolver::solve_twoDiagonalLines()
{
    // y = x e y = -x + 4 -> interseção em (2, 2)
    Straight s1(Point(0.0, 0.0), Point(1.0, 1.0));
    Straight s2(Point(0.0, 4.0), Point(4.0, 0.0));
    std::vector<Straight*> v = { &s1, &s2 };

    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY(std::fabs(res->x - 2.0) < 1e-6);
    QVERIFY(std::fabs(res->y - 2.0) < 1e-6);
    delete res;
}

void TestLinearSolver::solve_threeLinesConsistent()
{
    // Todas passam por (5, -2)
    Straight s1(Point(5.0, -2.0), 15.0);
    Straight s2(Point(5.0, -2.0), 75.0);
    Straight s3(Point(5.0, -2.0), 135.0);
    std::vector<Straight*> v = { &s1, &s2, &s3 };

    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY(std::fabs(res->x - 5.0) < 1e-6);
    QVERIFY(std::fabs(res->y - (-2.0)) < 1e-6);
    delete res;
}

void TestLinearSolver::solve_threeLinesOverdeterminedWithNoise()
{
    // Pequeno ruído em torno de (10, 10)
    Straight s1(Point(10.0, 10.1), 10.0);
    Straight s2(Point(9.9,  10.0), 80.0);
    Straight s3(Point(10.1, 9.9),  140.0);
    std::vector<Straight*> v = { &s1, &s2, &s3 };

    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY(std::fabs(res->x - 10.0) < 0.3);
    QVERIFY(std::fabs(res->y - 10.0) < 0.3);

    QString residual = QString::fromStdString(ls.getResidual());
    QVERIFY(residual.contains("Residual"));
    delete res;
}

void TestLinearSolver::solve_twoBeamsIntersecting()
{
    // Alvo simulado em (-23.50, -46.60)
    Coordinate target(-23.50, -46.60);
    Coordinate est1(-23.55, -46.65);
    Coordinate est2(-23.55, -46.55);

    Beam b1(est1);
    b1.scope = &target;
    b1.daz = b1.azimute();
    b1.scope = nullptr;
    b1.proj(15.0);

    Beam b2(est2);
    b2.scope = &target;
    b2.daz = b2.azimute();
    b2.scope = nullptr;
    b2.proj(15.0);

    std::vector<Straight*> v = { static_cast<Straight*>(&b1), static_cast<Straight*>(&b2) };
    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY2(std::fabs(res->x - target.x) < 0.01, qPrintable(QString::number(res->x)));
    QVERIFY2(std::fabs(res->y - target.y) < 0.01, qPrintable(QString::number(res->y)));

    delete res;
    delete b1.scope;
    delete b2.scope;
}

void TestLinearSolver::getters_returnFormattedStrings()
{
    Straight s1(Point(0.0, 0.0), 30.0);
    Straight s2(Point(1.0, 2.0), 120.0);
    std::vector<Straight*> v = { &s1, &s2 };

    LinearSolver ls(v);
    // Nota: chamar getIncognitas() ANTES de solve(), pois QR_decomp sobrescreve `m`!
    QString inc = QString::fromStdString(ls.getIncognitas());
    QString ind = QString::fromStdString(ls.getIndependentes());
    QVERIFY(inc.contains("Inc"));
    QVERIFY(ind.contains("Indep")); // Grafia atual no fonte: "Indepententes"

    Point *res = ls.solve();
    QString residual = QString::fromStdString(ls.getResidual());
    QVERIFY(residual.contains("Residual"));
    delete res;
}

void TestLinearSolver::getters_beforeSolve_safe()
{
    Straight s1(Point(0.0, 0.0), 30.0);
    Straight s2(Point(1.0, 2.0), 120.0);
    std::vector<Straight*> v = { &s1, &s2 };

    LinearSolver ls(v);
    QString residual = QString::fromStdString(ls.getResidual());
    QVERIFY(residual.contains("Residual"));
}

void TestLinearSolver::solve_insufficientData_throws()
{
    Point p(2.0, 3.0);
    Straight valid1(p, 0.0);
    Straight degenerate1(p, p);
    Straight degenerate2(Point(0.0, 0.0), Point(0.0, 0.0));
    Straight nanLine(Point(std::numeric_limits<double>::quiet_NaN(), 0.0), 45.0);

    std::vector<Straight*> empty;
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(empty), std::invalid_argument);

    std::vector<Straight*> oneValid = { &valid1 };
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(oneValid), std::invalid_argument);

    std::vector<Straight*> twoDegenerate = { &degenerate1, &degenerate2 };
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(twoDegenerate), std::invalid_argument);

    std::vector<Straight*> oneValidOneDegenerate = { &valid1, &degenerate1 };
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(oneValidOneDegenerate), std::invalid_argument);

    std::vector<Straight*> oneValidOneNan = { &valid1, &nanLine };
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(oneValidOneNan), std::invalid_argument);

    std::vector<Straight*> oneValidOneNull = { &valid1, nullptr };
    QVERIFY_EXCEPTION_THROWN((void)LinearSolver(oneValidOneNull), std::invalid_argument);
}

void TestLinearSolver::solve_filtersDegenerateAndInvalidLines()
{
    Straight s1(Point(0.0, 3.0), 0.0);   // y = 3
    Straight s2(Point(2.0, 0.0), 90.0);  // x = 2
    Straight degenerate(Point(5.0, 5.0), Point(5.0, 5.0));
    Straight nanLine(Point(std::numeric_limits<double>::quiet_NaN(), 1.0), 30.0);
    StraightProbe inconsistentDeg(0.0, 0.0, 7.0);

    std::vector<Straight*> v = { nullptr, &degenerate, &s1, &nanLine, &inconsistentDeg, &s2 };
    LinearSolver ls(v);

    // Somente as 2 retas válidas devem permanecer no sistema
    QString ind = QString::fromStdString(ls.getIndependentes());
    QVERIFY(ind.contains("3"));
    QVERIFY(ind.contains("2"));

    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY2(std::fabs(res->x - 2.0) < 1e-6, qPrintable(QString::number(res->x)));
    QVERIFY2(std::fabs(res->y - 3.0) < 1e-6, qPrintable(QString::number(res->y)));
    delete res;
}

void TestLinearSolver::solve_parallelLines_throws_data()
{
    QTest::addColumn<double>("x1");
    QTest::addColumn<double>("y1");
    QTest::addColumn<double>("a1");
    QTest::addColumn<double>("x2");
    QTest::addColumn<double>("y2");
    QTest::addColumn<double>("a2");
    QTest::addColumn<bool>("addThirdParallel");
    QTest::addColumn<bool>("addDegenerate");

    QTest::newRow("horizontal_parallel")     << 0.0 << 1.0 <<  0.0 << 0.0 << 3.0 <<   0.0 << false << false;
    QTest::newRow("vertical_parallel")       << 2.0 << 0.0 << 90.0 << 5.0 << 0.0 <<  90.0 << false << false;
    QTest::newRow("diagonal_parallel")       << 0.0 << 0.0 << 45.0 << 0.0 << 2.0 <<  45.0 << false << false;
    QTest::newRow("antiparallel_0_180")      << 0.0 << 1.0 <<  0.0 << 0.0 << 3.0 << 180.0 << false << false;
    QTest::newRow("coincident")              << 1.0 << 1.0 << 30.0 << 1.0 << 1.0 <<  30.0 << false << false;
    QTest::newRow("three_parallel")          << 0.0 << 0.0 << 60.0 << 1.0 << 0.0 <<  60.0 << true  << false;
    QTest::newRow("parallel_with_degenerate")<< 0.0 << 1.0 <<  0.0 << 0.0 << 4.0 <<   0.0 << false << true;
    QTest::newRow("nearly_parallel_1e-8deg") << 0.0 << 0.0 << 45.0 << 0.0 << 1.0 <<  45.0 + 1e-8 << false << false;
}

void TestLinearSolver::solve_parallelLines_throws()
{
    QFETCH(double, x1);
    QFETCH(double, y1);
    QFETCH(double, a1);
    QFETCH(double, x2);
    QFETCH(double, y2);
    QFETCH(double, a2);
    QFETCH(bool, addThirdParallel);
    QFETCH(bool, addDegenerate);

    Straight s1(Point(x1, y1), a1);
    Straight s2(Point(x2, y2), a2);
    Straight s3(Point(2.0, -1.0), a1);
    Straight deg(Point(3.0, 3.0), Point(3.0, 3.0));

    std::vector<Straight*> v = { &s1, &s2 };
    if (addThirdParallel) v.push_back(&s3);
    if (addDegenerate) v.push_back(&deg);

    LinearSolver ls(v);
    QVERIFY_EXCEPTION_THROWN(ls.solve(), std::invalid_argument);
}

void TestLinearSolver::solve_unnormalizedScaleInvariant()
{
    // x = 2 e y = 3 com escalas diferindo em 20 ordens de grandeza
    StraightProbe s1(1e10, 0.0, -2e10);
    StraightProbe s2(0.0, 1e-10, -3e-10);
    std::vector<Straight*> v = { &s1, &s2 };

    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY2(std::fabs(res->x - 2.0) < 1e-6, qPrintable(QString::number(res->x)));
    QVERIFY2(std::fabs(res->y - 3.0) < 1e-6, qPrintable(QString::number(res->y)));
    delete res;
}

void TestLinearSolver::template_realTriangulation()
{
    // TEMPLATE: substitua pelas estações e azimutes reais
    Coordinate estA(-23.550520, -46.633308); // TODO_EST_A
    Coordinate estB(-23.600000, -46.580000); // TODO_EST_B

    Beam beamA(estA);
    beamA.daz = 45.0; // TODO_AZ_A
    beamA.proj(20.0);

    Beam beamB(estB);
    beamB.daz = 315.0; // TODO_AZ_B
    beamB.proj(20.0);

    std::vector<Straight*> v = { &beamA, &beamB };
    LinearSolver ls(v);
    Point *res = ls.solve();
    QVERIFY(res != nullptr);
    QVERIFY(std::isfinite(res->x) && std::isfinite(res->y));

    delete res;
    delete beamA.scope;
    delete beamB.scope;
}

QTEST_APPLESS_MAIN(TestLinearSolver)
#include "tst_linearsolver.moc"
