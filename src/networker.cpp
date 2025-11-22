#include <QNetworkRequest>
#include <QNetworkAccessManager>
#include <QObject>
#include <QNetworkReply>
#include "networker.h"
#include "constants.h"
#include "utils.h"

NetWorker::NetWorker(QObject *parent)
    : QObject{parent},
    manager(this)
{}

void NetWorker::fetch(QString name, std::int32_t index) {
     QNetworkRequest request = QNetworkRequest(baseURL + name);
     request.setRawHeader("Accept",acceptHeader.toStdString().c_str());
     QNetworkReply *reply = manager.get(request);
     reply->setProperty("index",index);
     QObject::connect(reply, &QNetworkReply::finished, this, &NetWorker::finished);
}

void NetWorker::finished() {
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    QByteArray data = reply->readAll();
    const std::int32_t index = reply->property("index").toInt();
    versionHistoryProcessor(data, index);
}
