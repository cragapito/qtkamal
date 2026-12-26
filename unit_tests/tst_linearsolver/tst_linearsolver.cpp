#include <QtTest/QtTest>
#include <cmath>
#include <vector>

#include "src/Calc/LinearSolver.h"
#include "src/Geo/Beam.h"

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
    void solve_insufficientData_note();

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

void TestLinearSolver::solve_insufficientData_note()
{
    // DEFEITO CONHECIDO em src/Calc/LinearSolver.cpp:7-8 e 77-82:
    // Se v.size() < 2, `sto`, `m`, `b`, `m_res`, `res` ficam NÃO INICIALIZADOS,
    // causando comportamento indefinido / segfault em solve() e no destrutor (~LinearSolver).
    // Também se solve() NÃO for chamado, `m_res` não é inicializado e gsl_vector_free(m_res) falha.
    QSKIP("Evita segfault: LinearSolver(v) com v.size()<2 deixa ponteiros GSL não inicializados");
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
