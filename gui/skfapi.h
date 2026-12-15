#pragma once

#include <QByteArray>
#include <QLibrary>
#include <QString>
#include <QStringList>

#include <functional>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

using SkfHandle = HANDLE;

struct SkfVersion
{
    quint8 major = 0;
    quint8 minor = 0;
};

struct SkfDevInfo
{
    SkfVersion version;
    QString manufacturer;
    QString issuer;
    QString label;
    QString serialNumber;
    SkfVersion hwVersion;
    SkfVersion fwVersion;
    quint32 algSymCap = 0;
    quint32 algAsymCap = 0;
    quint32 algHashCap = 0;
    quint32 devAuthAlgId = 0;
    quint32 totalSpace = 0;
    quint32 freeSpace = 0;
    quint32 maxEccBufferSize = 0;
    quint32 maxBufferSize = 0;
    QByteArray reserved;
};

class SkfApi
{
public:
    SkfApi() = default;
    ~SkfApi();

    SkfApi(const SkfApi &) = delete;
    SkfApi &operator=(const SkfApi &) = delete;

    using TraceCallback = std::function<void(const QString &)>;

    bool load(const QString &filePath, QString *error = nullptr);
    void unload();
    bool isLoaded() const { return m_loaded; }
    QString loadedPath() const { return m_loadedPath; }

    void setTraceCallback(const TraceCallback &callback) { m_trace = callback; }

    bool hasFunction(const char *name);
    QFunctionPointer resolve(const char *name);

    long enumDev(QStringList &names, QString *error = nullptr);
    long connectDev(const QString &name, SkfHandle *dev, QString *error = nullptr);
    long disconnectDev(SkfHandle dev);
    long getDevState(const QString &name, quint32 *state, QString *error = nullptr);
    long getDevInfo(SkfHandle dev, SkfDevInfo &info, QByteArray *raw = nullptr,
                    QString *error = nullptr);
    long setLabel(SkfHandle dev, const QString &label, QString *error = nullptr);
    long devAuth(SkfHandle dev, const QByteArray &authData, QString *error = nullptr);

    long createApplication(SkfHandle dev, const QString &appName,
                           const QString &adminPin, quint32 adminPinRetryCount,
                           const QString &userPin, quint32 userPinRetryCount,
                           quint32 createFileRights, SkfHandle *app,
                           QString *error = nullptr);
    long enumApplication(SkfHandle dev, QStringList &names, QString *error = nullptr);
    long openApplication(SkfHandle dev, const QString &name, SkfHandle *app,
                         QString *error = nullptr);
    long closeApplication(SkfHandle app);
    long verifyPin(SkfHandle app, quint32 pinType, const QString &pin,
                   quint32 *retryCount, QString *error = nullptr);

    long genRandom(SkfHandle dev, quint32 length, QByteArray &out, QString *error = nullptr);

    long enumContainer(SkfHandle app, QStringList &names, QString *error = nullptr);
    long openContainer(SkfHandle app, const QString &name, SkfHandle *container,
                       QString *error = nullptr);
    long closeContainer(SkfHandle container);
    long getContainerType(SkfHandle container, quint32 *type, QString *error = nullptr);

    static QString errorText(long rv);
    static QString hex(long rv);

private:
    long fail(long rv, const char *what, QString *error) const;
    bool missing(const char *name, QString *error) const;
    void trace(const QString &message) const;

    QLibrary m_lib;
    QString m_loadedPath;
    bool m_loaded = false;
    TraceCallback m_trace;
};
