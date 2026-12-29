#include "stylefold.h"
#include "networkicon.h"

#include <iostream>
#include <QDebug>

NetworkIcon::NetworkIcon(QIcon *newni)
{
    ni = newni;
    nam = new QNetworkAccessManager();
    connect(nam, SIGNAL(finished(QNetworkReply*)),
            this, SLOT(finishedSlot(QNetworkReply*)));
}

void NetworkIcon::request(QUrl url)
{
    if ( ! url.isEmpty() )
        nam->get(QNetworkRequest(url));
}

void NetworkIcon::finishedSlot(QNetworkReply *reply )
{
    if (reply->error() != QNetworkReply::NoError ) {
        qDebug() << "Error bringing icon: " << reply->errorString().toStdString();
    } else {
        QImageReader imageReader(reply);
        QImage pic = imageReader.read();
        QIcon i = QIcon(QPixmap::fromImage(pic));
        i.swap( *ni );
        emit requestDone();
    }
    this->~NetworkIcon();
}
