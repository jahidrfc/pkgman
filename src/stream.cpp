#include <QObject>
#include <QString>
#include "stream.h"
#include "utils.h"


bool Stream::streaming() {
    return m_streaming;
}

void Stream::setStreaming(bool state) {
    m_streaming = state;
    emit streamingChanged();
}

QString Stream::fileContext() {
    return m_fileContext;
}

void Stream::setFileContext(QString path) {
    if (path != m_fileContext) {
        setStreaming(true);
        m_fileContext = path;
        emit fileContextChanged();
        inputStreamProcessor(path);
        setStreaming(false);
    }
}
