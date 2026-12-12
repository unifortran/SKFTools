#include "skfapi.h"

#include <cstring>

namespace {

constexpr LONG kSarOk = 0;
constexpr LONG kBufferTooSmallVendor = 0x0A000020L; // 本 DLL 实测返回值
constexpr LONG kBufferTooSmallCommon = 0x0A000026L; // GM/T 0016 常见值
constexpr int kMaxListBytes = 4 * 1024 * 1024;

bool isBufferTooSmall(LONG rv)
{
    return rv == kBufferTooSmallVendor || rv == kBufferTooSmallCommon;
}

int boundedLen(const char *s, int max)
{
    int n = 0;
    while (n < max && s[n] != '\0')
        ++n;
    return n;
}

QStringList parseMultiSz(const QByteArray &buf)
{
    QStringList list;
    int offset = 0;
    while (offset < buf.size()) {
        const int len = boundedLen(buf.constData() + offset, buf.size() - offset);
        if (len == 0)
            break;
        list << QString::fromLocal8Bit(buf.constData() + offset, len);
        offset += len + 1;
    }
    return list;
}

QString fixedString(const char *p, int max)
{
    return QString::fromLocal8Bit(p, boundedLen(p, max));
}

LONG failStatic(LONG rv, const char *what, QString *error)
{
    if (error)
        *error = QStringLiteral("%1 返回 %2")
                     .arg(QString::fromLatin1(what), SkfApi::errorText(rv));
    return rv;
}

template <typename Call>
LONG queryMultiSz(Call call, QStringList &names, const char *what, QString *error)
{
    names.clear();
    if (error)
        error->clear();

    ULONG size = 0;
    LONG rv = call(nullptr, &size);
    if (rv != kSarOk && !isBufferTooSmall(rv))
        return failStatic(rv, what, error);

    if (size == 0)
        return kSarOk;

    if (size > static_cast<ULONG>(kMaxListBytes)) {
        if (error)
            *error = QStringLiteral("%1 返回的列表长度异常（%2 字节）")
                         .arg(QString::fromLatin1(what))
                         .arg(size);
        return -2;
    }

    for (int attempt = 0; attempt < 3; ++attempt) {
        QByteArray buf(static_cast<int>(size), '\0');
        ULONG got = size;
        rv = call(buf.data(), &got);
        if (rv == kSarOk) {
            names = parseMultiSz(buf.left(qMin(static_cast<int>(got), buf.size())));
            if (error)
                error->clear();
            return kSarOk;
        }
        if (isBufferTooSmall(rv) && got > size) {
            size = got;
            continue;
        }
        return failStatic(rv, what, error);
    }

    if (error)
        *error = QStringLiteral("%1 重试 3 次后仍失败").arg(QString::fromLatin1(what));
    return kBufferTooSmallVendor;
}

using PFN_SKF_EnumDev = LONG(WINAPI *)(BOOL, LPSTR, ULONG *);
using PFN_SKF_ConnectDev = LONG(WINAPI *)(LPSTR, HANDLE *);
using PFN_SKF_DisConnectDev = LONG(WINAPI *)(HANDLE);
using PFN_SKF_GetDevState = LONG(WINAPI *)(LPSTR, ULONG *);
using PFN_SKF_GetDevInfo = LONG(WINAPI *)(HANDLE, void *);
using PFN_SKF_SetLabel = LONG(WINAPI *)(HANDLE, LPSTR);
using PFN_SKF_EnumApplication = LONG(WINAPI *)(HANDLE, LPSTR, ULONG *);
using PFN_SKF_OpenApplication = LONG(WINAPI *)(HANDLE, LPSTR, HANDLE *);
using PFN_SKF_CloseApplication = LONG(WINAPI *)(HANDLE);
using PFN_SKF_VerifyPIN = LONG(WINAPI *)(HANDLE, ULONG, LPSTR, ULONG *);
using PFN_SKF_GenRandom = LONG(WINAPI *)(HANDLE, BYTE *, ULONG);
using PFN_SKF_EnumContainer = LONG(WINAPI *)(HANDLE, LPSTR, ULONG *);
using PFN_SKF_OpenContainer = LONG(WINAPI *)(HANDLE, LPSTR, HANDLE *);
using PFN_SKF_CloseContainer = LONG(WINAPI *)(HANDLE);
using PFN_SKF_GetContainerType = LONG(WINAPI *)(HANDLE, ULONG *);

struct RawDevInfo
{
    ULONG version;
    char manufacturer[64];
    char issuer[64];
    char label[32];
    char serialNumber[32];
    ULONG hwVersion;
    ULONG fwVersion;
    ULONG algoCapability;
    ULONG symAlgoCapability;
    ULONG asymAlgoCapability;
    ULONG extCapability;
    ULONG reserved;
};
static_assert(sizeof(RawDevInfo) == 224, "unexpected DEVINFO layout");

} // namespace

