#pragma once
#ifndef STREAM_H
#define STREAM_H
#include <QObject>

class Stream: public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool streaming READ streaming WRITE setStreaming NOTIFY streamingChanged FINAL)
    Q_PROPERTY(QString fileContext READ fileContext WRITE setFileContext NOTIFY fileContextChanged FINAL)
public:
    static Stream& instance(QObject *parent = nullptr) {
        static Stream instance(parent);
        return instance;
    }
    bool streaming();
    void setStreaming(bool state);
    QString fileContext();
    void setFileContext(QString path);

signals:
    void streamingChanged();
    void fileContextChanged();

private:
    bool m_streaming;
    QString m_fileContext;
    explicit Stream(QObject *parent = nullptr) {}  // Private constructor
    Stream(const Stream&) = delete;  // Prevent copy
    void operator=(const Stream&) = delete;  // Prevent assignment
};
#endif // STREAM_H
