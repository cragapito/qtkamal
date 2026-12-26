/********************************************************************************
** Form generated from reading UI file 'configdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGDIALOG_H
#define UI_CONFIGDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_configDialog
{
public:
    QTabWidget *tabWidget;
    QWidget *tab;
    QGroupBox *groupBox_2;
    QLabel *label_5;
    QLabel *label_6;
    QDoubleSpinBox *aazimute;
    QSpinBox *apoints;
    QLabel *label_7;
    QLabel *label_8;
    QDoubleSpinBox *aradius;
    QLabel *label_9;
    QGroupBox *groupBox_3;
    QLabel *label_15;
    QLabel *label_16;
    QDoubleSpinBox *gattack;
    QLabel *label_17;
    QSpinBox *gproj;
    QLabel *label_18;
    QGroupBox *groupBox_4;
    QDoubleSpinBox *fazimuth;
    QLabel *label_19;
    QLabel *label_20;
    QDoubleSpinBox *freach;
    QLabel *label_21;
    QLabel *label_22;
    QDialogButtonBox *buttonBox;
    QDialogButtonBox *reset;

    void setupUi(QDialog *configDialog)
    {
        if (configDialog->objectName().isEmpty())
            configDialog->setObjectName(QString::fromUtf8("configDialog"));
        configDialog->resize(593, 311);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(configDialog->sizePolicy().hasHeightForWidth());
        configDialog->setSizePolicy(sizePolicy);
        configDialog->setMinimumSize(QSize(593, 311));
        configDialog->setMaximumSize(QSize(593, 311));
        tabWidget = new QTabWidget(configDialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(10, 10, 575, 251));
        tabWidget->setMinimumSize(QSize(575, 0));
        tabWidget->setMaximumSize(QSize(575, 339));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        groupBox_2 = new QGroupBox(tab);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(20, 80, 531, 61));
        label_5 = new QLabel(groupBox_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(10, 30, 81, 21));
        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(140, 30, 59, 21));
        aazimute = new QDoubleSpinBox(groupBox_2);
        aazimute->setObjectName(QString::fromUtf8("aazimute"));
        aazimute->setGeometry(QRect(70, 30, 62, 24));
        aazimute->setFocusPolicy(Qt::StrongFocus);
        aazimute->setMaximum(360.000000000000000);
        apoints = new QSpinBox(groupBox_2);
        apoints->setObjectName(QString::fromUtf8("apoints"));
        apoints->setGeometry(QRect(230, 30, 62, 24));
        apoints->setFocusPolicy(Qt::StrongFocus);
        apoints->setMaximum(10000);
        apoints->setSingleStep(100);
        label_7 = new QLabel(groupBox_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(170, 30, 41, 21));
        label_8 = new QLabel(groupBox_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(450, 30, 59, 21));
        aradius = new QDoubleSpinBox(groupBox_2);
        aradius->setObjectName(QString::fromUtf8("aradius"));
        aradius->setGeometry(QRect(380, 30, 62, 24));
        aradius->setFocusPolicy(Qt::StrongFocus);
        aradius->setMaximum(10000.000000000000000);
        label_9 = new QLabel(groupBox_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(350, 30, 59, 21));
        label_9->setFocusPolicy(Qt::StrongFocus);
        groupBox_3 = new QGroupBox(tab);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        groupBox_3->setGeometry(QRect(20, 150, 531, 61));
        label_15 = new QLabel(groupBox_3);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(10, 30, 81, 21));
        label_16 = new QLabel(groupBox_3);
        label_16->setObjectName(QString::fromUtf8("label_16"));
        label_16->setGeometry(QRect(140, 30, 59, 21));
        gattack = new QDoubleSpinBox(groupBox_3);
        gattack->setObjectName(QString::fromUtf8("gattack"));
        gattack->setGeometry(QRect(70, 30, 62, 24));
        gattack->setFocusPolicy(Qt::StrongFocus);
        gattack->setMaximum(180.000000000000000);
        label_17 = new QLabel(groupBox_3);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(170, 30, 81, 21));
        gproj = new QSpinBox(groupBox_3);
        gproj->setObjectName(QString::fromUtf8("gproj"));
        gproj->setGeometry(QRect(230, 30, 62, 24));
        gproj->setFocusPolicy(Qt::StrongFocus);
        gproj->setMaximum(100);
        label_18 = new QLabel(groupBox_3);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setGeometry(QRect(300, 30, 59, 21));
        groupBox_4 = new QGroupBox(tab);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        groupBox_4->setGeometry(QRect(20, 10, 531, 61));
        fazimuth = new QDoubleSpinBox(groupBox_4);
        fazimuth->setObjectName(QString::fromUtf8("fazimuth"));
        fazimuth->setGeometry(QRect(70, 30, 62, 24));
        fazimuth->setFocusPolicy(Qt::StrongFocus);
        fazimuth->setMaximum(360.000000000000000);
        label_19 = new QLabel(groupBox_4);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setGeometry(QRect(10, 30, 81, 21));
        label_20 = new QLabel(groupBox_4);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setGeometry(QRect(170, 30, 51, 21));
        freach = new QDoubleSpinBox(groupBox_4);
        freach->setObjectName(QString::fromUtf8("freach"));
        freach->setGeometry(QRect(230, 30, 62, 24));
        freach->setFocusPolicy(Qt::StrongFocus);
        freach->setMaximum(10000.000000000000000);
        label_21 = new QLabel(groupBox_4);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setGeometry(QRect(140, 30, 59, 21));
        label_22 = new QLabel(groupBox_4);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setGeometry(QRect(300, 30, 59, 21));
        tabWidget->addTab(tab, QString());
        buttonBox = new QDialogButtonBox(configDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(410, 270, 171, 32));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Minimum);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(buttonBox->sizePolicy().hasHeightForWidth());
        buttonBox->setSizePolicy(sizePolicy1);
        buttonBox->setFocusPolicy(Qt::TabFocus);
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Save);
        reset = new QDialogButtonBox(configDialog);
        reset->setObjectName(QString::fromUtf8("reset"));
        reset->setGeometry(QRect(20, 270, 141, 32));
        reset->setFocusPolicy(Qt::NoFocus);
        reset->setOrientation(Qt::Horizontal);
        reset->setStandardButtons(QDialogButtonBox::Reset);
        QWidget::setTabOrder(tabWidget, fazimuth);
        QWidget::setTabOrder(fazimuth, freach);
        QWidget::setTabOrder(freach, aazimute);
        QWidget::setTabOrder(aazimute, apoints);
        QWidget::setTabOrder(apoints, aradius);
        QWidget::setTabOrder(aradius, gattack);
        QWidget::setTabOrder(gattack, gproj);

        retranslateUi(configDialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(configDialog);
    } // setupUi

    void retranslateUi(QDialog *configDialog)
    {
        configDialog->setWindowTitle(QCoreApplication::translate("configDialog", "Dialog", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("configDialog", "\303\201rea", nullptr));
        label_5->setText(QCoreApplication::translate("configDialog", "Abertura", nullptr));
        label_6->setText(QCoreApplication::translate("configDialog", "\302\272", nullptr));
#if QT_CONFIG(tooltip)
        aazimute->setToolTip(QCoreApplication::translate("configDialog", "Largura de abertura padr\303\243o se a \303\241rea for uma sec\303\247\303\243o de c\303\255rculo.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        apoints->setToolTip(QCoreApplication::translate("configDialog", "Resolu\303\247\303\243o do c\303\255rculo, ou seja, por quantos pontos ele ser\303\241 definido.", nullptr));
#endif // QT_CONFIG(tooltip)
        label_7->setText(QCoreApplication::translate("configDialog", "Pontos", nullptr));
        label_8->setText(QCoreApplication::translate("configDialog", "km", nullptr));
#if QT_CONFIG(tooltip)
        aradius->setToolTip(QCoreApplication::translate("configDialog", "Raio padr\303\243o para a cria\303\247\303\243o de c\303\255rculos.", nullptr));
#endif // QT_CONFIG(tooltip)
        label_9->setText(QCoreApplication::translate("configDialog", "Raio", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("configDialog", "Goniometria", nullptr));
        label_15->setText(QCoreApplication::translate("configDialog", "Ataque", nullptr));
        label_16->setText(QCoreApplication::translate("configDialog", "\302\272", nullptr));
#if QT_CONFIG(tooltip)
        gattack->setToolTip(QCoreApplication::translate("configDialog", "\303\202ngulo m\303\255nimo para habilita\303\247\303\243o da fun\303\247\303\243o de goniometria", nullptr));
#endif // QT_CONFIG(tooltip)
        label_17->setText(QCoreApplication::translate("configDialog", "Proje\303\247\303\243o", nullptr));
#if QT_CONFIG(tooltip)
        gproj->setToolTip(QCoreApplication::translate("configDialog", "Quanto o feixe de cruzamento goniom\303\251trico \303\251 projetado adiante do ponto de localiza\303\247\303\243o.", nullptr));
#endif // QT_CONFIG(tooltip)
        label_18->setText(QCoreApplication::translate("configDialog", "%", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("configDialog", "Feixe", nullptr));
#if QT_CONFIG(tooltip)
        fazimuth->setToolTip(QCoreApplication::translate("configDialog", "\303\202ngulo padr\303\243o quando o feixe \303\251 criado", nullptr));
#endif // QT_CONFIG(tooltip)
        label_19->setText(QCoreApplication::translate("configDialog", "Azimute", nullptr));
        label_20->setText(QCoreApplication::translate("configDialog", "Alcance", nullptr));
#if QT_CONFIG(tooltip)
        freach->setToolTip(QCoreApplication::translate("configDialog", "Alcance padr\303\243o quando o feixe \303\251 criado.", nullptr));
#endif // QT_CONFIG(tooltip)
        label_21->setText(QCoreApplication::translate("configDialog", "\302\272", nullptr));
        label_22->setText(QCoreApplication::translate("configDialog", "km", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("configDialog", "Geral", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configDialog: public Ui_configDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGDIALOG_H
