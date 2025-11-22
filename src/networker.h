#pragma once
#ifndef NETWORKER_H
#define NETWORKER_H
#include <QObject>
#include <QNetworkAccessManager>

class NetWorker: public QObject
{
    Q_OBJECT
public:
    explicit NetWorker(QObject *parent = nullptr);

signals:

public slots:
    void fetch(QString name, std::int32_t index);

private slots:
    void finished();

private:
     QNetworkAccessManager manager;
};

#endif // NETWORKER_H
