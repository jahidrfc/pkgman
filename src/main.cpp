#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "listmodel.h"
#include "stream.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    Stream& stream = Stream::instance();
    ListModel& list_model = ListModel::instance();
    QQmlContext *context = engine.rootContext();
    context->setContextProperty("stream",&stream);
    context->setContextProperty("list_model",&list_model);
    if (argc > 1 && argv[1] != nullptr) {
        stream.setFileContext(argv[1]);
    } //@TODO decide proper placement later <order-of-execution>
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("pkgman", "Main");

    return app.exec();
}
