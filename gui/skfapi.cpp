#include "skfapi.h"

#include <cstddef>
#include <cstring>

namespace {

constexpr LONG kSarOk = 0;
constexpr LONG kBufferTooSmallVendor = 0x0A000020L; // SAR_BUFFER_TOO_SMALL
constexpr int kMaxListBytes = 4 * 1024 * 1024;

bool isBufferTooSmall(LONG rv)
{
    return rv == kBufferTooSmallVendor;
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

QString ptrText(const void *pointer)
{
    return QStringLiteral("0x%1")
        .arg(static_cast<qulonglong>(reinterpret_cast<quintptr>(pointer)), 16, 16,
             QLatin1Char('0'));
}

QString handleText(HANDLE handle)
{
    return ptrText(reinterpret_cast<const void *>(handle));
}

QString boolText(BOOL value)
{
    return value ? QStringLiteral("TRUE") : QStringLiteral("FALSE");
}

QString quoted(const QString &text)
{
    return QStringLiteral("\"%1\"").arg(text);
}

QString listText(const QStringList &list)
{
    return QStringLiteral("[%1]").arg(list.join(QStringLiteral(", ")));
}

QString bytesText(const QByteArray &data, int maxBytes = 64)
{
    const QByteArray shown = data.left(maxBytes);
    QString out;
    for (int i = 0; i < shown.size(); ++i) {
        if (i > 0)
            out += QLatin1Char(' ');
        out += QString::number(static_cast<quint8>(shown.at(i)), 16)
                   .toUpper()
                   .rightJustified(2, QLatin1Char('0'));
    }
    if (data.size() > maxBytes)
        out += QStringLiteral(" ... (%1 bytes)").arg(data.size());
    return out;
}

QString pinText(const QString &pin)
{
    return QStringLiteral("**** (len=%1)").arg(pin.size());
}

QString hex32(quint32 value)
{
    return QStringLiteral("0x")
           + QString::number(value, 16).toUpper().rightJustified(8, QLatin1Char('0'));
}

QString versionText(const SkfVersion &version)
{
    return QStringLiteral("%1.%2")
        .arg(QString::number(version.major), QString::number(version.minor));
}

const char *standardErrorName(quint32 code)
{
    switch (code) {
    case 0x0A000001: return "SAR_FAIL（操作失败）";
    case 0x0A000002: return "SAR_UNKNOWNERR（未知错误）";
    case 0x0A000003: return "SAR_NOTSUPPORTYETERR（暂不支持）";
    case 0x0A000004: return "SAR_FILEERR（文件错误）";
    case 0x0A000005: return "SAR_INVALIDHANDLEERR（无效句柄）";
    case 0x0A000006: return "SAR_INVALIDPARAMERR（无效参数）";
    case 0x0A000007: return "SAR_READFILEERR（读文件失败）";
    case 0x0A000008: return "SAR_WRITEFILEERR（写文件失败）";
    case 0x0A000009: return "SAR_NAMELENERR（名称长度错误）";
    case 0x0A00000A: return "SAR_KEYUSAGEERR（密钥用途错误）";
    case 0x0A00000B: return "SAR_MODULUSLENERR（模长错误）";
    case 0x0A00000C: return "SAR_NOTINITIALIZEERR（未初始化）";
    case 0x0A00000D: return "SAR_OBJERR（对象错误）";
    case 0x0A00000E: return "SAR_MEMORYERR（内存错误）";
    case 0x0A00000F: return "SAR_TIMEOUTERR（超时）";
    case 0x0A000010: return "SAR_INDATALENERR（输入数据长度错误）";
    case 0x0A000011: return "SAR_INDATAERR（输入数据错误）";
    case 0x0A000012: return "SAR_GENRANDERR（生成随机数失败）";
    case 0x0A000013: return "SAR_HASHOBJERR（摘要对象错误）";
    case 0x0A000014: return "SAR_HASHERR（摘要计算错误）";
    case 0x0A000015: return "SAR_GENRSAKEYERR（生成 RSA 密钥失败）";
    case 0x0A000016: return "SAR_RSAMODULUSLENERR（RSA 模长错误）";
    case 0x0A000017: return "SAR_CSPIMPRTPUBKEYERR（导入公钥失败）";
    case 0x0A000018: return "SAR_RSAENCERR（RSA 加密错误）";
    case 0x0A000019: return "SAR_RSADECERR（RSA 解密错误）";
    case 0x0A00001A: return "SAR_HASHNOTEQUALERR（摘要不一致）";
    case 0x0A00001B: return "SAR_KEYNOTFOUNTERR（未找到密钥）";
    case 0x0A00001C: return "SAR_CERTNOTFOUNTERR（未找到证书）";
    case 0x0A00001D: return "SAR_NOTEXPORTERR（不可导出）";
    case 0x0A00001E: return "SAR_DECRYPTPADERR（解密填充错误）";
    case 0x0A00001F: return "SAR_MACLENERR（MAC 长度错误）";
    case 0x0A000020: return "SAR_BUFFER_TOO_SMALL（缓冲区不足）";
    case 0x0A000021: return "SAR_KEYINFOTYPEERR（密钥信息类型错误）";
    case 0x0A000022: return "SAR_NOT_EVENTERR（不是事件）";
    case 0x0A000023: return "SAR_DEVICE_REMOVED（设备已移除）";
    case 0x0A000024: return "SAR_PIN_INCORRECT（PIN 不正确）";
    case 0x0A000025: return "SAR_PIN_LOCKED（PIN 已锁定）";
    case 0x0A000026: return "SAR_PIN_INVALID（PIN 无效）";
    case 0x0A000027: return "SAR_PIN_LEN_RANGE（PIN 长度越界）";
    case 0x0A000028: return "SAR_USER_ALREADY_LOGGED_IN（用户已登录）";
    case 0x0A000029: return "SAR_USER_PIN_NOT_INITIALIZED（用户 PIN 未初始化）";
    case 0x0A00002A: return "SAR_USER_TYPE_INVALID（用户类型无效）";
    case 0x0A00002B: return "SAR_APPLICATION_NAME_INVALID（应用名称无效）";
    case 0x0A00002C: return "SAR_APPLICATION_EXISTS（应用已存在）";
    case 0x0A00002D: return "SAR_USER_NOT_LOGGED_IN（用户未登录/未取得设备权限）";
    case 0x0A00002E: return "SAR_APPLICATION_NOT_EXISTS（应用不存在）";
    case 0x0A00002F: return "SAR_FILE_ALREADY_EXIST（文件已存在）";
    case 0x0A000030: return "SAR_NO_ROOM（空间不足）";
    case 0x0A000031: return "SAR_FILE_NOT_EXIST（文件不存在）";
    case 0x0A000032: return "SAR_REACH_MAX_CONTAINER_COUNT（容器数达到上限）";
    case 0x0A000033: return "SAR_SECURE_STATE_ALREADY_SET（安全状态已设置）";
    case 0x0A000034: return "SAR_SECURE_STATE_NOT_SET（安全状态未设置）";
    default: return nullptr;
    }
}

LONG failStatic(LONG rv, const char *what, QString *error)
{
    if (error)
        *error = QStringLiteral("%1 返回 %2")
                     .arg(QString::fromLatin1(what), SkfApi::errorText(rv));
    return rv;
}

template <typename Call>
LONG queryMultiSz(Call call, QStringList &names, const char *what,
                  const QString &callArgs, const char *listLabel,
                  QString *error, const std::function<void(const QString &)> &trace)
{
    names.clear();
    if (error)
        error->clear();

    const QString fn = QString::fromLatin1(what);
    const QString label = QString::fromLatin1(listLabel);
    const auto traceLine = [&trace](const QString &message) {
        if (trace)
            trace(message);
    };

    ULONG size = 0;
    traceLine(QStringLiteral("[SKF] %1(%2, szNameList=NULL, pulSize=%3) [查询长度]")
                  .arg(fn, callArgs, ptrText(&size)));
    LONG rv = call(nullptr, &size);
    if (rv != kSarOk && !isBufferTooSmall(rv)) {
        traceLine(QStringLiteral("[SKF] %1 -> %2, %3, pulSize=%4")
                      .arg(fn, SkfApi::errorText(rv), callArgs,
                           QString::number(size)));
        return failStatic(rv, what, error);
    }

    if (size == 0) {
        traceLine(QStringLiteral("[SKF] %1 -> %2, %3, pulSize=0, %4=[]")
                      .arg(fn, SkfApi::errorText(rv), callArgs, label));
        return kSarOk;
    }

    traceLine(QStringLiteral("[SKF] %1 -> %2, %3, pulSize=%4")
                  .arg(fn, SkfApi::errorText(rv), callArgs, QString::number(size)));

    if (size > static_cast<ULONG>(kMaxListBytes)) {
        traceLine(QStringLiteral("[SKF] %1 -> 列表长度异常：%2 字节")
                      .arg(fn, QString::number(size)));
        if (error)
            *error = QStringLiteral("%1 返回的列表长度异常（%2 字节）")
                         .arg(fn)
                         .arg(size);
        return -2;
    }

    for (int attempt = 0; attempt < 3; ++attempt) {
        QByteArray buf(static_cast<int>(size), '\0');
        ULONG got = size;
        traceLine(QStringLiteral("[SKF] %1(%2, szNameList=%3, *pulSize=%4) [读取列表]")
                      .arg(fn, callArgs, ptrText(buf.constData()),
                           QString::number(size)));
        rv = call(buf.data(), &got);
        if (rv == kSarOk) {
            names = parseMultiSz(buf.left(qMin(static_cast<int>(got), buf.size())));
            traceLine(QStringLiteral("[SKF] %1 -> %2, %3, pulSize=%4, %5=%6")
                          .arg(fn, SkfApi::errorText(rv), callArgs,
                               QString::number(got), label, listText(names)));
            if (error)
                error->clear();
            return kSarOk;
        }
        if (isBufferTooSmall(rv) && got > size) {
            traceLine(QStringLiteral("[SKF] %1 -> %2, %3, 需要 %4 字节，重试")
                          .arg(fn, SkfApi::errorText(rv), callArgs,
                               QString::number(got)));
            size = got;
            continue;
        }
        traceLine(QStringLiteral("[SKF] %1 -> %2, %3, pulSize=%4")
                      .arg(fn, SkfApi::errorText(rv), callArgs,
                           QString::number(got)));
        return failStatic(rv, what, error);
    }

    traceLine(QStringLiteral("[SKF] %1 -> 重试 3 次后仍失败").arg(fn));
    if (error)
        *error = QStringLiteral("%1 重试 3 次后仍失败").arg(fn);
    return kBufferTooSmallVendor;
}

using PFN_SKF_EnumDev = LONG(WINAPI *)(BOOL, LPSTR, ULONG *);
using PFN_SKF_CreateApplication = LONG(WINAPI *)(HANDLE, LPSTR, LPSTR, ULONG,
                                                 LPSTR, ULONG, ULONG, HANDLE *);
using PFN_SKF_ConnectDev = LONG(WINAPI *)(LPSTR, HANDLE *);
using PFN_SKF_DisConnectDev = LONG(WINAPI *)(HANDLE);
using PFN_SKF_GetDevState = LONG(WINAPI *)(LPSTR, ULONG *);
using PFN_SKF_GetDevInfo = LONG(WINAPI *)(HANDLE, void *);
using PFN_SKF_SetLabel = LONG(WINAPI *)(HANDLE, LPSTR);
using PFN_SKF_DevAuth = LONG(WINAPI *)(HANDLE, BYTE *, ULONG);
using PFN_SKF_EnumApplication = LONG(WINAPI *)(HANDLE, LPSTR, ULONG *);
using PFN_SKF_OpenApplication = LONG(WINAPI *)(HANDLE, LPSTR, HANDLE *);
using PFN_SKF_CloseApplication = LONG(WINAPI *)(HANDLE);
using PFN_SKF_VerifyPIN = LONG(WINAPI *)(HANDLE, ULONG, LPSTR, ULONG *);
using PFN_SKF_GenRandom = LONG(WINAPI *)(HANDLE, BYTE *, ULONG);
using PFN_SKF_EnumContainer = LONG(WINAPI *)(HANDLE, LPSTR, ULONG *);
using PFN_SKF_OpenContainer = LONG(WINAPI *)(HANDLE, LPSTR, HANDLE *);
using PFN_SKF_CloseContainer = LONG(WINAPI *)(HANDLE);
using PFN_SKF_GetContainerType = LONG(WINAPI *)(HANDLE, ULONG *);

// 厂家头文件 SKFDemo/SKFInterface.h 在 #pragma pack(push, 1) 下定义 DEVINFO：
//   VERSION Version（major/minor，2 字节）@0
//   Manufacturer[64]@2、Issuer[64]@66、Label[32]@130、SerialNumber[32]@162
//   VERSION HWVersion@194（2 字节）、VERSION FirmwareVersion@196（2 字节）
//   8 个 ULONG @198..229：AlgSymCap、AlgAsymCap、AlgHashCap、DevAuthAlgId、
//                         TotalSpace、FreeSpace、MaxECCBufferSize、MaxBufferSize
//   Reserved[64]@230
// 总长度 294 字节。
#pragma pack(push, 1)
struct RawDevInfo
{
    struct Version
    {
        BYTE major;
        BYTE minor;
    };
    Version version;
    char manufacturer[64];
    char issuer[64];
    char label[32];
    char serialNumber[32];
    Version hwVersion;
    Version fwVersion;
    ULONG algSymCap;
    ULONG algAsymCap;
    ULONG algHashCap;
    ULONG devAuthAlgId;
    ULONG totalSpace;
    ULONG freeSpace;
    ULONG maxEccBufferSize;
    ULONG maxBufferSize;
    BYTE reserved[64];
};
#pragma pack(pop)
constexpr int kDevInfoSize = sizeof(RawDevInfo);
static_assert(kDevInfoSize == 294, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, manufacturer) == 2, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, issuer) == 66, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, label) == 130, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, serialNumber) == 162, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, hwVersion) == 194, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, fwVersion) == 196, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, algSymCap) == 198, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, algAsymCap) == 202, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, algHashCap) == 206, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, devAuthAlgId) == 210, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, totalSpace) == 214, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, freeSpace) == 218, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, maxEccBufferSize) == 222, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, maxBufferSize) == 226, "unexpected DEVINFO layout");
static_assert(offsetof(RawDevInfo, reserved) == 230, "unexpected DEVINFO layout");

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

