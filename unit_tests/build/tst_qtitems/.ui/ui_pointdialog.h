/********************************************************************************
** Form generated from reading UI file 'pointdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_POINTDIALOG_H
#define UI_POINTDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include "gbcoordinates.h"

QT_BEGIN_NAMESPACE

class Ui_pointDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLabel *label_7;
    QLineEdit *piname;
    gbcoordinates *coord_entry;
    QLabel *iconPreview;

    void setupUi(QDialog *pointDialog)
    {
        if (pointDialog->objectName().isEmpty())
            pointDialog->setObjectName(QString::fromUtf8("pointDialog"));
        pointDialog->resize(448, 227);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pointDialog->sizePolicy().hasHeightForWidth());
        pointDialog->setSizePolicy(sizePolicy);
        pointDialog->setMinimumSize(QSize(448, 227));
        pointDialog->setMaximumSize(QSize(448, 227));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/res/Earth-Scan-icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        pointDialog->setWindowIcon(icon);
        buttonBox = new QDialogButtonBox(pointDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(90, 190, 340, 35));
        buttonBox->setMinimumSize(QSize(340, 35));
        buttonBox->setMaximumSize(QSize(340, 35));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        label_7 = new QLabel(pointDialog);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(10, 10, 57, 14));
        piname = new QLineEdit(pointDialog);
        piname->setObjectName(QString::fromUtf8("piname"));
        piname->setGeometry(QRect(10, 30, 431, 24));
        coord_entry = new gbcoordinates(pointDialog);
        coord_entry->setObjectName(QString::fromUtf8("coord_entry"));
        coord_entry->setGeometry(QRect(10, 60, 430, 120));
        coord_entry->setFocusPolicy(Qt::NoFocus);
        iconPreview = new QLabel(pointDialog);
        iconPreview->setObjectName(QString::fromUtf8("iconPreview"));
        iconPreview->setGeometry(QRect(0, 180, 51, 51));
        sizePolicy.setHeightForWidth(iconPreview->sizePolicy().hasHeightForWidth());
        iconPreview->setSizePolicy(sizePolicy);
        iconPreview->setPixmap(QPixmap(QString::fromUtf8(":/icon/res/open-diamond.png")));
        iconPreview->setScaledContents(true);
        QWidget::setTabOrder(piname, coord_entry);
        QWidget::setTabOrder(coord_entry, buttonBox);

        retranslateUi(pointDialog);

        QMetaObject::connectSlotsByName(pointDialog);
    } // setupUi

    void retranslateUi(QDialog *pointDialog)
    {
        pointDialog->setWindowTitle(QCoreApplication::translate("pointDialog", "Ponto", nullptr));
        label_7->setText(QCoreApplication::translate("pointDialog", "Nome", nullptr));
        iconPreview->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class pointDialog: public Ui_pointDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_POINTDIALOG_H