SkfApi::~SkfApi()
{
    unload();
}

bool SkfApi::load(const QString &filePath, QString *error)
{
    unload();
    m_lib.setFileName(filePath);
    if (!m_lib.load()) {
        if (error)
            *error = QStringLiteral("加载 %1 失败：%2").arg(filePath, m_lib.errorString());
        return false;
    }
    m_loaded = true;
    m_loadedPath = filePath;
    if (error)
        error->clear();
    return true;
}

void SkfApi::unload()
{
    if (m_lib.isLoaded())
        m_lib.unload();
    m_loaded = false;
    m_loadedPath.clear();
}

QFunctionPointer SkfApi::resolve(const char *name)
{
    if (!m_loaded)
        return nullptr;
    return m_lib.resolve(name);
}

bool SkfApi::hasFunction(const char *name)
{
    return resolve(name) != nullptr;
}

long SkfApi::fail(long rv, const char *what, QString *error) const
{
    return failStatic(static_cast<LONG>(rv), what, error);
}

bool SkfApi::missing(const char *name, QString *error) const
{
    if (error)
        *error = QStringLiteral("未找到导出函数 %1").arg(QString::fromLatin1(name));
    return false;
}

long SkfApi::enumDev(QStringList &names, QString *error)
{
    auto f = reinterpret_cast<PFN_SKF_EnumDev>(resolve("SKF_EnumDev"));
    if (!f) {
        missing("SKF_EnumDev", error);
        names.clear();
        return -1;
    }
    return queryMultiSz(
        [f](LPSTR buf, ULONG *size) { return f(TRUE, buf, size); },
        names, "SKF_EnumDev", error);
}

long SkfApi::connectDev(const QString &name, SkfHandle *dev, QString *error)
{
    if (error)
        error->clear();
    if (dev)
        *dev = nullptr;

    auto f = reinterpret_cast<PFN_SKF_ConnectDev>(resolve("SKF_ConnectDev"));
    if (!f) {
        missing("SKF_ConnectDev", error);
        return -1;
    }

    QByteArray nameBytes = name.toLocal8Bit();
    HANDLE handle = nullptr;
    const LONG rv = f(nameBytes.data(), &handle);
    if (rv != kSarOk)
        return fail(rv, "SKF_ConnectDev", error);
    if (dev)
        *dev = handle;
    return kSarOk;
}

long SkfApi::disconnectDev(SkfHandle dev)
{
    auto f = reinterpret_cast<PFN_SKF_DisConnectDev>(resolve("SKF_DisConnectDev"));
    if (!f)
        return -1;
    return f(dev);
}

long SkfApi::getDevState(const QString &name, quint32 *state, QString *error)
{
    if (error)
        error->clear();
    if (state)
        *state = 0;

    auto f = reinterpret_cast<PFN_SKF_GetDevState>(resolve("SKF_GetDevState"));
    if (!f) {
        missing("SKF_GetDevState", error);
        return -1;
    }

    QByteArray nameBytes = name.toLocal8Bit();
    ULONG value = 0;
    const LONG rv = f(nameBytes.data(), &value);
    if (rv != kSarOk)
        return fail(rv, "SKF_GetDevState", error);
    if (state)
        *state = value;
    return kSarOk;
}

