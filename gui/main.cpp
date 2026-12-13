#include "mainwindow.h"
#include "skfapi.h"
#include "skfexports.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QTimer>

#include <cstring>

namespace {

bool hasArgument(int argc, char **argv, const char *flag)
{
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], flag) == 0)
            return true;
    }
    return false;
}

int runSelfTest()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString dllPath = appDir + QStringLiteral("/WTSKFInterface_x64.dll");

    QFile logFile(appDir + QStringLiteral("/self-test.log"));
    if (!logFile.open(QIODevice::WriteOnly | QIODevice::Text))
        return 1;

    QTextStream out(&logFile);
    out << "SKFTools self-test\n";
    out << "Qt: " << qVersion() << "\n";
    out << "Pointer size: " << (sizeof(void *) * 8) << " bit\n";
    out << "DLL path: " << QDir::toNativeSeparators(dllPath) << "\n";

    SkfApi api;
    api.setTraceCallback([&out](const QString &line) { out << line << "\n"; });
    QString error;
    const bool loaded = api.load(dllPath, &error);
    out << "DLL load: " << (loaded ? "OK" : "FAIL");
    if (!loaded)
        out << " - " << error;
    out << "\n";
    if (!loaded) {
        out << "result: FAIL\n";
        out.flush();
        return 1;
    }

    int named = 0;
    int resolved = 0;
    int missing = 0;
    for (const SkfExportInfo &info : kSkfExports) {
        if (!info.name)
            continue;
        ++named;
        if (api.hasFunction(info.name)) {
            ++resolved;
        } else {
            ++missing;
            out << "missing export: " << info.name << "\n";
        }
    }
    out << "Exports: named=" << named << " resolved=" << resolved << " missing=" << missing << "\n";

    QStringList devices;
    const long rv = api.enumDev(devices, &error);
    out << "SKF_EnumDev: " << (rv == 0 ? "OK" : "FAIL") << " rv=" << SkfApi::hex(rv);
    if (rv != 0)
        out << " (" << error << ")";
    out << "\n";
    out << "Devices: " << devices.size();
    if (!devices.isEmpty())
        out << " - " << devices.join(QStringLiteral(", "));
    out << "\n";

    // 有设备时顺带验证 GUI 使用的常用接口；无设备不影响自检结果。
    bool opsOk = true;
    if (!devices.isEmpty()) {
        SkfHandle dev = nullptr;
        QString opError;
        const long crv = api.connectDev(devices.first(), &dev, &opError);
        out << "SKF_ConnectDev: " << (crv == 0 ? "OK" : "FAIL")
            << " rv=" << SkfApi::hex(crv);
        if (crv != 0)
            out << " (" << opError << ")";
        out << "\n";
        opsOk = opsOk && (crv == 0);

        if (crv == 0) {
            quint32 state = 0;
            const long srv = api.getDevState(devices.first(), &state);
            out << "SKF_GetDevState: " << (srv == 0 ? "OK" : "FAIL")
                << " state=" << state << "\n";
            opsOk = opsOk && (srv == 0);

            SkfDevInfo info;
            QByteArray raw;
            const long irv = api.getDevInfo(dev, info, &raw);
            out << "SKF_GetDevInfo: " << (irv == 0 ? "OK" : "FAIL");
            if (irv == 0) {
                out << " manufacturer=" << info.manufacturer
                    << " label=" << info.label
                    << " sn=" << info.serialNumber;
            }
            out << "\n";
            opsOk = opsOk && (irv == 0);

            QStringList apps;
            const long arv = api.enumApplication(dev, apps);
            out << "SKF_EnumApplication: " << (arv == 0 ? "OK" : "FAIL")
                << " count=" << apps.size();
            if (!apps.isEmpty())
                out << " apps=" << apps.join(QStringLiteral(", "));
            out << "\n";
            opsOk = opsOk && (arv == 0);

            QByteArray random;
            const long rrv = api.genRandom(dev, 8, random);
            out << "SKF_GenRandom: " << (rrv == 0 ? "OK" : "FAIL")
                << " bytes=" << random.size() << "\n";
            opsOk = opsOk && (rrv == 0);

            const long drv = api.disconnectDev(dev);
            out << "SKF_DisConnectDev: " << (drv == 0 ? "OK" : "FAIL") << "\n";
            opsOk = opsOk && (drv == 0);
        }
    }

    // 自检关注“软件与接口是否就绪”；没有插入设备不应判定为失败。
    const bool pass = (missing == 0 && opsOk);
    out << "result: " << (pass ? "PASS" : "FAIL") << "\n";
    if (rv != 0) {
        out << "note: SKF_EnumDev failed; a usable device may be absent, "
               "or the SCardSvr smart card service is not running\n";
    }
    out.flush();
    logFile.close();
    return pass ? 0 : 1;
}

} // namespace

int main(int argc, char *argv[])
{
    if (hasArgument(argc, argv, "--self-test")) {
        QCoreApplication app(argc, argv);
        return runSelfTest();
    }

    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("SKFTools"));
    QApplication::setApplicationVersion(QStringLiteral("1.0"));

    MainWindow window;
    window.show();

    if (hasArgument(argc, argv, "--screenshot")) {
        const QString path = QCoreApplication::applicationDirPath()
                             + QStringLiteral("/gui-screenshot.png");
        QTimer::singleShot(800, &app, [&window, path]() {
            window.grab().save(path);
            QCoreApplication::quit();
        });
    } else if (hasArgument(argc, argv, "--smoke-test")) {
        QTimer::singleShot(800, &app, []() {
            QCoreApplication::quit();
        });
    }

    return app.exec();
}
