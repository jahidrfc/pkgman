#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QStandardItemModel>
#include "networker.h"
#include <iostream>
#include "rapidjson/document.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/prettywriter.h"
#include <string>
#include <QString>
#include "constants.h"

#ifndef STREAM_H
#define STREAM_H

class Stream
{
public:
    static void streamFileContext(std::string fileContext);
public:
    Stream();
};

#endif // STREAM_H