long SkfApi::getDevInfo(SkfHandle dev, SkfDevInfo &info, QByteArray *raw, QString *error)
{
    if (error)
        error->clear();
    if (raw)
        raw->clear();

    auto f = reinterpret_cast<PFN_SKF_GetDevInfo>(resolve("SKF_GetDevInfo"));
    if (!f) {
        missing("SKF_GetDevInfo", error);
        return -1;
    }

    // 使用大于 DEVINFO（224 字节）的缓冲区，避免厂商结构体偏大时越界。
    QByteArray buffer(1024, '\0');
    const LONG rv = f(dev, buffer.data());
    if (rv != kSarOk)
        return fail(rv, "SKF_GetDevInfo", error);

    const char *p = buffer.constData();
    auto readU32 = [p](int offset) -> quint32 {
        quint32 value = 0;
        std::memcpy(&value, p + offset, sizeof(value));
        return value;
    };

    info.version = readU32(0);
    info.manufacturer = fixedString(p + 4, 64);
    info.issuer = fixedString(p + 68, 64);
    info.label = fixedString(p + 132, 32);
    info.serialNumber = fixedString(p + 164, 32);
    info.hwVersion = readU32(196);
    info.fwVersion = readU32(200);
    info.algoCapability = readU32(204);
    info.symAlgoCapability = readU32(208);
    info.asymAlgoCapability = readU32(212);
    info.extCapability = readU32(216);
    info.reserved = readU32(220);

    if (raw)
        *raw = buffer.left(256);
    return kSarOk;
}

long SkfApi::setLabel(SkfHandle dev, const QString &label, QString *error)
{
    if (error)
        error->clear();

    auto f = reinterpret_cast<PFN_SKF_SetLabel>(resolve("SKF_SetLabel"));
    if (!f) {
        missing("SKF_SetLabel", error);
        return -1;
    }

    QByteArray labelBytes = label.toLocal8Bit();
    const LONG rv = f(dev, labelBytes.data());
    if (rv != kSarOk)
        return fail(rv, "SKF_SetLabel", error);
    return kSarOk;
}

long SkfApi::enumApplication(SkfHandle dev, QStringList &names, QString *error)
{
    auto f = reinterpret_cast<PFN_SKF_EnumApplication>(resolve("SKF_EnumApplication"));
    if (!f) {
        missing("SKF_EnumApplication", error);
        names.clear();
        return -1;
    }
    return queryMultiSz(
        [f, dev](LPSTR buf, ULONG *size) { return f(dev, buf, size); },
        names, "SKF_EnumApplication", error);
}

long SkfApi::openApplication(SkfHandle dev, const QString &name, SkfHandle *app,
                             QString *error)
{
    if (error)
        error->clear();
    if (app)
        *app = nullptr;

    auto f = reinterpret_cast<PFN_SKF_OpenApplication>(resolve("SKF_OpenApplication"));
    if (!f) {
        missing("SKF_OpenApplication", error);
        return -1;
    }

    QByteArray nameBytes = name.toLocal8Bit();
    HANDLE handle = nullptr;
    const LONG rv = f(dev, nameBytes.data(), &handle);
    if (rv != kSarOk)
        return fail(rv, "SKF_OpenApplication", error);
    if (app)
        *app = handle;
    return kSarOk;
}

long SkfApi::closeApplication(SkfHandle app)
{
    auto f = reinterpret_cast<PFN_SKF_CloseApplication>(resolve("SKF_CloseApplication"));
    if (!f)
        return -1;
    return f(app);
}

long SkfApi::verifyPin(SkfHandle app, quint32 pinType, const QString &pin,
                       quint32 *retryCount, QString *error)
{
    if (error)
        error->clear();
    if (retryCount)
        *retryCount = 0;

    auto f = reinterpret_cast<PFN_SKF_VerifyPIN>(resolve("SKF_VerifyPIN"));
    if (!f) {
        missing("SKF_VerifyPIN", error);
        return -1;
    }

    QByteArray pinBytes = pin.toLocal8Bit();
    ULONG retry = 0;
    const LONG rv = f(app, pinType, pinBytes.data(), &retry);
    if (retryCount)
        *retryCount = retry;
    if (rv != kSarOk)
        return fail(rv, "SKF_VerifyPIN", error);
    return kSarOk;
}