void SkfApi::trace(const QString &message) const
{
    if (m_trace)
        m_trace(message);
}

long SkfApi::enumDev(QStringList &names, QString *error)
{
    auto f = reinterpret_cast<PFN_SKF_EnumDev>(resolve("SKF_EnumDev"));
    if (!f) {
        missing("SKF_EnumDev", error);
        names.clear();
        return -1;
    }
    auto tracer = [this](const QString &line) { trace(line); };
    return queryMultiSz(
        [f](LPSTR buf, ULONG *size) { return f(TRUE, buf, size); },
        names, "SKF_EnumDev",
        QStringLiteral("bPresent=%1").arg(boolText(TRUE)),
        "devices", error, tracer);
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
    trace(QStringLiteral("[SKF] SKF_ConnectDev(szName=%1, phDev=%2)")
              .arg(quoted(name), handleText(handle)));
    const LONG rv = f(nameBytes.data(), &handle);
    trace(QStringLiteral("[SKF] SKF_ConnectDev -> %1, szName=%2, phDev=%3")
              .arg(errorText(rv), quoted(name), handleText(handle)));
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
    trace(QStringLiteral("[SKF] SKF_DisConnectDev(hDev=%1)").arg(handleText(dev)));
    const LONG rv = f(dev);
    trace(QStringLiteral("[SKF] SKF_DisConnectDev -> %1, hDev=%2")
              .arg(errorText(rv), handleText(dev)));
    return rv;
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
    trace(QStringLiteral("[SKF] SKF_GetDevState(szDevName=%1, pulDevState=%2 [0])")
              .arg(quoted(name), ptrText(&value)));
    const LONG rv = f(nameBytes.data(), &value);
    trace(QStringLiteral("[SKF] SKF_GetDevState -> %1, szDevName=%2, pulDevState=%3")
              .arg(errorText(rv), quoted(name), QString::number(value)));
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

    // 使用大于 DEVINFO（294 字节）的缓冲区，避免厂商结构体偏大时越界。
    QByteArray buffer(1024, '\0');
    trace(QStringLiteral("[SKF] SKF_GetDevInfo(hDev=%1, pDevInfo=%2)")
              .arg(handleText(dev), ptrText(buffer.constData())));
    const LONG rv = f(dev, buffer.data());
    if (rv != kSarOk) {
        trace(QStringLiteral("[SKF] SKF_GetDevInfo -> %1, hDev=%2, pDevInfo=%3")
                  .arg(errorText(rv), handleText(dev), ptrText(buffer.constData())));
        return fail(rv, "SKF_GetDevInfo", error);
    }

    const char *p = buffer.constData();
    auto readU8 = [p](int offset) -> quint8 {
        return static_cast<quint8>(p[offset]);
    };
    auto readU32 = [p](int offset) -> quint32 {
        quint32 value = 0;
        std::memcpy(&value, p + offset, sizeof(value));
        return value;
    };
    auto readVersion = [&readU8](int offset) {
        SkfVersion version;
        version.major = readU8(offset);
        version.minor = readU8(offset + 1);
        return version;
    };

    // 按厂家头文件的 packed DEVINFO 布局解析（见 RawDevInfo 注释）。
    info.version = readVersion(0);
    info.manufacturer = fixedString(p + 2, 64);
    info.issuer = fixedString(p + 66, 64);
    info.label = fixedString(p + 130, 32);
    info.serialNumber = fixedString(p + 162, 32);
    info.hwVersion = readVersion(194);
    info.fwVersion = readVersion(196);
    info.algSymCap = readU32(198);
    info.algAsymCap = readU32(202);
    info.algHashCap = readU32(206);
    info.devAuthAlgId = readU32(210);
    info.totalSpace = readU32(214);
    info.freeSpace = readU32(218);
    info.maxEccBufferSize = readU32(222);
    info.maxBufferSize = readU32(226);
    info.reserved = buffer.mid(230, 64);

    QString line = QStringLiteral(
        "[SKF] SKF_GetDevInfo -> %1, hDev=%2, pDevInfo=%3, Version=%4, Manufacturer=%5")
        .arg(errorText(rv), handleText(dev), ptrText(buffer.constData()),
             versionText(info.version), info.manufacturer);
    line += QStringLiteral(
        ", Issuer=%1, Label=%2, SerialNumber=%3, HWVersion=%4, FirmwareVersion=%5")
        .arg(info.issuer, info.label, info.serialNumber,
             versionText(info.hwVersion), versionText(info.fwVersion));
    line += QStringLiteral(
        ", AlgSymCap=%1, AlgAsymCap=%2, AlgHashCap=%3, DevAuthAlgId=%4")
        .arg(hex32(info.algSymCap), hex32(info.algAsymCap),
             hex32(info.algHashCap), hex32(info.devAuthAlgId));
    line += QStringLiteral(
        ", TotalSpace=%1, FreeSpace=%2, MaxECCBufferSize=%3, MaxBufferSize=%4, "
        "Reserved=%5")
        .arg(hex32(info.totalSpace), hex32(info.freeSpace),
             hex32(info.maxEccBufferSize), hex32(info.maxBufferSize),
             bytesText(info.reserved));
    trace(line);

    if (raw)
        *raw = buffer.left(kDevInfoSize);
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
    trace(QStringLiteral("[SKF] SKF_SetLabel(hDev=%1, szLabel=%2)")
              .arg(handleText(dev), quoted(label)));
    const LONG rv = f(dev, labelBytes.data());
    trace(QStringLiteral("[SKF] SKF_SetLabel -> %1, hDev=%2, szLabel=%3")
              .arg(errorText(rv), handleText(dev), quoted(label)));
    if (rv != kSarOk)
        return fail(rv, "SKF_SetLabel", error);
    return kSarOk;
}

