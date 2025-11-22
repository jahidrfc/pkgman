#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QString>
#include <QStandardItemModel>
#include "networker.h"
#include "listmodel.h"
#include "sigint.h"
#include "constants.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    SigInt& sigint = SigInt::instance();
    ListModel& custardModel = ListModel::instance();
    Constants::Init();
    sigint.setFileContext(argc > 1 ? argv[1] : "");

    QQmlContext *context = engine.rootContext();
    context->setContextProperty("sigint",&sigint);
    context->setContextProperty("HocList",&custardModel);
    context->setContextProperty("sigint",&sigint);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("qttestm", "Main");

    return app.exec();
}