long SkfApi::genRandom(SkfHandle dev, quint32 length, QByteArray &out, QString *error)
{
    if (error)
        error->clear();
    out.clear();

    auto f = reinterpret_cast<PFN_SKF_GenRandom>(resolve("SKF_GenRandom"));
    if (!f) {
        missing("SKF_GenRandom", error);
        return -1;
    }
    if (length == 0 || length > static_cast<quint32>(kMaxListBytes)) {
        if (error)
            *error = QStringLiteral("随机数长度无效：%1").arg(length);
        return -2;
    }

    QByteArray buffer(static_cast<int>(length), '\0');
    const LONG rv = f(dev, reinterpret_cast<BYTE *>(buffer.data()), length);
    if (rv != kSarOk)
        return fail(rv, "SKF_GenRandom", error);
    out = buffer;
    return kSarOk;
}

long SkfApi::enumContainer(SkfHandle app, QStringList &names, QString *error)
{
    auto f = reinterpret_cast<PFN_SKF_EnumContainer>(resolve("SKF_EnumContainer"));
    if (!f) {
        missing("SKF_EnumContainer", error);
        names.clear();
        return -1;
    }
    return queryMultiSz(
        [f, app](LPSTR buf, ULONG *size) { return f(app, buf, size); },
        names, "SKF_EnumContainer", error);
}

long SkfApi::openContainer(SkfHandle app, const QString &name, SkfHandle *container,
                           QString *error)
{
    if (error)
        error->clear();
    if (container)
        *container = nullptr;

    auto f = reinterpret_cast<PFN_SKF_OpenContainer>(resolve("SKF_OpenContainer"));
    if (!f) {
        missing("SKF_OpenContainer", error);
        return -1;
    }

    QByteArray nameBytes = name.toLocal8Bit();
    HANDLE handle = nullptr;
    const LONG rv = f(app, nameBytes.data(), &handle);
    if (rv != kSarOk)
        return fail(rv, "SKF_OpenContainer", error);
    if (container)
        *container = handle;
    return kSarOk;
}

long SkfApi::closeContainer(SkfHandle container)
{
    auto f = reinterpret_cast<PFN_SKF_CloseContainer>(resolve("SKF_CloseContainer"));
    if (!f)
        return -1;
    return f(container);
}

long SkfApi::getContainerType(SkfHandle container, quint32 *type, QString *error)
{
    if (error)
        error->clear();
    if (type)
        *type = 0;

    auto f = reinterpret_cast<PFN_SKF_GetContainerType>(resolve("SKF_GetContainerType"));
    if (!f) {
        missing("SKF_GetContainerType", error);
        return -1;
    }

    ULONG value = 0;
    const LONG rv = f(container, &value);
    if (rv != kSarOk)
        return fail(rv, "SKF_GetContainerType", error);
    if (type)
        *type = value;
    return kSarOk;
}

QString SkfApi::errorText(long rv)
{
    switch (static_cast<quint32>(rv)) {
    case 0x00000000:
        return hex(rv) + QStringLiteral(" SAR_OK（成功）");
    case 0x0A000001:
        return hex(rv) + QStringLiteral(" SAR_FAIL（操作失败）");
    case 0x0A000020:
        return hex(rv) + QStringLiteral(" SAR_BUFFER_TOO_SMALL（缓冲区不足，本 DLL 实测）");
    case 0x0A000026:
        return hex(rv) + QStringLiteral(" SAR_BUFFER_TOO_SMALL（缓冲区不足，常见值）");
    case 0x0F00000B:
        return hex(rv)
               + QStringLiteral(" 厂商错误码（常见于缺少 UKeySC.dll，或未检测到设备）");
    default:
        return hex(rv) + QStringLiteral(" 未知错误码");
    }
}

QString SkfApi::hex(long rv)
{
    return QStringLiteral("0x")
           + QString::number(static_cast<quint32>(rv), 16)
                 .toUpper()
                 .rightJustified(8, QLatin1Char('0'));
}