long SkfApi::devAuth(SkfHandle dev, const QByteArray &authData, QString *error)
{
    if (error)
        error->clear();

    auto f = reinterpret_cast<PFN_SKF_DevAuth>(resolve("SKF_DevAuth"));
    if (!f) {
        missing("SKF_DevAuth", error);
        return -1;
    }
    if (authData.isEmpty()) {
        if (error)
            *error = QStringLiteral("设备认证数据不能为空");
        return -2;
    }

    QByteArray data = authData;
    trace(QStringLiteral("[SKF] SKF_DevAuth(hDev=%1, pbAuthData=%2, ulLen=%3)")
              .arg(handleText(dev), bytesText(data), QString::number(data.size())));
    const LONG rv = f(dev, reinterpret_cast<BYTE *>(data.data()),
                      static_cast<ULONG>(data.size()));
    trace(QStringLiteral("[SKF] SKF_DevAuth -> %1, hDev=%2, pbAuthData=%3, ulLen=%4")
              .arg(errorText(rv), handleText(dev), bytesText(data),
                   QString::number(data.size())));
    if (rv != kSarOk)
        return fail(rv, "SKF_DevAuth", error);
    return kSarOk;
}

long SkfApi::createApplication(SkfHandle dev, const QString &appName,
                               const QString &adminPin, quint32 adminPinRetryCount,
                               const QString &userPin, quint32 userPinRetryCount,
                               quint32 createFileRights, SkfHandle *app,
                               QString *error)
{
    if (error)
        error->clear();
    if (app)
        *app = nullptr;

    auto f = reinterpret_cast<PFN_SKF_CreateApplication>(resolve("SKF_CreateApplication"));
    if (!f) {
        missing("SKF_CreateApplication", error);
        return -1;
    }

    QByteArray appNameBytes = appName.toLocal8Bit();
    QByteArray adminPinBytes = adminPin.toLocal8Bit();
    QByteArray userPinBytes = userPin.toLocal8Bit();
    HANDLE handle = nullptr;

    auto argsText = [&]() {
        QString line = QStringLiteral(
            "hDev=%1, szAppName=%2, szAdminPin=%3, dwAdminPinRetryCount=%4")
            .arg(handleText(dev), quoted(appName), pinText(adminPin),
                 QString::number(adminPinRetryCount));
        line += QStringLiteral(
            ", szUserPin=%1, dwUserPinRetryCount=%2, dwCreateFileRights=%3, "
            "phApplication=%4")
            .arg(pinText(userPin), QString::number(userPinRetryCount),
                 hex32(createFileRights), handleText(handle));
        return line;
    };

    trace(QStringLiteral("[SKF] SKF_CreateApplication(%1)").arg(argsText()));
    const LONG rv = f(dev, appNameBytes.data(), adminPinBytes.data(),
                      static_cast<ULONG>(adminPinRetryCount), userPinBytes.data(),
                      static_cast<ULONG>(userPinRetryCount),
                      static_cast<ULONG>(createFileRights), &handle);
    trace(QStringLiteral("[SKF] SKF_CreateApplication -> %1, %2")
              .arg(errorText(rv), argsText()));
    if (rv != kSarOk)
        return fail(rv, "SKF_CreateApplication", error);
    if (app)
        *app = handle;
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
    auto tracer = [this](const QString &line) { trace(line); };
    return queryMultiSz(
        [f, dev](LPSTR buf, ULONG *size) { return f(dev, buf, size); },
        names, "SKF_EnumApplication",
        QStringLiteral("hDev=%1").arg(handleText(dev)),
        "apps", error, tracer);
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
    trace(QStringLiteral("[SKF] SKF_OpenApplication(hDev=%1, szAppName=%2, phApplication=%3)")
              .arg(handleText(dev), quoted(name), handleText(handle)));
    const LONG rv = f(dev, nameBytes.data(), &handle);
    trace(QStringLiteral("[SKF] SKF_OpenApplication -> %1, hDev=%2, szAppName=%3, phApplication=%4")
              .arg(errorText(rv), handleText(dev), quoted(name), handleText(handle)));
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
    trace(QStringLiteral("[SKF] SKF_CloseApplication(hApplication=%1)").arg(handleText(app)));
    const LONG rv = f(app);
    trace(QStringLiteral("[SKF] SKF_CloseApplication -> %1, hApplication=%2")
              .arg(errorText(rv), handleText(app)));
    return rv;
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
    trace(QStringLiteral("[SKF] SKF_VerifyPIN(hApplication=%1, ulPINType=%2, szPIN=%3, pulRetryCount=%4 [0])")
              .arg(handleText(app), QString::number(pinType), pinText(pin),
                   ptrText(&retry)));
    const LONG rv = f(app, pinType, pinBytes.data(), &retry);
    trace(QStringLiteral("[SKF] SKF_VerifyPIN -> %1, hApplication=%2, ulPINType=%3, szPIN=%4, pulRetryCount=%5")
              .arg(errorText(rv), handleText(app), QString::number(pinType),
                   pinText(pin), QString::number(retry)));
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
    trace(QStringLiteral("[SKF] SKF_GenRandom(hDev=%1, pbRandom=%2, ulRandomLen=%3)")
              .arg(handleText(dev), ptrText(buffer.constData()), QString::number(length)));
    const LONG rv = f(dev, reinterpret_cast<BYTE *>(buffer.data()), length);
    trace(QStringLiteral("[SKF] SKF_GenRandom -> %1, hDev=%2, pbRandom=%3, ulRandomLen=%4, data=%5")
              .arg(errorText(rv), handleText(dev), ptrText(buffer.constData()),
                   QString::number(length), bytesText(buffer)));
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
    auto tracer = [this](const QString &line) { trace(line); };
    return queryMultiSz(
        [f, app](LPSTR buf, ULONG *size) { return f(app, buf, size); },
        names, "SKF_EnumContainer",
        QStringLiteral("hApp=%1").arg(handleText(app)),
        "containers", error, tracer);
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
    trace(QStringLiteral("[SKF] SKF_OpenContainer(hApp=%1, szContainerName=%2, phContainer=%3)")
              .arg(handleText(app), quoted(name), handleText(handle)));
    const LONG rv = f(app, nameBytes.data(), &handle);
    trace(QStringLiteral("[SKF] SKF_OpenContainer -> %1, hApp=%2, szContainerName=%3, phContainer=%4")
              .arg(errorText(rv), handleText(app), quoted(name), handleText(handle)));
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
    trace(QStringLiteral("[SKF] SKF_CloseContainer(hContainer=%1)")
              .arg(handleText(container)));
    const LONG rv = f(container);
    trace(QStringLiteral("[SKF] SKF_CloseContainer -> %1, hContainer=%2")
              .arg(errorText(rv), handleText(container)));
    return rv;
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
    trace(QStringLiteral("[SKF] SKF_GetContainerType(hContainer=%1, pulContainerType=%2 [0])")
              .arg(handleText(container), ptrText(&value)));
    const LONG rv = f(container, &value);
    trace(QStringLiteral("[SKF] SKF_GetContainerType -> %1, hContainer=%2, pulContainerType=%3")
              .arg(errorText(rv), handleText(container), hex32(value)));
    if (rv != kSarOk)
        return fail(rv, "SKF_GetContainerType", error);
    if (type)
        *type = value;
    return kSarOk;
}

QString SkfApi::errorText(long rv)
{
    if (rv == -1)
        return hex(rv) + QStringLiteral(" 未找到导出函数");
    const quint32 code = static_cast<quint32>(rv);
    if (code == 0)
        return hex(rv) + QStringLiteral(" SAR_OK（成功）");
    if (code == 0x0F00000B)
        return hex(rv)
               + QStringLiteral(" 厂商错误码（常见于缺少 UKeySC.dll，或未检测到设备）");
    if (const char *name = standardErrorName(code))
        return hex(rv) + QLatin1Char(' ') + QString::fromUtf8(name);
    return hex(rv) + QStringLiteral(" 未知错误码");
}

QString SkfApi::hex(long rv)
{
    return QStringLiteral("0x")
           + QString::number(static_cast<quint32>(rv), 16)
                 .toUpper()
                 .rightJustified(8, QLatin1Char('0'));
}
