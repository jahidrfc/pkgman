#ifndef NETWORKER_H
#define NETWORKER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QStandardItemModel>
#include <iostream>
#include "rapidjson/document.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/prettywriter.h"
#include <string>
#include <fstream>
#include "listmodel.h"
#include <QString>
#include "constants.h"

#include <QDebug>

class NetWorker : public QObject
{
    Q_OBJECT
public:
    explicit NetWorker(QObject *parent = nullptr);

signals:

public slots:
    void getPackage(QString package_name, int index, QVariant qv);

private slots:
    void finished();

private:
    QNetworkAccessManager manager;
};

#endif // NETWORKER_H
