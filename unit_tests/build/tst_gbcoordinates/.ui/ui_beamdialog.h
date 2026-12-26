/********************************************************************************
** Form generated from reading UI file 'beamdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BEAMDIALOG_H
#define UI_BEAMDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include "gbcoordinates.h"

QT_BEGIN_NAMESPACE

class Ui_beamDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLabel *label_name;
    QLineEdit *beamname;
    gbcoordinates *coord_entry;
    QLabel *label_azimute;
    QDoubleSpinBox *azimute;
    QLabel *label;
    QDoubleSpinBox *alcance;
    QLabel *iconPreview;

    void setupUi(QDialog *beamDialog)
    {
        if (beamDialog->objectName().isEmpty())
            beamDialog->setObjectName(QString::fromUtf8("beamDialog"));
        beamDialog->resize(448, 286);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(beamDialog->sizePolicy().hasHeightForWidth());
        beamDialog->setSizePolicy(sizePolicy);
        beamDialog->setMinimumSize(QSize(448, 286));
        beamDialog->setMaximumSize(QSize(448, 286));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/res/Earth-Scan-icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        beamDialog->setWindowIcon(icon);
        buttonBox = new QDialogButtonBox(beamDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(90, 240, 341, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        label_name = new QLabel(beamDialog);
        label_name->setObjectName(QString::fromUtf8("label_name"));
        label_name->setGeometry(QRect(10, 10, 57, 14));
        beamname = new QLineEdit(beamDialog);
        beamname->setObjectName(QString::fromUtf8("beamname"));
        beamname->setGeometry(QRect(10, 30, 431, 24));
        coord_entry = new gbcoordinates(beamDialog);
        coord_entry->setObjectName(QString::fromUtf8("coord_entry"));
        coord_entry->setGeometry(QRect(10, 60, 430, 120));
        label_azimute = new QLabel(beamDialog);
        label_azimute->setObjectName(QString::fromUtf8("label_azimute"));
        label_azimute->setGeometry(QRect(10, 190, 57, 14));
        azimute = new QDoubleSpinBox(beamDialog);
        azimute->setObjectName(QString::fromUtf8("azimute"));
        azimute->setGeometry(QRect(10, 210, 91, 24));
        azimute->setFocusPolicy(Qt::WheelFocus);
        azimute->setWrapping(false);
        azimute->setDecimals(1);
        azimute->setMaximum(360.000000000000000);
        label = new QLabel(beamDialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(110, 190, 57, 14));
        alcance = new QDoubleSpinBox(beamDialog);
        alcance->setObjectName(QString::fromUtf8("alcance"));
        alcance->setGeometry(QRect(110, 210, 111, 24));
        alcance->setDecimals(2);
        alcance->setMaximum(3000.000000000000000);
        alcance->setValue(1.000000000000000);
        iconPreview = new QLabel(beamDialog);
        iconPreview->setObjectName(QString::fromUtf8("iconPreview"));
        iconPreview->setGeometry(QRect(10, 240, 40, 40));
        sizePolicy.setHeightForWidth(iconPreview->sizePolicy().hasHeightForWidth());
        iconPreview->setSizePolicy(sizePolicy);
        iconPreview->setPixmap(QPixmap(QString::fromUtf8(":/icon/res/bussola.png")));
        iconPreview->setScaledContents(true);

        retranslateUi(beamDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), beamDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), beamDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(beamDialog);
    } // setupUi

    void retranslateUi(QDialog *beamDialog)
    {
        beamDialog->setWindowTitle(QCoreApplication::translate("beamDialog", "Feixe", nullptr));
        label_name->setText(QCoreApplication::translate("beamDialog", "Nome", nullptr));
        label_azimute->setText(QCoreApplication::translate("beamDialog", "Azimute", nullptr));
        azimute->setSuffix(QCoreApplication::translate("beamDialog", "\302\260 NV", nullptr));
        label->setText(QCoreApplication::translate("beamDialog", "Alcance", nullptr));
        alcance->setSuffix(QCoreApplication::translate("beamDialog", " km", nullptr));
        iconPreview->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class beamDialog: public Ui_beamDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BEAMDIALOG_H
