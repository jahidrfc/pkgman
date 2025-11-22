#include "sigint.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>

// SigInt::SigInt(QObject *parent)
//     : QObject{parent}
// {}

int x() {
    const QString filename = "data.json";

    // Step 1: Open the file and read JSON content
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open file:" << filename;
        return -1;
    }

    QByteArray fileContent = file.readAll();
    file.close();
    QJsonDocument qdoc = QJsonDocument::fromJson("");
    // qdoc["dfdf"] = QJsonValue("dfdf");
    auto qj = qdoc.object();
    qj["sdfsd"] = "sdfsd";
    qj["dfdf"].toObject()["dsfsdf"] = "dsfsdf";
    QJsonArray qa;
    qa.append("sdfsd");
    qa.append(1242);
}
