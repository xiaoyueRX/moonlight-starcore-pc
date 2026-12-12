#pragma once

#include <QByteArray>
#include <QHostAddress>
#include <QObject>
#include <cstdint>

class QThread;
class MicStreamWorker;

struct StarCoreMicConfig
{
    bool enabled = false;
    QHostAddress hostAddress;
    uint16_t port = 0;
    uint32_t sessionId = 0;
    QByteArray token; // 16 bytes
};

class MicStream : public QObject
{
    Q_OBJECT

public:
    explicit MicStream(QObject *parent = nullptr);
    ~MicStream();

    void setStarCoreConfig(const StarCoreMicConfig& config);
    bool start();
    void stop();

private:
    QThread *m_thread;
    MicStreamWorker *m_worker;
    StarCoreMicConfig m_starCoreConfig;
};
