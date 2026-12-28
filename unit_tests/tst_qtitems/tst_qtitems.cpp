#include <QtTest/QtTest>

#include "utils/qtpointitem.h"
#include "utils/qtbeamitem.h"
#include "utils/qtcircleitem.h"

class TestQtItems : public QObject
{
    Q_OBJECT

private slots:
    void pointItem_defaultsAndFlags();
    void pointItem_setText_syncsCoordinateName();
    void pointItem_setText_emptyBehavior();

    void beamItem_defaultsAndFlags();
    void beamItem_setText_syncsBeamName();
    void beamItem_types();

    void circleItem_defaultsAndFlags();
    void circleItem_setText_syncsCenterName();
    void circleItem_calc_fullCircle();
    void circleItem_calc_sector();
    void circleItem_calc_invalidPoints();

    void template_realCircleData();
};

void TestQtItems::pointItem_defaultsAndFlags()
{
    qtpointitem pi;
    QVERIFY(pi.pc != nullptr);
    QVERIFY(pi.flags() & Qt::ItemIsSelectable);
    QVERIFY(pi.flags() & Qt::ItemIsDragEnabled);
    QVERIFY(pi.flags() & Qt::ItemIsEnabled);
}

void TestQtItems::pointItem_setText_syncsCoordinateName()
{
    qtpointitem pi;
    pi.setText(0, "Alvo Teste");
    QCOMPARE(pi.text(0), QString("Alvo Teste"));
    QCOMPARE(QString::fromStdString(pi.pc->name), QString("Alvo Teste"));
}

void TestQtItems::pointItem_setText_emptyBehavior()
{
    qtpointitem pi;
    pi.setText(0, "Inicial");
    pi.setText(0, "");
    QCOMPARE(pi.text(0), QString(""));
    // setText não limpa pc->name quando texto é vazio (comportamento atual)
    QCOMPARE(QString::fromStdString(pi.pc->name), QString("Inicial"));
}

void TestQtItems::beamItem_defaultsAndFlags()
{
    qtbeamitem bi;
    QVERIFY(bi.bm != nullptr);
    QVERIFY(bi.flags() & Qt::ItemIsSelectable);
    QVERIFY(bi.flags() & Qt::ItemIsDragEnabled);
    QVERIFY(bi.flags() & Qt::ItemIsEnabled);
}

void TestQtItems::beamItem_setText_syncsBeamName()
{
    qtbeamitem bi;
    bi.setText(0, "Estacao SP");
    QCOMPARE(bi.text(0), QString("Estacao SP"));
    QCOMPARE(QString::fromStdString(*bi.bm->name), QString("Estacao SP"));
    QCOMPARE(QString::fromStdString(bi.bm->source->name), QString("Estacao SP"));
}

void TestQtItems::beamItem_types()
{
    qtbeamitem bi;
    bi.beamType = qtbeamitem::MAN;
    QCOMPARE(bi.beamType, qtbeamitem::MAN);
    bi.beamType = qtbeamitem::ERM;
    QCOMPARE(bi.beamType, qtbeamitem::ERM);
}

void TestQtItems::circleItem_defaultsAndFlags()
{
    qtcircleitem ci;
    QVERIFY(ci.center != nullptr);
    QVERIFY(ci.flags() & Qt::ItemIsSelectable);
    QVERIFY(ci.flags() & Qt::ItemIsDragEnabled);
    QVERIFY(ci.flags() & Qt::ItemIsEnabled);
}

void TestQtItems::circleItem_setText_syncsCenterName()
{
    qtcircleitem ci;
    ci.setText(0, "Zona A");
    QCOMPARE(ci.text(0), QString("Zona A"));
    QCOMPARE(QString::fromStdString(ci.center->name), QString("Zona A"));
}

void TestQtItems::circleItem_calc_fullCircle()
{
    qtcircleitem ci;
    ci.center->x = -23.550520;
    ci.center->y = -46.633308;
    ci.radius = 2.0;
    ci.points = 12;
    ci.azimute = 0.0;
    ci.abertura = 360.0;
    ci.tipoSelect = 0;

    ci.calc();
    QVERIFY(!ci.perimeter.isEmpty());

    QStringList coords = ci.perimeter.trimmed().split(' ', Qt::SkipEmptyParts);
    // Círculo fechado: points + 1 vértices
    QCOMPARE(coords.size(), 13);
    // Primeiro e último ponto coincidem aproximadamente
    QCOMPARE(coords.first(), coords.last());
}

void TestQtItems::circleItem_calc_sector()
{
    qtcircleitem ci;
    ci.center->x = -23.550520;
    ci.center->y = -46.633308;
    ci.radius = 5.0;
    ci.points = 10;
    ci.azimute = 90.0;
    ci.abertura = 30.0;
    ci.tipoSelect = 1;

    ci.calc();
    QVERIFY(!ci.perimeter.isEmpty());

    QStringList coords = ci.perimeter.trimmed().split(' ', Qt::SkipEmptyParts);
    QVERIFY(coords.size() >= 12); // centro + arco + centro
    // Setor começa e termina no centro
    QCOMPARE(coords.first(), coords.last());
    QVERIFY(coords.first().startsWith("-46.633308,-23.55052,0"));
}

void TestQtItems::circleItem_calc_invalidPoints()
{
    qtcircleitem ci;
    ci.center->x = -23.550520;
    ci.center->y = -46.633308;
    ci.radius = 2.0;
    ci.azimute = 0.0;
    ci.abertura = 360.0;

    ci.tipoSelect = 0;
    ci.points = 0.0;
    ci.calc();
    QVERIFY(ci.perimeter.isEmpty());

    ci.tipoSelect = 1;
    ci.points = -1.0;
    ci.calc();
    QVERIFY(ci.perimeter.isEmpty());
}

void TestQtItems::template_realCircleData()
{
    // TEMPLATE: substitua pelos dados reais de cobertura / incerteza
    qtcircleitem ci;
    ci.setText(0, "TODO_AREA_REAL");
    ci.center->x = -23.550520; // TODO_LAT
    ci.center->y = -46.633308; // TODO_LON
    ci.radius = 1.5;           // TODO_RAIO_KM
    ci.points = 36;            // TODO_PONTOS
    ci.azimute = 45.0;         // TODO_AZIMUTE
    ci.abertura = 20.0;        // TODO_ABERTURA
    ci.tipoSelect = 1;         // 0 = círculo, 1 = setor
    ci.calc();
    QVERIFY(!ci.perimeter.isEmpty());
}

QTEST_MAIN(TestQtItems)
#include "tst_qtitems.moc"
