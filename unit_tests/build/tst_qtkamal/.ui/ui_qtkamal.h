/********************************************************************************
** Form generated from reading UI file 'qtkamal.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QTKAMAL_H
#define UI_QTKAMAL_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "kamaltree.h"

QT_BEGIN_NAMESPACE

class Ui_qtkamal
{
public:
    QAction *actionPnt;
    QAction *actionMan;
    QAction *actionEst;
    QAction *actionCirc;
    QAction *actionGetEarth;
    QAction *actionTrTarget;
    QAction *actionAbout;
    QAction *actionToCircle;
    QAction *actionConfig;
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    kamalTree *treeWidget;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;
    QMenuBar *menuBar;

    void setupUi(QMainWindow *qtkamal)
    {
        if (qtkamal->objectName().isEmpty())
            qtkamal->setObjectName(QString::fromUtf8("qtkamal"));
        qtkamal->resize(650, 400);
        qtkamal->setMinimumSize(QSize(200, 200));
        qtkamal->setAcceptDrops(true);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/res/kamal_64x64.png"), QSize(), QIcon::Normal, QIcon::Off);
        qtkamal->setWindowIcon(icon);
        actionPnt = new QAction(qtkamal);
        actionPnt->setObjectName(QString::fromUtf8("actionPnt"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icon/res/add_pnt.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionPnt->setIcon(icon1);
        actionMan = new QAction(qtkamal);
        actionMan->setObjectName(QString::fromUtf8("actionMan"));
        actionMan->setEnabled(true);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icon/res/add_man.png"), QSize(), QIcon::Active, QIcon::On);
        actionMan->setIcon(icon2);
        actionEst = new QAction(qtkamal);
        actionEst->setObjectName(QString::fromUtf8("actionEst"));
        actionEst->setEnabled(true);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icon/res/add_est.png"), QSize(), QIcon::Active, QIcon::On);
        actionEst->setIcon(icon3);
        actionCirc = new QAction(qtkamal);
        actionCirc->setObjectName(QString::fromUtf8("actionCirc"));
        actionCirc->setEnabled(true);
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icon/res/add_circle.png"), QSize(), QIcon::Active, QIcon::On);
        actionCirc->setIcon(icon4);
        actionGetEarth = new QAction(qtkamal);
        actionGetEarth->setObjectName(QString::fromUtf8("actionGetEarth"));
        actionGetEarth->setEnabled(true);
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icon/res/google-earth-import.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionGetEarth->setIcon(icon5);
        actionTrTarget = new QAction(qtkamal);
        actionTrTarget->setObjectName(QString::fromUtf8("actionTrTarget"));
        actionTrTarget->setEnabled(false);
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/icon/res/gentarget.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionTrTarget->setIcon(icon6);
        actionAbout = new QAction(qtkamal);
        actionAbout->setObjectName(QString::fromUtf8("actionAbout"));
        actionAbout->setEnabled(true);
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/icon/res/about.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionAbout->setIcon(icon7);
        actionToCircle = new QAction(qtkamal);
        actionToCircle->setObjectName(QString::fromUtf8("actionToCircle"));
        actionToCircle->setEnabled(false);
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/icon/res/to_circle.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionToCircle->setIcon(icon8);
        actionConfig = new QAction(qtkamal);
        actionConfig->setObjectName(QString::fromUtf8("actionConfig"));
        actionConfig->setEnabled(true);
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/icon/res/gear.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionConfig->setIcon(icon9);
        centralWidget = new QWidget(qtkamal);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        treeWidget = new kamalTree(centralWidget);
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/icon/res/stepfinal2.png"), QSize(), QIcon::Normal, QIcon::Off);
        treeWidget->headerItem()->setText(0, QString());
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setIcon(0, icon10);
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));
        treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);
        treeWidget->setAcceptDrops(true);
        treeWidget->setDragEnabled(false);
        treeWidget->setDragDropOverwriteMode(true);
        treeWidget->setDragDropMode(QAbstractItemView::InternalMove);
        treeWidget->setDefaultDropAction(Qt::MoveAction);
        treeWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
        treeWidget->setSelectionBehavior(QAbstractItemView::SelectItems);
        treeWidget->setAnimated(true);

        verticalLayout->addWidget(treeWidget);

        qtkamal->setCentralWidget(centralWidget);
        mainToolBar = new QToolBar(qtkamal);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        mainToolBar->setContextMenuPolicy(Qt::PreventContextMenu);
        qtkamal->addToolBar(Qt::LeftToolBarArea, mainToolBar);
        statusBar = new QStatusBar(qtkamal);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        qtkamal->setStatusBar(statusBar);
        menuBar = new QMenuBar(qtkamal);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 650, 20));
        qtkamal->setMenuBar(menuBar);

        mainToolBar->addAction(actionPnt);
        mainToolBar->addAction(actionMan);
        mainToolBar->addAction(actionEst);
        mainToolBar->addAction(actionCirc);
        mainToolBar->addAction(actionGetEarth);
        mainToolBar->addAction(actionToCircle);
        mainToolBar->addAction(actionTrTarget);
        mainToolBar->addAction(actionConfig);
        mainToolBar->addAction(actionAbout);

        retranslateUi(qtkamal);

        QMetaObject::connectSlotsByName(qtkamal);
    } // setupUi

    void retranslateUi(QMainWindow *qtkamal)
    {
        qtkamal->setWindowTitle(QCoreApplication::translate("qtkamal", "qt-Kamal", nullptr));
        actionPnt->setText(QCoreApplication::translate("qtkamal", "addPnt", nullptr));
#if QT_CONFIG(tooltip)
        actionPnt->setToolTip(QCoreApplication::translate("qtkamal", "Adiciona Ponto de refer\303\252ncia", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionPnt->setStatusTip(QCoreApplication::translate("qtkamal", "(P) Adiciona Ponto", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionPnt->setShortcut(QCoreApplication::translate("qtkamal", "P", nullptr));
#endif // QT_CONFIG(shortcut)
        actionMan->setText(QCoreApplication::translate("qtkamal", "Man", nullptr));
#if QT_CONFIG(tooltip)
        actionMan->setToolTip(QCoreApplication::translate("qtkamal", "Adiciona medi\303\247\303\243o realizada manualmente com antena e analisador de espectro.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionMan->setStatusTip(QCoreApplication::translate("qtkamal", "(M) Adiciona Feixe Manual", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionMan->setShortcut(QCoreApplication::translate("qtkamal", "M", nullptr));
#endif // QT_CONFIG(shortcut)
        actionEst->setText(QCoreApplication::translate("qtkamal", "Est", nullptr));
#if QT_CONFIG(tooltip)
        actionEst->setToolTip(QCoreApplication::translate("qtkamal", "Adiciona medi\303\247\303\243o realizada a partir de uma esta\303\247\303\243o de radiomonitoragem.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionEst->setStatusTip(QCoreApplication::translate("qtkamal", "(E) Adiciona medi\303\247\303\243o de esta\303\247\303\243o", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionEst->setShortcut(QCoreApplication::translate("qtkamal", "E", nullptr));
#endif // QT_CONFIG(shortcut)
        actionCirc->setText(QCoreApplication::translate("qtkamal", "circ", nullptr));
#if QT_CONFIG(tooltip)
        actionCirc->setToolTip(QCoreApplication::translate("qtkamal", "Cria um c\303\255rculo de raio determinado ou uma sec\303\247\303\243o de c\303\255rculo.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionCirc->setStatusTip(QCoreApplication::translate("qtkamal", "(C) Adiciona c\303\255rculo ou sec\303\247\303\243o de \303\241rea", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionCirc->setShortcut(QCoreApplication::translate("qtkamal", "C", nullptr));
#endif // QT_CONFIG(shortcut)
        actionGetEarth->setText(QCoreApplication::translate("qtkamal", "getEarth", nullptr));
#if QT_CONFIG(tooltip)
        actionGetEarth->setToolTip(QCoreApplication::translate("qtkamal", "Importa arquivo Keyhole Markup Language", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionGetEarth->setStatusTip(QCoreApplication::translate("qtkamal", "(O) Importa arquivo KML", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionGetEarth->setShortcut(QCoreApplication::translate("qtkamal", "O", nullptr));
#endif // QT_CONFIG(shortcut)
        actionTrTarget->setText(QCoreApplication::translate("qtkamal", "trTarget", nullptr));
#if QT_CONFIG(tooltip)
        actionTrTarget->setToolTip(QCoreApplication::translate("qtkamal", "Calcula prov\303\241vel localiza\303\247\303\243o da esta\303\247\303\243o transmissora.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionTrTarget->setStatusTip(QCoreApplication::translate("qtkamal", "(T) Triangula Alvo", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionTrTarget->setShortcut(QCoreApplication::translate("qtkamal", "T", nullptr));
#endif // QT_CONFIG(shortcut)
        actionAbout->setText(QCoreApplication::translate("qtkamal", "About", nullptr));
#if QT_CONFIG(tooltip)
        actionAbout->setToolTip(QCoreApplication::translate("qtkamal", "Informa\303\247\303\265es sobre o programa.", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        actionAbout->setStatusTip(QCoreApplication::translate("qtkamal", "(A) Sobre ...", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(shortcut)
        actionAbout->setShortcut(QCoreApplication::translate("qtkamal", "A", nullptr));
#endif // QT_CONFIG(shortcut)
        actionToCircle->setText(QCoreApplication::translate("qtkamal", "actionToCircle", nullptr));
#if QT_CONFIG(tooltip)
        actionToCircle->setToolTip(QCoreApplication::translate("qtkamal", "Converte pontos em c\303\255rculos", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(shortcut)
        actionToCircle->setShortcut(QCoreApplication::translate("qtkamal", "X", nullptr));
#endif // QT_CONFIG(shortcut)
        actionConfig->setText(QCoreApplication::translate("qtkamal", "Config", nullptr));
#if QT_CONFIG(tooltip)
        actionConfig->setToolTip(QCoreApplication::translate("qtkamal", "Configura\303\247\303\265es", nullptr));
#endif // QT_CONFIG(tooltip)
    } // retranslateUi

};

namespace Ui {
    class qtkamal: public Ui_qtkamal {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QTKAMAL_H
