/********************************************************************************
** Form generated from reading UI file 'gbcoordinates.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GBCOORDINATES_H
#define UI_GBCOORDINATES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>

QT_BEGIN_NAMESPACE

class Ui_gbcoordinates
{
public:
    QGroupBox *groupBox;
    QComboBox *comboLon;
    QLineEdit *latgr;
    QLabel *grlatlabel;
    QLabel *minlatlabel;
    QLabel *grlonlabel;
    QLineEdit *latseg;
    QLineEdit *latmin;
    QLineEdit *longr;
    QLineEdit *lonmin;
    QLabel *seglatlabel;
    QLabel *minlonlabel;
    QLineEdit *lonseg;
    QComboBox *comboLat;
    QLabel *setlonlabel;
    QGroupBox *groupBox_2;
    QLineEdit *dlat;
    QLineEdit *dlon;
    QLabel *label_lat;
    QLabel *label_lon;

    void setupUi(QGroupBox *gbcoordinates)
    {
        if (gbcoordinates->objectName().isEmpty())
            gbcoordinates->setObjectName(QString::fromUtf8("gbcoordinates"));
        gbcoordinates->resize(430, 120);
        groupBox = new QGroupBox(gbcoordinates);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(80, 20, 221, 91));
        comboLon = new QComboBox(groupBox);
        comboLon->addItem(QString());
        comboLon->addItem(QString());
        comboLon->setObjectName(QString::fromUtf8("comboLon"));
        comboLon->setGeometry(QRect(170, 60, 41, 24));
        comboLon->setFocusPolicy(Qt::FocusPolicy::NoFocus);
        comboLon->setFrame(false);
        latgr = new QLineEdit(groupBox);
        latgr->setObjectName(QString::fromUtf8("latgr"));
        latgr->setGeometry(QRect(10, 30, 31, 24));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(latgr->sizePolicy().hasHeightForWidth());
        latgr->setSizePolicy(sizePolicy);
        latgr->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        latgr->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        latgr->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        latgr->setMaxLength(2);
        latgr->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        latgr->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        grlatlabel = new QLabel(groupBox);
        grlatlabel->setObjectName(QString::fromUtf8("grlatlabel"));
        grlatlabel->setGeometry(QRect(50, 30, 16, 16));
        minlatlabel = new QLabel(groupBox);
        minlatlabel->setObjectName(QString::fromUtf8("minlatlabel"));
        minlatlabel->setGeometry(QRect(100, 30, 16, 16));
        grlonlabel = new QLabel(groupBox);
        grlonlabel->setObjectName(QString::fromUtf8("grlonlabel"));
        grlonlabel->setGeometry(QRect(50, 60, 16, 16));
        latseg = new QLineEdit(groupBox);
        latseg->setObjectName(QString::fromUtf8("latseg"));
        latseg->setGeometry(QRect(110, 30, 41, 24));
        sizePolicy.setHeightForWidth(latseg->sizePolicy().hasHeightForWidth());
        latseg->setSizePolicy(sizePolicy);
        latseg->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        latseg->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        latseg->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        latseg->setMaxLength(4);
        latseg->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        latseg->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        latmin = new QLineEdit(groupBox);
        latmin->setObjectName(QString::fromUtf8("latmin"));
        latmin->setGeometry(QRect(60, 30, 31, 24));
        sizePolicy.setHeightForWidth(latmin->sizePolicy().hasHeightForWidth());
        latmin->setSizePolicy(sizePolicy);
        latmin->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        latmin->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        latmin->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        latmin->setMaxLength(2);
        latmin->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        latmin->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        longr = new QLineEdit(groupBox);
        longr->setObjectName(QString::fromUtf8("longr"));
        longr->setGeometry(QRect(10, 60, 31, 24));
        sizePolicy.setHeightForWidth(longr->sizePolicy().hasHeightForWidth());
        longr->setSizePolicy(sizePolicy);
        longr->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        longr->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        longr->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        longr->setMaxLength(2);
        longr->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        longr->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        lonmin = new QLineEdit(groupBox);
        lonmin->setObjectName(QString::fromUtf8("lonmin"));
        lonmin->setGeometry(QRect(60, 60, 31, 24));
        sizePolicy.setHeightForWidth(lonmin->sizePolicy().hasHeightForWidth());
        lonmin->setSizePolicy(sizePolicy);
        lonmin->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        lonmin->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        lonmin->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        lonmin->setMaxLength(2);
        lonmin->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        lonmin->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        seglatlabel = new QLabel(groupBox);
        seglatlabel->setObjectName(QString::fromUtf8("seglatlabel"));
        seglatlabel->setGeometry(QRect(160, 30, 16, 16));
        minlonlabel = new QLabel(groupBox);
        minlonlabel->setObjectName(QString::fromUtf8("minlonlabel"));
        minlonlabel->setGeometry(QRect(96, 60, 20, 20));
        lonseg = new QLineEdit(groupBox);
        lonseg->setObjectName(QString::fromUtf8("lonseg"));
        lonseg->setGeometry(QRect(110, 60, 41, 24));
        sizePolicy.setHeightForWidth(lonseg->sizePolicy().hasHeightForWidth());
        lonseg->setSizePolicy(sizePolicy);
        lonseg->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        lonseg->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        lonseg->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        lonseg->setMaxLength(4);
        lonseg->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        lonseg->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        comboLat = new QComboBox(groupBox);
        comboLat->addItem(QString());
        comboLat->addItem(QString());
        comboLat->setObjectName(QString::fromUtf8("comboLat"));
        comboLat->setGeometry(QRect(170, 30, 41, 24));
        comboLat->setFocusPolicy(Qt::FocusPolicy::NoFocus);
        comboLat->setFrame(false);
        setlonlabel = new QLabel(groupBox);
        setlonlabel->setObjectName(QString::fromUtf8("setlonlabel"));
        setlonlabel->setGeometry(QRect(160, 60, 16, 16));
        groupBox_2 = new QGroupBox(gbcoordinates);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(310, 20, 111, 91));
        dlat = new QLineEdit(groupBox_2);
        dlat->setObjectName(QString::fromUtf8("dlat"));
        dlat->setGeometry(QRect(10, 30, 91, 24));
        sizePolicy.setHeightForWidth(dlat->sizePolicy().hasHeightForWidth());
        dlat->setSizePolicy(sizePolicy);
        dlat->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        dlat->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        dlat->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        dlat->setMaxLength(10);
        dlat->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        dlat->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        dlon = new QLineEdit(groupBox_2);
        dlon->setObjectName(QString::fromUtf8("dlon"));
        dlon->setGeometry(QRect(10, 60, 91, 24));
        sizePolicy.setHeightForWidth(dlon->sizePolicy().hasHeightForWidth());
        dlon->setSizePolicy(sizePolicy);
        dlon->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
        dlon->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        dlon->setInputMethodHints(Qt::InputMethodHint::ImhDigitsOnly);
        dlon->setMaxLength(10);
        dlon->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        dlon->setCursorMoveStyle(Qt::CursorMoveStyle::LogicalMoveStyle);
        label_lat = new QLabel(gbcoordinates);
        label_lat->setObjectName(QString::fromUtf8("label_lat"));
        label_lat->setGeometry(QRect(10, 50, 57, 21));
        label_lon = new QLabel(gbcoordinates);
        label_lon->setObjectName(QString::fromUtf8("label_lon"));
        label_lon->setGeometry(QRect(10, 80, 71, 21));
        QWidget::setTabOrder(latgr, latmin);
        QWidget::setTabOrder(latmin, latseg);
        QWidget::setTabOrder(latseg, longr);
        QWidget::setTabOrder(longr, lonmin);
        QWidget::setTabOrder(lonmin, lonseg);
        QWidget::setTabOrder(lonseg, comboLat);
        QWidget::setTabOrder(comboLat, comboLon);

        retranslateUi(gbcoordinates);

        QMetaObject::connectSlotsByName(gbcoordinates);
    } // setupUi

    void retranslateUi(QGroupBox *gbcoordinates)
    {
        gbcoordinates->setWindowTitle(QCoreApplication::translate("gbcoordinates", "GroupBox", nullptr));
        gbcoordinates->setTitle(QCoreApplication::translate("gbcoordinates", "Coordenadas", nullptr));
        groupBox->setTitle(QCoreApplication::translate("gbcoordinates", "GMS", nullptr));
        comboLon->setItemText(0, QCoreApplication::translate("gbcoordinates", "W", nullptr));
        comboLon->setItemText(1, QCoreApplication::translate("gbcoordinates", "E", nullptr));

        latgr->setInputMask(QCoreApplication::translate("gbcoordinates", "99", nullptr));
        grlatlabel->setText(QCoreApplication::translate("gbcoordinates", "\302\260", nullptr));
        minlatlabel->setText(QCoreApplication::translate("gbcoordinates", "'", nullptr));
        grlonlabel->setText(QCoreApplication::translate("gbcoordinates", "\302\260", nullptr));
        latseg->setInputMask(QCoreApplication::translate("gbcoordinates", "99.9", nullptr));
        latmin->setInputMask(QCoreApplication::translate("gbcoordinates", "99", nullptr));
        longr->setInputMask(QCoreApplication::translate("gbcoordinates", "99", nullptr));
        lonmin->setInputMask(QCoreApplication::translate("gbcoordinates", "99", nullptr));
        seglatlabel->setText(QCoreApplication::translate("gbcoordinates", "\"", nullptr));
        minlonlabel->setText(QCoreApplication::translate("gbcoordinates", "'", nullptr));
        lonseg->setInputMask(QCoreApplication::translate("gbcoordinates", "99.9", nullptr));
        comboLat->setItemText(0, QCoreApplication::translate("gbcoordinates", "S", nullptr));
        comboLat->setItemText(1, QCoreApplication::translate("gbcoordinates", "N", nullptr));

        setlonlabel->setText(QCoreApplication::translate("gbcoordinates", "\"", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("gbcoordinates", "Decimal", nullptr));
        dlat->setInputMask(QString());
        dlon->setInputMask(QString());
        label_lat->setText(QCoreApplication::translate("gbcoordinates", "Latitude", nullptr));
        label_lon->setText(QCoreApplication::translate("gbcoordinates", "Longitude", nullptr));
    } // retranslateUi

};

namespace Ui {
    class gbcoordinates: public Ui_gbcoordinates {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GBCOORDINATES_H
