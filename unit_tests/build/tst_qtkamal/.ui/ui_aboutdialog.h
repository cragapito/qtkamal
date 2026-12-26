/********************************************************************************
** Form generated from reading UI file 'aboutdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTDIALOG_H
#define UI_ABOUTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_aboutDialog
{
public:
    QDialogButtonBox *buttonBox;
    QTabWidget *tabWidget;
    QWidget *tab;
    QLabel *iconPreview;
    QLabel *label;
    QTextBrowser *textBrowser_2;
    QLabel *label_2;
    QWidget *tab_2;
    QTextBrowser *textBrowser;
    QWidget *tab_3;
    QTextBrowser *textBrowser_3;

    void setupUi(QDialog *aboutDialog)
    {
        if (aboutDialog->objectName().isEmpty())
            aboutDialog->setObjectName(QString::fromUtf8("aboutDialog"));
        aboutDialog->resize(593, 400);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(aboutDialog->sizePolicy().hasHeightForWidth());
        aboutDialog->setSizePolicy(sizePolicy);
        aboutDialog->setMinimumSize(QSize(593, 400));
        aboutDialog->setMaximumSize(QSize(593, 400));
        buttonBox = new QDialogButtonBox(aboutDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(500, 360, 81, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Close);
        tabWidget = new QTabWidget(aboutDialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(10, 10, 575, 340));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        iconPreview = new QLabel(tab);
        iconPreview->setObjectName(QString::fromUtf8("iconPreview"));
        iconPreview->setGeometry(QRect(10, 10, 51, 51));
        sizePolicy.setHeightForWidth(iconPreview->sizePolicy().hasHeightForWidth());
        iconPreview->setSizePolicy(sizePolicy);
        iconPreview->setPixmap(QPixmap(QString::fromUtf8(":/icon/res/Earth-Scan-icon.png")));
        iconPreview->setScaledContents(true);
        label = new QLabel(tab);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(90, 20, 361, 16));
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        font.setWeight(75);
        label->setFont(font);
        textBrowser_2 = new QTextBrowser(tab);
        textBrowser_2->setObjectName(QString::fromUtf8("textBrowser_2"));
        textBrowser_2->setGeometry(QRect(10, 70, 551, 231));
        textBrowser_2->setFocusPolicy(Qt::NoFocus);
        textBrowser_2->setOpenExternalLinks(true);
        label_2 = new QLabel(tab);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(90, 40, 271, 16));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        textBrowser = new QTextBrowser(tab_2);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));
        textBrowser->setGeometry(QRect(10, 10, 551, 291));
        textBrowser->setFocusPolicy(Qt::NoFocus);
        textBrowser->setAutoFillBackground(false);
        textBrowser->setFrameShape(QFrame::StyledPanel);
        textBrowser->setOpenExternalLinks(true);
        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName(QString::fromUtf8("tab_3"));
        textBrowser_3 = new QTextBrowser(tab_3);
        textBrowser_3->setObjectName(QString::fromUtf8("textBrowser_3"));
        textBrowser_3->setGeometry(QRect(10, 10, 551, 291));
        textBrowser_3->setFocusPolicy(Qt::NoFocus);
        tabWidget->addTab(tab_3, QString());
        QWidget::setTabOrder(tabWidget, buttonBox);
        QWidget::setTabOrder(buttonBox, textBrowser_2);
        QWidget::setTabOrder(textBrowser_2, textBrowser);
        QWidget::setTabOrder(textBrowser, textBrowser_3);

        retranslateUi(aboutDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), aboutDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), aboutDialog, SLOT(reject()));

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(aboutDialog);
    } // setupUi

    void retranslateUi(QDialog *aboutDialog)
    {
        aboutDialog->setWindowTitle(QCoreApplication::translate("aboutDialog", "Dialog", nullptr));
        iconPreview->setText(QString());
        label->setText(QCoreApplication::translate("aboutDialog", "Qt-kamal", nullptr));
        textBrowser_2->setHtml(QCoreApplication::translate("aboutDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Sans Serif'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Ferramenta auxiliar para Radiodetermina\303\247\303\243o.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Este software tem por objetivo auxiliar na radiodetermina\303\247\303\243o, n\303\243o substitui os m\303\251todos convencionais ou qualquer sistema existente, n\303\243o existem quaisquer garantias, expressas ou impl\303"
                        "\255citas, de qualquer natureza, em especial sobre a exatid\303\243o e o uso que se possa ser feito das informa\303\247\303\265es calculadas ou geradas por ele.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Escrito por Cleyton Ricardo Agapito.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">D\303\272vidas, cr\303\255ticas e sugest\303\265es para <a href=\"maito:cragapito@gmail.com\"><span style=\" text-decoration: underline; color:#0057ae;\">cragapito@gmail.com</span></a>.</p></body></html>", nullptr));
        label_2->setText(QCoreApplication::translate("aboutDialog", "Vers\303\243o 0.9", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("aboutDialog", "Sobre", nullptr));
        textBrowser->setHtml(QCoreApplication::translate("aboutDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Sans Serif'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">kamal</span> foi inspirado em um instrumento r\303\272stico de navega\303\247\303\243o utilizado pelos \303\241rabes no final do s\303\251culo IX, trata-se de uma corda com n\303\263s presa a um ret\303\242ngulo de madeira. Maiores informa\303\247\303\265es em <a href=\"http://en.wikipedia.org/wiki/Kamal_(navigation)\"><span style=\" text-decoration: underline; color:#0057ae;\">http://en.wikipedia.org/wiki/Kamal_(navigation)</span></a></p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0"
                        "px; margin-right:0px; -qt-block-indent:0; text-indent:0px; text-decoration: underline; color:#0057ae;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">Qt</span> \303\251 uma tecnologia de desenvolvimento de interfaces gr\303\241ficas desenvolvidas pela Trooltech, tadicionalmente programas que usam esta tecnologia mant\303\251m este prefixo. Maiores informa\303\247\303\265es em <a href=\"http://qt-project.org/\"><span style=\" text-decoration: underline; color:#0057ae;\">http://qt-project.org/</span></a></p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">KML</span> \303\251 um padr\303\243o oficialmente conhecido como Open"
                        "GIS\302\256 KML Encoding Standard (OGC KML), mantido pelo Open Geospatial Consortium, Inc. (OGC), a especifica\303\247\303\243o completa pode ser obtida em <a href=\"http://www.opengeospatial.org/standards/kml\"><span style=\" text-decoration: underline; color:#0057ae;\">http://www.opengeospatial.org/standards/kml</span></a>, o schema XML completo pode ser obtido em <a href=\"http://schemas.opengis.net/kml\"><span style=\" text-decoration: underline; color:#0057ae;\">http://schemas.opengis.net/kml</span></a>. </p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("aboutDialog", "Defini\303\247\303\265es", nullptr));
        textBrowser_3->setHtml(QCoreApplication::translate("aboutDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Sans Serif'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">As f\303\263rmulas utilizadas baseiam-se na aproxima\303\247\303\243o esf\303\251rica da terra com raio de 6.378,137 km (padr\303\243o WGS-84) ignorando distor\303\247\303\265es da ge\303\263ide, erro t\303\255pico do m\303\251todo na ordem de 0,3%.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">A interface foi desenhada v"
                        "isando a agilidade na entrada e transforma\303\247\303\243o de dados, as altera\303\247\303\265es s\303\243o imediatamente escritas no arquivo em uso (o que tem o nome ao lado do globo azul, no topo do quadro interno \303\240 janela). Existe uma pequena possibilidade de <span style=\" font-weight:600;\">perda de dados</span>, portanto <span style=\" font-weight:600;\">n\303\243o esque\303\247a</span> de fazer uma c\303\263pia de seguran\303\247a caso precise resgatar o arquivo original.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Caso seja inserido algum elemento pelos bot\303\265es que cont\303\251m um &quot;+&quot; sem carregar nenhum arquivo antes, ser\303\241 apresentado um di\303\241logo solicitando o nome do arquivo de destino, que pode conter a extens\303\243o d"
                        "o formato de sa\303\255da desejado, ou apenas o nome para a gera\303\247\303\243o do formato padr\303\243o (.kmz).</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Abrindo um novo arquivo ap\303\263s outro j\303\241 ter sido aberto far\303\241 com que os dados do arquivo antigo fiquem obsoletos (na cor cinza), um duplo click o rehabilitar\303\241 e trar\303\241 os dados para o arquivo de trabalho atual. Para remov\303\252-los da tela use o bot\303\243o direito 'limpa obsoletos'. Caso n\303\243o sejam rehabilitados, ser\303\243o automaticamente exclu\303\255dos.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; "
                        "margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Arquivos KML ou KMZ podem ser arrastados para a interface, para o execut\303\241vel ou serem indicados na linha de comando.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">As altera\303\247\303\265es no arquivo s\303\243o as m\303\255nimas poss\303\255veis, ele deve ser capaz de reconhecer \303\255cones de <span style=\" font-weight:600;\">pontos</span> acrescentadas ou alteradas por um browser terrestre como o GoogleEarth\302\256. Os itens podem ser promovidos e demovidos, ou seja, arrastados para outro grupo (Ponto, Feixe ou \303\201rea), e neste caso ser\303\243o redefinidos para estilos pr\303\251-formatados. Podem tamb\303\251m ser <span style=\" font-weight:600;\">copiados</span> segurando-se a"
                        " tecla &lt;Ctrl&gt; enquando s\303\243o arrastados.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Os itens de \303\241rea s\303\243o aproxima\303\247\303\265es para pol\303\255gonos e podem conter erros de posicionamento (quanto mais pontos, menores os erros). A defini\303\247\303\243o do pol\303\255gono \303\251 sempre recalculada, altera\303\247\303\265es neste pol\303\255gono feitas fora do programa ser\303\243o sobreescritas.</p>\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("aboutDialog", "Recomenda\303\247\303\265es", nullptr));
    } // retranslateUi

};

namespace Ui {
    class aboutDialog: public Ui_aboutDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTDIALOG_H
