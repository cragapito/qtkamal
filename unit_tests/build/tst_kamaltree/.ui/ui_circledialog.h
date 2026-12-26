/********************************************************************************
** Form generated from reading UI file 'circledialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CIRCLEDIALOG_H
#define UI_CIRCLEDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>
#include "gbcoordinates.h"

QT_BEGIN_NAMESPACE

class Ui_circleDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLineEdit *circname;
    QLabel *label_name;
    QLabel *iconPreview;
    gbcoordinates *coord_entry;
    QStackedWidget *cirSect;
    QWidget *page;
    QDoubleSpinBox *raio;
    QLabel *label_raio;
    QWidget *page_2;
    QDoubleSpinBox *azimute;
    QDoubleSpinBox *alcance;
    QLabel *label_alc;
    QLabel *label_azimute;
    QDoubleSpinBox *abertura;
    QLabel *label;
    QComboBox *comboType;
    QLabel *label_2;
    QSpinBox *pontos;
    QLabel *label_pontos;

    void setupUi(QDialog *circleDialog)
    {
        if (circleDialog->objectName().isEmpty())
            circleDialog->setObjectName(QString::fromUtf8("circleDialog"));
        circleDialog->resize(450, 347);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(circleDialog->sizePolicy().hasHeightForWidth());
        circleDialog->setSizePolicy(sizePolicy);
        circleDialog->setMinimumSize(QSize(450, 347));
        circleDialog->setMaximumSize(QSize(450, 347));
        circleDialog->setFocusPolicy(Qt::FocusPolicy::NoFocus);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/res/Earth-Scan-icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        circleDialog->setWindowIcon(icon);
        buttonBox = new QDialogButtonBox(circleDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(90, 310, 341, 32));
        buttonBox->setOrientation(Qt::Orientation::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::StandardButton::Cancel|QDialogButtonBox::StandardButton::Ok);
        circname = new QLineEdit(circleDialog);
        circname->setObjectName(QString::fromUtf8("circname"));
        circname->setGeometry(QRect(10, 30, 431, 24));
        label_name = new QLabel(circleDialog);
        label_name->setObjectName(QString::fromUtf8("label_name"));
        label_name->setGeometry(QRect(10, 10, 57, 14));
        iconPreview = new QLabel(circleDialog);
        iconPreview->setObjectName(QString::fromUtf8("iconPreview"));
        iconPreview->setGeometry(QRect(10, 300, 40, 40));
        sizePolicy.setHeightForWidth(iconPreview->sizePolicy().hasHeightForWidth());
        iconPreview->setSizePolicy(sizePolicy);
        iconPreview->setPixmap(QPixmap(QString::fromUtf8(":/icon/res/circle.png")));
        iconPreview->setScaledContents(true);
        coord_entry = new gbcoordinates(circleDialog);
        coord_entry->setObjectName(QString::fromUtf8("coord_entry"));
        coord_entry->setGeometry(QRect(10, 70, 430, 120));
        coord_entry->setFocusPolicy(Qt::FocusPolicy::NoFocus);
        cirSect = new QStackedWidget(circleDialog);
        cirSect->setObjectName(QString::fromUtf8("cirSect"));
        cirSect->setGeometry(QRect(10, 200, 421, 51));
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        raio = new QDoubleSpinBox(page);
        raio->setObjectName(QString::fromUtf8("raio"));
        raio->setGeometry(QRect(0, 20, 111, 24));
        raio->setDecimals(2);
        raio->setMaximum(3000.000000000000000);
        raio->setValue(1.000000000000000);
        label_raio = new QLabel(page);
        label_raio->setObjectName(QString::fromUtf8("label_raio"));
        label_raio->setGeometry(QRect(0, 0, 57, 14));
        cirSect->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName(QString::fromUtf8("page_2"));
        azimute = new QDoubleSpinBox(page_2);
        azimute->setObjectName(QString::fromUtf8("azimute"));
        azimute->setGeometry(QRect(0, 20, 111, 24));
        azimute->setDecimals(1);
        azimute->setMaximum(360.000000000000000);
        azimute->setValue(45.000000000000000);
        alcance = new QDoubleSpinBox(page_2);
        alcance->setObjectName(QString::fromUtf8("alcance"));
        alcance->setGeometry(QRect(120, 20, 91, 24));
        alcance->setDecimals(2);
        alcance->setMaximum(3000.000000000000000);
        alcance->setValue(5.000000000000000);
        label_alc = new QLabel(page_2);
        label_alc->setObjectName(QString::fromUtf8("label_alc"));
        label_alc->setGeometry(QRect(120, 0, 57, 14));
        label_azimute = new QLabel(page_2);
        label_azimute->setObjectName(QString::fromUtf8("label_azimute"));
        label_azimute->setGeometry(QRect(0, 0, 57, 14));
        abertura = new QDoubleSpinBox(page_2);
        abertura->setObjectName(QString::fromUtf8("abertura"));
        abertura->setGeometry(QRect(220, 20, 71, 24));
        abertura->setDecimals(1);
        abertura->setMinimum(0.100000000000000);
        abertura->setMaximum(360.000000000000000);
        abertura->setValue(10.000000000000000);
        label = new QLabel(page_2);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(220, 0, 57, 14));
        cirSect->addWidget(page_2);
        comboType = new QComboBox(circleDialog);
        comboType->addItem(QString());
        comboType->addItem(QString());
        comboType->setObjectName(QString::fromUtf8("comboType"));
        comboType->setGeometry(QRect(10, 270, 75, 24));
        comboType->setFrame(false);
        label_2 = new QLabel(circleDialog);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(10, 250, 57, 14));
        pontos = new QSpinBox(circleDialog);
        pontos->setObjectName(QString::fromUtf8("pontos"));
        pontos->setGeometry(QRect(130, 270, 91, 24));
        pontos->setMinimum(10);
        pontos->setMaximum(36000);
        pontos->setSingleStep(100);
        pontos->setValue(100);
        label_pontos = new QLabel(circleDialog);
        label_pontos->setObjectName(QString::fromUtf8("label_pontos"));
        label_pontos->setGeometry(QRect(130, 250, 57, 14));
        QWidget::setTabOrder(circname, coord_entry);
        QWidget::setTabOrder(coord_entry, raio);
        QWidget::setTabOrder(raio, azimute);
        QWidget::setTabOrder(azimute, alcance);
        QWidget::setTabOrder(alcance, abertura);
        QWidget::setTabOrder(abertura, comboType);
        QWidget::setTabOrder(comboType, pontos);
        QWidget::setTabOrder(pontos, buttonBox);

        retranslateUi(circleDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), circleDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), circleDialog, SLOT(reject()));
        QObject::connect(alcance, SIGNAL(valueChanged(double)), raio, SLOT(setValue(double)));
        QObject::connect(raio, SIGNAL(valueChanged(double)), alcance, SLOT(setValue(double)));

        cirSect->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(circleDialog);
    } // setupUi

    void retranslateUi(QDialog *circleDialog)
    {
        circleDialog->setWindowTitle(QCoreApplication::translate("circleDialog", "C\303\255rculo", nullptr));
        label_name->setText(QCoreApplication::translate("circleDialog", "Nome", nullptr));
        iconPreview->setText(QString());
        raio->setSuffix(QCoreApplication::translate("circleDialog", " km", nullptr));
        label_raio->setText(QCoreApplication::translate("circleDialog", "Raio", nullptr));
        azimute->setSuffix(QCoreApplication::translate("circleDialog", "\302\260 NV", nullptr));
        alcance->setSuffix(QCoreApplication::translate("circleDialog", " km", nullptr));
        label_alc->setText(QCoreApplication::translate("circleDialog", "Alcance", nullptr));
        label_azimute->setText(QCoreApplication::translate("circleDialog", "Azimute", nullptr));
        abertura->setSuffix(QCoreApplication::translate("circleDialog", "\302\260", nullptr));
        label->setText(QCoreApplication::translate("circleDialog", "Abertura", nullptr));
        comboType->setItemText(0, QCoreApplication::translate("circleDialog", "C\303\255rculo", nullptr));
        comboType->setItemText(1, QCoreApplication::translate("circleDialog", "Sec\303\247\303\243o", nullptr));

        label_2->setText(QCoreApplication::translate("circleDialog", "Tipo", nullptr));
        label_pontos->setText(QCoreApplication::translate("circleDialog", "Pontos", nullptr));
    } // retranslateUi

};

namespace Ui {
    class circleDialog: public Ui_circleDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CIRCLEDIALOG_H
