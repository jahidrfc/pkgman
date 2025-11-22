#include "stream.h"
#ifndef SIGINT_H
#define SIGINT_H

#include <QObject>

class SigInt : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString fileContext READ fileContext WRITE setFileContext NOTIFY fileContextChanged FINAL)
    Q_PROPERTY(bool isStreaming READ isStreaming WRITE setStreaming NOTIFY streamingStateChanged FINAL)

public:
    // data store all data here through various methods
    QString fileContext() const {return m_fileContext;}
    bool isStreaming() const {return m_isStreaming;}

    void setFileContext(QString value) {
        if (value != m_fileContext) {
            m_fileContext = value;
            emit fileContextChanged();
            //here up stream()
            setStreaming(true);
            Stream::streamFileContext(value.toStdString());
            setStreaming(false);
        }
    }
    void setStreaming(bool value) {
        if (value != m_isStreaming) {
            m_isStreaming = value;
            emit streamingStateChanged();
        }
    }
signals:
    void fileContextChanged();
    void streamingStateChanged();

private:
    QString m_fileContext;
    bool m_isStreaming;

public:
    // explicit SigInt(QObject *parent = nullptr);
    static SigInt& instance()
    {
        static SigInt instance; // Guaranteed to be destroyed.
        return instance;             // Instantiated on first use.
    }

    SigInt(SigInt const&) = delete; // Don't Implement
    void operator=(SigInt const&) = delete; // Don't implement

private:
    SigInt() {} // Constructor (has to be private)
};

#endif // SIGINT_H
