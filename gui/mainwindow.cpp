#include "mainwindow.h"

#include "skfexports.h"

#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QCloseEvent>
#include <QComboBox>
#include <QCoreApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QDockWidget>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTextStream>
#include <QTime>
#include <QVBoxLayout>

namespace {

QString hex32(quint32 value)
{
    return QStringLiteral("0x")
           + QString::number(value, 16).toUpper().rightJustified(8, QLatin1Char('0'));
}

QString hexN(quint32 value, int width)
{
    return QStringLiteral("0x")
           + QString::number(value, 16).toUpper().rightJustified(width, QLatin1Char('0'));
}

QByteArray parseHexBytes(const QString &text, bool *ok)
{
    QString filtered;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c.isSpace() || c == QLatin1Char(':'))
            continue;
        if (c == QLatin1Char('0') && i + 1 < text.size()
            && (text.at(i + 1) == QLatin1Char('x')
                || text.at(i + 1) == QLatin1Char('X'))) {
            ++i;
            continue;
        }
        filtered.append(c);
    }
    if (filtered.isEmpty() || filtered.size() % 2 != 0) {
        if (ok)
            *ok = false;
        return {};
    }

    QByteArray out;
    out.reserve(filtered.size() / 2);
    for (int i = 0; i < filtered.size(); i += 2) {
        bool byteOk = false;
        const int value = filtered.mid(i, 2).toInt(&byteOk, 16);
        if (!byteOk) {
            if (ok)
                *ok = false;
            return {};
        }
        out.append(static_cast<char>(value));
    }
    if (ok)
        *ok = true;
    return out;
}

QString handleText(SkfHandle handle)
{
    return QStringLiteral("0x")
           + QString::number(reinterpret_cast<quintptr>(handle), 16).toUpper();
}

QString formatHex(const QByteArray &data)
{
    QString out;
    for (int i = 0; i < data.size(); ++i) {
        if (i > 0 && i % 16 == 0)
            out += QLatin1Char('\n');
        out += QString::number(static_cast<quint8>(data.at(i)), 16)
                   .toUpper()
                   .rightJustified(2, QLatin1Char('0'));
        if (i + 1 < data.size())
            out += QLatin1Char(' ');
    }
    return out;
}

QString hexDump(const QByteArray &data, int maxBytes = 256)
{
    const QByteArray d = data.left(maxBytes);
    QString out;
    for (int i = 0; i < d.size(); i += 16) {
        out += QStringLiteral("%1  ").arg(i, 8, 16, QLatin1Char('0')).toUpper();
        for (int j = 0; j < 16; ++j) {
            if (i + j < d.size()) {
                out += QString::number(static_cast<quint8>(d.at(i + j)), 16)
                           .toUpper()
                           .rightJustified(2, QLatin1Char('0'));
                out += QLatin1Char(' ');
            } else {
                out += QStringLiteral("   ");
            }
        }
        out += QLatin1Char(' ');
        for (int j = 0; j < 16 && i + j < d.size(); ++j) {
            const quint8 b = static_cast<quint8>(d.at(i + j));
            out += (b >= 32 && b < 127) ? QLatin1Char(static_cast<char>(b)) : QLatin1Char('.');
        }
        out += QLatin1Char('\n');
    }
    return out;
}

QString bytesHex(const QByteArray &data, int maxBytes = 16)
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
        out += QStringLiteral(" ... (%1 字节)").arg(data.size());
    return out;
}

QString versionText(const SkfVersion &version)
{
    return QStringLiteral("%1.%2")
        .arg(QString::number(version.major), QString::number(version.minor));
}

QString devStateText(quint32 state)
{
    switch (state) {
    case 0:
        return QStringLiteral("不在位");
    case 1:
        return QStringLiteral("在位");
    case 2:
        return QStringLiteral("未知");
    default:
        return QStringLiteral("未定义");
    }
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("SKF 接口测试工具 — WTSKFInterface x64"));
    resize(1200, 800);
    buildUi();
    m_api.setTraceCallback([this](const QString &line) { logMessage(line); });
    populateFunctionTable();
    reloadDll();
}

MainWindow::~MainWindow()
{
    cleanupHandles();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    cleanupHandles();
    m_api.unload();
    event->accept();
}

void MainWindow::buildUi()
{
    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(buildDevicePanel());

    auto *tabs = new QTabWidget(this);
    tabs->addTab(buildDeviceInfoTab(), QStringLiteral("设备信息"));
    tabs->addTab(buildApplicationTab(), QStringLiteral("应用 / PIN / 容器"));
    tabs->addTab(buildRandomTab(), QStringLiteral("随机数"));
    tabs->addTab(buildFunctionTab(), QStringLiteral("接口列表"));

    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({360, 840});
    setCentralWidget(splitter);

    auto *dock = new QDockWidget(QStringLiteral("日志"), this);
    dock->setObjectName(QStringLiteral("logDock"));
    auto *logWidget = new QWidget(dock);
    auto *logLayout = new QVBoxLayout(logWidget);
    logLayout->setContentsMargins(6, 6, 6, 6);
    auto *logButtons = new QHBoxLayout;
    auto *saveBtn = new QPushButton(QStringLiteral("保存日志"), logWidget);
    auto *clearBtn = new QPushButton(QStringLiteral("清空"), logWidget);
    logButtons->addWidget(saveBtn);
    logButtons->addWidget(clearBtn);
    logButtons->addStretch();
    logLayout->addLayout(logButtons);

    m_logView = new QPlainTextEdit(logWidget);
    m_logView->setReadOnly(true);
    m_logView->setMaximumBlockCount(10000);
    m_logView->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    logLayout->addWidget(m_logView);
    dock->setWidget(logWidget);
    dock->setMinimumHeight(160);
    addDockWidget(Qt::BottomDockWidgetArea, dock);

    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearLog);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveLog);

    m_status = new QLabel(QStringLiteral("就绪"), this);
    statusBar()->addPermanentWidget(m_status);
}

QWidget *MainWindow::buildDevicePanel()
{
    auto *panel = new QWidget(this);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);

    auto *dllGroup = new QGroupBox(QStringLiteral("WTSKFInterface DLL"), panel);
    auto *dllLayout = new QVBoxLayout(dllGroup);
    m_dllStatus = new QLabel(QStringLiteral("<span style='color:#c62828'>未加载</span>"), dllGroup);
    m_dllPath = new QLabel(QStringLiteral("—"), dllGroup);
    m_dllPath->setWordWrap(true);
    m_dllPath->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *reloadBtn = new QPushButton(QStringLiteral("重新加载 DLL"), dllGroup);
    dllLayout->addWidget(m_dllStatus);
    dllLayout->addWidget(m_dllPath);
    dllLayout->addWidget(reloadBtn);
    connect(reloadBtn, &QPushButton::clicked, this, &MainWindow::reloadDll);

    auto *devGroup = new QGroupBox(QStringLiteral("设备"), panel);
    auto *devLayout = new QVBoxLayout(devGroup);
    auto *devButtons = new QHBoxLayout;
    auto *refreshBtn = new QPushButton(QStringLiteral("刷新设备"), devGroup);
    m_refreshStateBtn = new QPushButton(QStringLiteral("刷新状态"), devGroup);
    devButtons->addWidget(refreshBtn);
    devButtons->addWidget(m_refreshStateBtn);

    m_devices = new QListWidget(devGroup);
    m_devices->setMinimumHeight(140);
    m_connState = new QLabel(QStringLiteral("未连接"), devGroup);
    m_devState = new QLabel(QStringLiteral("设备状态：—"), devGroup);

    auto *connButtons = new QHBoxLayout;
    m_connectBtn = new QPushButton(QStringLiteral("连接"), devGroup);
    m_disconnectBtn = new QPushButton(QStringLiteral("断开"), devGroup);
    connButtons->addWidget(m_connectBtn);
    connButtons->addWidget(m_disconnectBtn);

    devLayout->addLayout(devButtons);
    devLayout->addWidget(m_devices);
    devLayout->addWidget(m_connState);
    devLayout->addWidget(m_devState);
    devLayout->addLayout(connButtons);

    layout->addWidget(dllGroup);
    layout->addWidget(devGroup);
    layout->addStretch();

    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshDevices);
    connect(m_refreshStateBtn, &QPushButton::clicked, this, &MainWindow::refreshDeviceState);
    connect(m_connectBtn, &QPushButton::clicked, this, &MainWindow::connectSelectedDevice);
    connect(m_disconnectBtn, &QPushButton::clicked, this, &MainWindow::disconnectDevice);
    connect(m_devices, &QListWidget::itemSelectionChanged, this, &MainWindow::updateUiState);
    connect(m_devices, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *) {
        connectSelectedDevice();
    });

    return panel;
}

QWidget *MainWindow::buildDeviceInfoTab()
{
    auto *w = new QWidget(this);
    auto *layout = new QVBoxLayout(w);

    auto *top = new QHBoxLayout;
    m_readInfoBtn = new QPushButton(QStringLiteral("读取设备信息"), w);
    m_labelEdit = new QLineEdit(w);
    m_labelEdit->setPlaceholderText(QStringLiteral("设备标签（写入用）"));
    m_setLabelBtn = new QPushButton(QStringLiteral("写入标签"), w);
    top->addWidget(m_readInfoBtn);
    top->addSpacing(16);
    top->addWidget(new QLabel(QStringLiteral("标签："), w));
    top->addWidget(m_labelEdit, 1);
    top->addWidget(m_setLabelBtn);
    layout->addLayout(top);

    m_devInfoTable = new QTableWidget(w);
    m_devInfoTable->setColumnCount(2);
    m_devInfoTable->setHorizontalHeaderLabels(
        {QStringLiteral("属性"), QStringLiteral("值")});
    m_devInfoTable->verticalHeader()->setVisible(false);
    m_devInfoTable->horizontalHeader()->setStretchLastSection(true);
    m_devInfoTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_devInfoTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_devInfoTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    const QStringList fields = {
        QStringLiteral("Version"),       QStringLiteral("Manufacturer"),
        QStringLiteral("Issuer"),        QStringLiteral("Label"),
        QStringLiteral("SerialNumber"),  QStringLiteral("HWVersion"),
        QStringLiteral("FirmwareVersion"), QStringLiteral("AlgSymCap"),
        QStringLiteral("AlgAsymCap"),    QStringLiteral("AlgHashCap"),
        QStringLiteral("DevAuthAlgId"),  QStringLiteral("TotalSpace"),
        QStringLiteral("FreeSpace"),     QStringLiteral("MaxECCBufferSize"),
        QStringLiteral("MaxBufferSize"), QStringLiteral("Reserved"),
    };
    m_devInfoTable->setRowCount(fields.size());
    for (int i = 0; i < fields.size(); ++i) {
        auto *item = new QTableWidgetItem(fields.at(i));
        QFont font = item->font();
        font.setBold(true);
        item->setFont(font);
        m_devInfoTable->setItem(i, 0, item);
        m_devInfoTable->setItem(i, 1, new QTableWidgetItem(QStringLiteral("—")));
    }
    layout->addWidget(m_devInfoTable, 1);

    auto *rawLabel = new QLabel(
        QStringLiteral("原始数据（294 字节）。字段按厂家头文件 DEVINFO packed 布局解析"
                       "（Version 2 字节、字符串自偏移 2 起、"
                       "HWVersion/FirmwareVersion 各 2 字节位于 194/196、"
                       "ULONG 自 198 起、Reserved 64 字节位于 230）；"
                       "若固件版本不同请以原始数据为准。"),
        w);
    rawLabel->setWordWrap(true);
    layout->addWidget(rawLabel);

    m_rawInfo = new QPlainTextEdit(w);
    m_rawInfo->setReadOnly(true);
    m_rawInfo->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    m_rawInfo->setMaximumHeight(190);
    layout->addWidget(m_rawInfo);

    connect(m_readInfoBtn, &QPushButton::clicked, this, &MainWindow::readDeviceInfo);
    connect(m_setLabelBtn, &QPushButton::clicked, this, &MainWindow::applyLabel);

    return w;
}

QWidget *MainWindow::buildApplicationTab()
{
    auto *w = new QWidget(this);
    auto *layout = new QVBoxLayout(w);

    auto *devAuthGroup = new QGroupBox(QStringLiteral("设备认证（SKF_DevAuth）"), w);
    auto *devAuthLayout = new QHBoxLayout(devAuthGroup);
    m_devAuthEdit = new QLineEdit(devAuthGroup);
    m_devAuthEdit->setPlaceholderText(
        QStringLiteral("认证数据（十六进制，由厂商工具生成）"));
    m_devAuthBtn = new QPushButton(QStringLiteral("执行设备认证"), devAuthGroup);
    m_devAuthResult = new QLabel(QStringLiteral("—"), devAuthGroup);
    devAuthLayout->addWidget(new QLabel(QStringLiteral("认证数据（Hex）："), devAuthGroup));
    devAuthLayout->addWidget(m_devAuthEdit, 1);
    devAuthLayout->addWidget(m_devAuthBtn);
    devAuthLayout->addWidget(m_devAuthResult, 1);
    layout->addWidget(devAuthGroup);

    auto *appGroup = new QGroupBox(QStringLiteral("应用"), w);
    auto *appLayout = new QVBoxLayout(appGroup);
    auto *appButtons = new QHBoxLayout;
    m_enumAppsBtn = new QPushButton(QStringLiteral("枚举应用"), appGroup);
    m_createAppBtn = new QPushButton(QStringLiteral("创建应用…"), appGroup);
    m_openAppBtn = new QPushButton(QStringLiteral("打开所选"), appGroup);
    m_closeAppBtn = new QPushButton(QStringLiteral("关闭当前"), appGroup);
    appButtons->addWidget(m_enumAppsBtn);
    appButtons->addWidget(m_createAppBtn);
    appButtons->addWidget(m_openAppBtn);
    appButtons->addWidget(m_closeAppBtn);
    appButtons->addStretch();
    m_apps = new QListWidget(appGroup);
    m_apps->setMinimumHeight(110);
    m_appState = new QLabel(QStringLiteral("未打开应用"), appGroup);
    appLayout->addLayout(appButtons);
    appLayout->addWidget(m_apps);
    appLayout->addWidget(m_appState);
    layout->addWidget(appGroup);

    auto *pinGroup = new QGroupBox(QStringLiteral("PIN 验证"), w);
    auto *pinLayout = new QHBoxLayout(pinGroup);
    m_pinType = new QComboBox(pinGroup);
    m_pinType->addItem(QStringLiteral("管理员 (0)"), 0);
    m_pinType->addItem(QStringLiteral("用户 (1)"), 1);
    m_pinType->setCurrentIndex(1);
    m_pinType->setToolTip(QStringLiteral("标准值：管理员 = 0，用户 = 1；以厂商定义为准"));
    m_pinEdit = new QLineEdit(pinGroup);
    m_pinEdit->setEchoMode(QLineEdit::Password);
    m_pinEdit->setPlaceholderText(QStringLiteral("PIN"));
    m_pinEdit->setMaxLength(32);
    m_pinVisible = new QCheckBox(QStringLiteral("显示"), pinGroup);
    m_verifyPinBtn = new QPushButton(QStringLiteral("验证 PIN"), pinGroup);
    m_pinResult = new QLabel(QStringLiteral("—"), pinGroup);

    pinLayout->addWidget(new QLabel(QStringLiteral("类型："), pinGroup));
    pinLayout->addWidget(m_pinType);
    pinLayout->addWidget(new QLabel(QStringLiteral("PIN："), pinGroup));
    pinLayout->addWidget(m_pinEdit, 1);
    pinLayout->addWidget(m_pinVisible);
    pinLayout->addWidget(m_verifyPinBtn);
    pinLayout->addWidget(m_pinResult, 1);
    layout->addWidget(pinGroup);

    auto *containerGroup = new QGroupBox(QStringLiteral("容器"), w);
    auto *containerLayout = new QVBoxLayout(containerGroup);
    auto *containerButtons = new QHBoxLayout;
    m_enumContainersBtn = new QPushButton(QStringLiteral("枚举容器"), containerGroup);
    m_openContainerBtn = new QPushButton(QStringLiteral("打开所选"), containerGroup);
    m_closeContainerBtn = new QPushButton(QStringLiteral("关闭当前"), containerGroup);
    containerButtons->addWidget(m_enumContainersBtn);
    containerButtons->addWidget(m_openContainerBtn);
    containerButtons->addWidget(m_closeContainerBtn);
    containerButtons->addStretch();
    m_containers = new QListWidget(containerGroup);
    m_containers->setMinimumHeight(100);
    m_containerState = new QLabel(QStringLiteral("未打开容器"), containerGroup);
    containerLayout->addLayout(containerButtons);
    containerLayout->addWidget(m_containers);
    containerLayout->addWidget(m_containerState);
    layout->addWidget(containerGroup);

    layout->addStretch();

    connect(m_enumAppsBtn, &QPushButton::clicked, this, &MainWindow::enumerateApplications);
    connect(m_createAppBtn, &QPushButton::clicked, this, &MainWindow::createApplication);
    connect(m_devAuthBtn, &QPushButton::clicked, this, &MainWindow::performDevAuth);
    connect(m_openAppBtn, &QPushButton::clicked, this, &MainWindow::openSelectedApplication);
    connect(m_closeAppBtn, &QPushButton::clicked, this, &MainWindow::closeCurrentApplication);
    connect(m_apps, &QListWidget::itemSelectionChanged, this, &MainWindow::updateUiState);
    connect(m_apps, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *) {
        openSelectedApplication();
    });
    connect(m_verifyPinBtn, &QPushButton::clicked, this, &MainWindow::verifyPin);
    connect(m_pinVisible, &QCheckBox::toggled, this, &MainWindow::togglePinVisible);
    connect(m_enumContainersBtn, &QPushButton::clicked, this, &MainWindow::enumerateContainers);
    connect(m_openContainerBtn, &QPushButton::clicked, this, &MainWindow::openSelectedContainer);
    connect(m_closeContainerBtn, &QPushButton::clicked, this, &MainWindow::closeCurrentContainer);
    connect(m_containers, &QListWidget::itemSelectionChanged, this, &MainWindow::updateUiState);

    return w;
}

QWidget *MainWindow::buildRandomTab()
{
    auto *w = new QWidget(this);
    auto *layout = new QVBoxLayout(w);

    auto *top = new QHBoxLayout;
    m_randomLength = new QSpinBox(w);
    m_randomLength->setRange(1, 4096);
    m_randomLength->setValue(16);
    m_randomLength->setSuffix(QStringLiteral(" 字节"));
    m_genRandomBtn = new QPushButton(QStringLiteral("生成随机数"), w);
    auto *copyBtn = new QPushButton(QStringLiteral("复制十六进制"), w);

    top->addWidget(new QLabel(QStringLiteral("长度："), w));
    top->addWidget(m_randomLength);
    top->addWidget(m_genRandomBtn);
    top->addWidget(copyBtn);
    top->addStretch();
    layout->addLayout(top);

    m_randomOutput = new QPlainTextEdit(w);
    m_randomOutput->setReadOnly(true);
    m_randomOutput->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    m_randomOutput->setPlaceholderText(QStringLiteral("SKF_GenRandom 输出"));
    layout->addWidget(m_randomOutput, 1);

    connect(m_genRandomBtn, &QPushButton::clicked, this, &MainWindow::generateRandom);
    connect(copyBtn, &QPushButton::clicked, this, [this]() {
        QApplication::clipboard()->setText(m_randomOutput->toPlainText());
        logMessage(QStringLiteral("随机数结果已复制到剪贴板"));
    });

    return w;
}

QWidget *MainWindow::buildFunctionTab()
{
    auto *w = new QWidget(this);
    auto *layout = new QVBoxLayout(w);

    auto *top = new QHBoxLayout;
    m_funcFilter = new QLineEdit(w);
    m_funcFilter->setPlaceholderText(QStringLiteral("按函数名或分类过滤…"));
    m_funcFilter->setClearButtonEnabled(true);
    m_funcCount = new QLabel(w);
    top->addWidget(new QLabel(QStringLiteral("筛选："), w));
    top->addWidget(m_funcFilter, 1);
    top->addWidget(m_funcCount);
    layout->addLayout(top);

    m_funcTable = new QTableWidget(w);
    m_funcTable->setColumnCount(5);
    m_funcTable->setHorizontalHeaderLabels({QStringLiteral("序号"), QStringLiteral("函数名"),
                                            QStringLiteral("分类"), QStringLiteral("RVA（x64）"),
                                            QStringLiteral("解析状态")});
    m_funcTable->verticalHeader()->setVisible(false);
    m_funcTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_funcTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_funcTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_funcTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_funcTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_funcTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_funcTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_funcTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    layout->addWidget(m_funcTable, 1);

    auto *hint = new QLabel(
        QStringLiteral("双击函数名可复制。状态“已解析”表示当前 DLL 能解析到该导出。"), w);
    hint->setWordWrap(true);
    layout->addWidget(hint);

    connect(m_funcFilter, &QLineEdit::textChanged, this, &MainWindow::filterFunctions);
    connect(m_funcTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::copyFunctionName);

    return w;
}

void MainWindow::populateFunctionTable()
{
    m_funcTable->setRowCount(kSkfExportCount);
    for (int i = 0; i < kSkfExportCount; ++i) {
        const SkfExportInfo &info = kSkfExports[i];

        auto *ordinalItem = new QTableWidgetItem(QString::number(info.ordinal));
        ordinalItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        const QString name = info.name ? QString::fromLatin1(info.name)
                                       : QStringLiteral("—（空槽）");
        auto *nameItem = new QTableWidgetItem(name);
        auto *categoryItem = new QTableWidgetItem(QString::fromUtf8(info.category));
        auto *rvaItem = new QTableWidgetItem(hexN(info.rvaX64, 5));
        rvaItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        QString statusText;
        QColor statusColor(120, 120, 120);
        if (!info.name) {
            statusText = QStringLiteral("空槽（不可调用）");
        } else if (!m_api.isLoaded()) {
            statusText = QStringLiteral("DLL 未加载");
        } else if (m_api.hasFunction(info.name)) {
            statusText = QStringLiteral("已解析");
            statusColor = QColor(46, 125, 50);
        } else {
            statusText = QStringLiteral("缺失");
            statusColor = QColor(198, 40, 40);
        }
        auto *statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(statusColor);

        m_funcTable->setItem(i, 0, ordinalItem);
        m_funcTable->setItem(i, 1, nameItem);
        m_funcTable->setItem(i, 2, categoryItem);
        m_funcTable->setItem(i, 3, rvaItem);
        m_funcTable->setItem(i, 4, statusItem);
    }
    filterFunctions(m_funcFilter->text());
}

void MainWindow::filterFunctions(const QString &text)
{
    const QString needle = text.trimmed();
    int named = 0;
    int resolved = 0;
    int visible = 0;
    for (int row = 0; row < m_funcTable->rowCount(); ++row) {
        const QString name = m_funcTable->item(row, 1)->text();
        const QString category = m_funcTable->item(row, 2)->text();
        if (!name.startsWith(QStringLiteral("—")))
            ++named;
        if (m_funcTable->item(row, 4)->text() == QStringLiteral("已解析"))
            ++resolved;

        const bool match = needle.isEmpty()
                           || name.contains(needle, Qt::CaseInsensitive)
                           || category.contains(needle, Qt::CaseInsensitive);
        m_funcTable->setRowHidden(row, !match);
        if (match)
            ++visible;
    }
    m_funcCount->setText(QStringLiteral("具名 %1 · 已解析 %2 · 显示 %3")
                             .arg(named)
                             .arg(resolved)
                             .arg(visible));
}

void MainWindow::updateUiState()
{
    const bool loaded = m_api.isLoaded();
    const bool connected = loaded && m_dev != nullptr;
    const bool appOpen = connected && m_app != nullptr;
    const bool containerOpen = appOpen && m_container != nullptr;

    if (m_connectBtn)
        m_connectBtn->setEnabled(loaded && !connected && m_devices
                                 && m_devices->currentItem() != nullptr);
    if (m_disconnectBtn)
        m_disconnectBtn->setEnabled(connected);
    if (m_refreshStateBtn)
        m_refreshStateBtn->setEnabled(connected);
    if (m_readInfoBtn)
        m_readInfoBtn->setEnabled(connected);
    if (m_setLabelBtn)
        m_setLabelBtn->setEnabled(connected);
    if (m_labelEdit)
        m_labelEdit->setEnabled(connected);
    if (m_genRandomBtn)
        m_genRandomBtn->setEnabled(connected);

    if (m_enumAppsBtn)
        m_enumAppsBtn->setEnabled(connected);
    if (m_devAuthBtn)
        m_devAuthBtn->setEnabled(connected);
    if (m_createAppBtn)
        m_createAppBtn->setEnabled(connected && !appOpen);
    if (m_openAppBtn)
        m_openAppBtn->setEnabled(connected && !appOpen && m_apps
                                 && m_apps->currentItem() != nullptr);
    if (m_closeAppBtn)
        m_closeAppBtn->setEnabled(appOpen);
    if (m_verifyPinBtn)
        m_verifyPinBtn->setEnabled(appOpen);
    if (m_pinEdit)
        m_pinEdit->setEnabled(appOpen);
    if (m_pinType)
        m_pinType->setEnabled(appOpen);
    if (m_pinVisible)
        m_pinVisible->setEnabled(appOpen);

    if (m_enumContainersBtn)
        m_enumContainersBtn->setEnabled(appOpen);
    if (m_openContainerBtn)
        m_openContainerBtn->setEnabled(appOpen && !containerOpen && m_containers
                                       && m_containers->currentItem() != nullptr);
    if (m_closeContainerBtn)
        m_closeContainerBtn->setEnabled(containerOpen);

    if (m_status) {
        QStringList parts;
        parts << (loaded ? QStringLiteral("DLL 已加载") : QStringLiteral("DLL 未加载"));
        parts << (connected ? QStringLiteral("已连接 %1").arg(m_deviceName)
                            : QStringLiteral("未连接"));
        if (appOpen)
            parts << QStringLiteral("应用已打开");
        if (containerOpen)
            parts << QStringLiteral("容器已打开");
        m_status->setText(parts.join(QStringLiteral(" · ")));
    }
}

bool MainWindow::ensureLoaded()
{
    if (!m_api.isLoaded()) {
        logError(QStringLiteral("DLL 尚未加载"));
        return false;
    }
    return true;
}

bool MainWindow::ensureConnected()
{
    if (!ensureLoaded())
        return false;
    if (!m_dev) {
        logError(QStringLiteral("请先连接设备"));
        return false;
    }
    return true;
}

bool MainWindow::ensureApplication()
{
    if (!ensureConnected())
        return false;
    if (!m_app) {
        logError(QStringLiteral("请先打开应用"));
        return false;
    }
    return true;
}

void MainWindow::cleanupHandles()
{
    if (m_api.isLoaded()) {
        if (m_container) {
            m_api.closeContainer(m_container);
            m_container = nullptr;
        }
        if (m_app) {
            m_api.closeApplication(m_app);
            m_app = nullptr;
        }
        if (m_dev) {
            const long rv = m_api.disconnectDev(m_dev);
            if (rv != 0)
                logError(QStringLiteral("SKF_DisConnectDev 返回 %1")
                             .arg(SkfApi::errorText(rv)));
            m_dev = nullptr;
        }
    } else {
        m_container = nullptr;
        m_app = nullptr;
        m_dev = nullptr;
    }

    m_deviceName.clear();
    if (m_connState)
        m_connState->setText(QStringLiteral("未连接"));
    if (m_appState)
        m_appState->setText(QStringLiteral("未打开应用"));
    if (m_containerState)
        m_containerState->setText(QStringLiteral("未打开容器"));
    if (m_devState)
        m_devState->setText(QStringLiteral("设备状态：—"));
    if (m_apps)
        m_apps->clear();
    if (m_containers)
        m_containers->clear();
    if (m_pinResult)
        m_pinResult->setText(QStringLiteral("—"));
    if (m_devAuthResult)
        m_devAuthResult->setText(QStringLiteral("—"));

    updateUiState();
}

void MainWindow::logMessage(const QString &text)
{
    if (!m_logView)
        return;
    m_logView->appendPlainText(QStringLiteral("[%1] %2")
                                   .arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss.zzz")),
                                        text));
}

void MainWindow::logError(const QString &text)
{
    logMessage(QStringLiteral("[错误] ") + text);
}

void MainWindow::reloadDll()
{
    cleanupHandles();
    m_api.unload();

    const QString appDir = QCoreApplication::applicationDirPath();
    const QString currentDir = QDir::currentPath();
    QStringList candidates = {
        appDir + QStringLiteral("/WTSKFInterface_x64.dll"),
        currentDir + QStringLiteral("/WTSKFInterface_x64.dll"),
    };
    candidates.removeDuplicates();

    QString error;
    QString usedPath;
    for (const QString &path : candidates) {
        if (!QFileInfo::exists(path))
            continue;
        if (m_api.load(path, &error)) {
            usedPath = path;
            break;
        }
        logError(error);
    }

    if (usedPath.isEmpty()) {
        if (error.isEmpty()) {
            error = QStringLiteral("未找到 WTSKFInterface_x64.dll（应位于 %1）")
                        .arg(QDir::toNativeSeparators(appDir));
        }
        m_dllStatus->setText(QStringLiteral("<span style='color:#c62828'>加载失败</span>"));
        m_dllPath->setText(error);
        logError(error);
    } else {
        m_dllStatus->setText(QStringLiteral("<span style='color:#2e7d32'>已加载</span>（Qt %1 位）")
                                 .arg(sizeof(void *) == 8 ? 64 : 32));
        m_dllPath->setText(QDir::toNativeSeparators(usedPath));
        logMessage(QStringLiteral("DLL 已加载：%1").arg(QDir::toNativeSeparators(usedPath)));

        const QString ukeyPath = QFileInfo(usedPath).absolutePath()
                                 + QStringLiteral("/UKeySC.dll");
        if (!QFileInfo::exists(ukeyPath)) {
            logError(QStringLiteral("未找到 %1。WTSKFInterface_x64.dll 需要与 UKeySC.dll 同目录，"
                                    "否则 SKF_EnumDev 会返回 0x0F00000B。")
                         .arg(QDir::toNativeSeparators(ukeyPath)));
        }
    }

    populateFunctionTable();
    if (m_api.isLoaded())
        refreshDevices();
    updateUiState();
}

void MainWindow::refreshDevices()
{
    if (!ensureLoaded())
        return;

    const QString previous = m_devices->currentItem() ? m_devices->currentItem()->text()
                                                      : QString();
    QStringList names;
    QString error;
    const long rv = m_api.enumDev(names, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_EnumDev 失败：%1").arg(error));
        if (static_cast<quint32>(rv) == 0x0F00000B) {
            logError(QStringLiteral(
                "提示：请确认 UKeySC.dll 与 WTSKFInterface_x64.dll 在同一目录，且 UKey 已插入。"));
        }
        m_devices->clear();
        updateUiState();
        return;
    }

    m_devices->clear();
    m_devices->addItems(names);
    if (!previous.isEmpty()) {
        const auto matches = m_devices->findItems(previous, Qt::MatchExactly);
        if (!matches.isEmpty())
            m_devices->setCurrentItem(matches.first());
    }
    if (!names.isEmpty() && m_devices->currentItem() == nullptr)
        m_devices->setCurrentItem(m_devices->item(0));

    if (names.isEmpty())
        logMessage(QStringLiteral("未发现设备"));
    else
        logMessage(QStringLiteral("发现 %1 个设备：%2").arg(names.size()).arg(names.join(QStringLiteral(", "))));
    updateUiState();
}

void MainWindow::connectSelectedDevice()
{
    if (!ensureLoaded())
        return;
    if (m_dev) {
        logMessage(QStringLiteral("设备已连接，请先断开"));
        return;
    }
    auto *item = m_devices->currentItem();
    if (!item) {
        logError(QStringLiteral("请先选择一个设备"));
        return;
    }

    const QString name = item->text();
    SkfHandle dev = nullptr;
    QString error;
    const long rv = m_api.connectDev(name, &dev, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_ConnectDev(%1) 失败：%2").arg(name, error));
        return;
    }

    m_dev = dev;
    m_deviceName = name;
    m_connState->setText(QStringLiteral("已连接：%1").arg(name));
    logMessage(QStringLiteral("已连接设备 %1（句柄 %2）").arg(name, handleText(dev)));

    refreshDeviceState();
    readDeviceInfo();
    enumerateApplications();
    updateUiState();
}

void MainWindow::disconnectDevice()
{
    if (!m_dev)
        return;
    cleanupHandles();
    logMessage(QStringLiteral("设备已断开"));
}

void MainWindow::refreshDeviceState()
{
    if (!ensureConnected())
        return;

    quint32 state = 0;
    QString error;
    const long rv = m_api.getDevState(m_deviceName, &state, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_GetDevState 失败：%1").arg(error));
        return;
    }

    m_devState->setText(QStringLiteral("设备状态：%1（%2）")
                            .arg(devStateText(state))
                            .arg(state));
    logMessage(QStringLiteral("SKF_GetDevState = %1（%2）").arg(state).arg(devStateText(state)));
}

void MainWindow::readDeviceInfo()
{
    if (!ensureConnected())
        return;

    SkfDevInfo info;
    QByteArray raw;
    QString error;
    const long rv = m_api.getDevInfo(m_dev, info, &raw, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_GetDevInfo 失败：%1").arg(error));
        return;
    }

    auto setValue = [this](int row, const QString &value) {
        m_devInfoTable->item(row, 1)->setText(value.isEmpty() ? QStringLiteral("(空)") : value);
    };
    setValue(0, versionText(info.version));
    setValue(1, info.manufacturer);
    setValue(2, info.issuer);
    setValue(3, info.label);
    setValue(4, info.serialNumber);
    setValue(5, versionText(info.hwVersion));
    setValue(6, versionText(info.fwVersion));
    setValue(7, hex32(info.algSymCap));
    setValue(8, hex32(info.algAsymCap));
    setValue(9, hex32(info.algHashCap));
    setValue(10, hex32(info.devAuthAlgId));
    setValue(11, hex32(info.totalSpace));
    setValue(12, hex32(info.freeSpace));
    setValue(13, hex32(info.maxEccBufferSize));
    setValue(14, hex32(info.maxBufferSize));
    setValue(15, bytesHex(info.reserved));

    if (!info.label.isEmpty())
        m_labelEdit->setText(info.label);
    m_rawInfo->setPlainText(hexDump(raw, raw.size()));

    logMessage(QStringLiteral("已读取设备信息：厂商=%1，标签=%2，序列号=%3")
                   .arg(info.manufacturer, info.label, info.serialNumber));
}

void MainWindow::applyLabel()
{
    if (!ensureConnected())
        return;

    const QString label = m_labelEdit->text();
    if (label.isEmpty()) {
        logError(QStringLiteral("标签不能为空"));
        return;
    }
    const QByteArray labelBytes = label.toLocal8Bit();
    if (labelBytes.size() >= 32) {
        logError(QStringLiteral("标签过长：%1 字节，最多 31 字节（Label 为 32 字节并需保留结尾 '\\0'）")
                     .arg(labelBytes.size()));
        return;
    }
    const auto answer = QMessageBox::question(
        this, QStringLiteral("写入设备标签"),
        QStringLiteral("确定把标签“%1”写入设备 %2 吗？").arg(label, m_deviceName));
    if (answer != QMessageBox::Yes)
        return;

    QString error;
    const long rv = m_api.setLabel(m_dev, label, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_SetLabel 失败：%1").arg(error));
        return;
    }
    logMessage(QStringLiteral("设备标签已写入：%1").arg(label));
    readDeviceInfo();
}

void MainWindow::enumerateApplications()
{
    if (!ensureConnected())
        return;

    QStringList names;
    QString error;
    const long rv = m_api.enumApplication(m_dev, names, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_EnumApplication 失败：%1").arg(error));
        return;
    }

    m_apps->clear();
    m_apps->addItems(names);
    if (names.isEmpty())
        logMessage(QStringLiteral("未发现应用"));
    else
        logMessage(QStringLiteral("发现 %1 个应用：%2").arg(names.size()).arg(names.join(QStringLiteral(", "))));
    updateUiState();
}

void MainWindow::createApplication()
{
    if (!ensureConnected())
        return;
    if (m_app) {
        logError(QStringLiteral("请先关闭当前应用，再创建新应用"));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("创建应用"));
    auto *layout = new QVBoxLayout(&dialog);

    auto *form = new QFormLayout;
    auto *nameEdit = new QLineEdit(&dialog);
    nameEdit->setPlaceholderText(QStringLiteral("应用名称，例如 SKF_APP"));

    auto *adminPinEdit = new QLineEdit(&dialog);
    adminPinEdit->setEchoMode(QLineEdit::Password);
    adminPinEdit->setMaxLength(32);
    auto *adminRetrySpin = new QSpinBox(&dialog);
    adminRetrySpin->setRange(1, 255);
    adminRetrySpin->setValue(10);

    auto *userPinEdit = new QLineEdit(&dialog);
    userPinEdit->setEchoMode(QLineEdit::Password);
    userPinEdit->setMaxLength(32);
    auto *userRetrySpin = new QSpinBox(&dialog);
    userRetrySpin->setRange(1, 255);
    userRetrySpin->setValue(10);

    auto *rightsSpin = new QSpinBox(&dialog);
    rightsSpin->setRange(0, 0x7FFFFFFF);
    rightsSpin->setDisplayIntegerBase(16);
    rightsSpin->setPrefix(QStringLiteral("0x"));
    rightsSpin->setValue(0x000000FF);

    auto *devAuthCheck = new QCheckBox(QStringLiteral("创建前执行设备认证"), &dialog);
    auto *devAuthEdit = new QLineEdit(&dialog);
    devAuthEdit->setPlaceholderText(
        QStringLiteral("认证数据（十六进制，由厂商工具生成）"));
    devAuthEdit->setEnabled(false);
    connect(devAuthCheck, &QCheckBox::toggled, devAuthEdit, &QWidget::setEnabled);

    form->addRow(QStringLiteral("应用名称："), nameEdit);
    form->addRow(QStringLiteral("管理员 PIN："), adminPinEdit);
    form->addRow(QStringLiteral("管理员重试次数："), adminRetrySpin);
    form->addRow(QStringLiteral("用户 PIN："), userPinEdit);
    form->addRow(QStringLiteral("用户重试次数："), userRetrySpin);
    form->addRow(QStringLiteral("文件权限："), rightsSpin);
    form->addRow(QStringLiteral("设备认证："), devAuthCheck);
    form->addRow(QStringLiteral("认证数据（Hex）："), devAuthEdit);
    layout->addLayout(form);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const QString appName = nameEdit->text().trimmed();
    const QString adminPin = adminPinEdit->text();
    const QString userPin = userPinEdit->text();
    if (appName.isEmpty()) {
        logError(QStringLiteral("应用名称不能为空"));
        return;
    }
    if (adminPin.isEmpty() || userPin.isEmpty()) {
        logError(QStringLiteral("管理员 PIN 和用户 PIN 不能为空"));
        return;
    }

    QByteArray devAuthData;
    if (devAuthCheck->isChecked()) {
        bool hexOk = false;
        devAuthData = parseHexBytes(devAuthEdit->text(), &hexOk);
        if (!hexOk || devAuthData.isEmpty()) {
            logError(QStringLiteral("设备认证数据必须是偶数长度的十六进制"));
            return;
        }
    }

    QString message = QStringLiteral(
        "确定在设备 %1 上创建应用“%2”吗？\n此操作会修改设备内容。")
        .arg(m_deviceName, appName);
    if (!devAuthData.isEmpty())
        message += QStringLiteral("\n创建前将先执行 SKF_DevAuth 设备认证。");

    const auto answer = QMessageBox::warning(
        this, QStringLiteral("创建应用"), message,
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    if (!devAuthData.isEmpty()) {
        QString authError;
        const long authRv = m_api.devAuth(m_dev, devAuthData, &authError);
        if (authRv != 0) {
            logError(QStringLiteral("SKF_DevAuth 失败：%1").arg(authError));
            return;
        }
        logMessage(QStringLiteral("设备认证成功"));
    }

    SkfHandle app = nullptr;
    QString error;
    const long rv = m_api.createApplication(
        m_dev, appName, adminPin, static_cast<quint32>(adminRetrySpin->value()),
        userPin, static_cast<quint32>(userRetrySpin->value()),
        static_cast<quint32>(rightsSpin->value()), &app, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_CreateApplication 失败：%1").arg(error));
        return;
    }

    logMessage(QStringLiteral("应用创建成功：%1（句柄 %2）")
                   .arg(appName, handleText(app)));
    if (app) {
        const long closeRv = m_api.closeApplication(app);
        if (closeRv != 0) {
            logError(QStringLiteral("关闭新应用句柄失败：%1")
                         .arg(SkfApi::errorText(closeRv)));
        }
    }
    enumerateApplications();
}

void MainWindow::performDevAuth()
{
    if (!ensureConnected())
        return;

    bool hexOk = false;
    const QByteArray authData = parseHexBytes(m_devAuthEdit->text(), &hexOk);
    if (!hexOk || authData.isEmpty()) {
        m_devAuthResult->setText(QStringLiteral("失败：认证数据无效"));
        logError(QStringLiteral("设备认证数据必须是偶数长度的十六进制"));
        return;
    }

    QString error;
    const long rv = m_api.devAuth(m_dev, authData, &error);
    if (rv != 0) {
        m_devAuthResult->setText(QStringLiteral("失败"));
        logError(QStringLiteral("SKF_DevAuth 失败：%1").arg(error));
        return;
    }
    m_devAuthResult->setText(QStringLiteral("认证成功"));
    logMessage(QStringLiteral("设备认证成功（%1 字节）").arg(authData.size()));
}

void MainWindow::openSelectedApplication()
{
    if (!ensureConnected())
        return;
    if (m_app) {
        logMessage(QStringLiteral("已有打开的应用，请先关闭"));
        return;
    }
    auto *item = m_apps->currentItem();
    if (!item) {
        logError(QStringLiteral("请先选择一个应用"));
        return;
    }

    const QString name = item->text();
    SkfHandle app = nullptr;
    QString error;
    const long rv = m_api.openApplication(m_dev, name, &app, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_OpenApplication(%1) 失败：%2").arg(name, error));
        return;
    }

    m_app = app;
    m_appState->setText(QStringLiteral("已打开应用：%1").arg(name));
    logMessage(QStringLiteral("已打开应用 %1（句柄 %2）").arg(name, handleText(app)));
    enumerateContainers();
    updateUiState();
}

void MainWindow::closeCurrentApplication()
{
    if (!m_app)
        return;

    if (!m_api.isLoaded()) {
        m_app = nullptr;
        m_container = nullptr;
        m_containers->clear();
        m_appState->setText(QStringLiteral("未打开应用"));
        m_containerState->setText(QStringLiteral("未打开容器"));
        m_pinResult->setText(QStringLiteral("—"));
        updateUiState();
        return;
    }

    if (m_container) {
        const long containerRv = m_api.closeContainer(m_container);
        if (containerRv != 0) {
            logError(QStringLiteral("SKF_CloseContainer 返回 %1，保留当前容器与应用状态")
                         .arg(SkfApi::errorText(containerRv)));
            updateUiState();
            return;
        }
        m_container = nullptr;
        m_containerState->setText(QStringLiteral("未打开容器"));
    }

    const long rv = m_api.closeApplication(m_app);
    if (rv != 0) {
        logError(QStringLiteral("SKF_CloseApplication 返回 %1，保留当前应用状态")
                     .arg(SkfApi::errorText(rv)));
        updateUiState();
        return;
    }

    m_app = nullptr;
    m_containers->clear();
    m_appState->setText(QStringLiteral("未打开应用"));
    m_containerState->setText(QStringLiteral("未打开容器"));
    m_pinResult->setText(QStringLiteral("—"));
    logMessage(QStringLiteral("应用已关闭"));
    updateUiState();
}

void MainWindow::verifyPin()
{
    if (!ensureApplication())
        return;

    const QString pin = m_pinEdit->text();
    if (pin.isEmpty()) {
        logError(QStringLiteral("请输入 PIN"));
        return;
    }

    quint32 retry = 0;
    QString error;
    const long rv = m_api.verifyPin(m_app, m_pinType->currentData().toUInt(), pin, &retry, &error);
    if (rv == 0) {
        m_pinResult->setText(QStringLiteral("验证成功"));
        logMessage(QStringLiteral("PIN 验证成功（%1）").arg(m_pinType->currentText()));
    } else {
        m_pinResult->setText(QStringLiteral("失败，剩余重试 %1 次").arg(retry));
        logError(QStringLiteral("SKF_VerifyPIN 失败（剩余重试 %1）：%2").arg(retry).arg(error));
    }
}

void MainWindow::generateRandom()
{
    if (!ensureConnected())
        return;

    QByteArray data;
    QString error;
    const long rv = m_api.genRandom(m_dev, static_cast<quint32>(m_randomLength->value()),
                                    data, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_GenRandom 失败：%1").arg(error));
        return;
    }

    m_randomOutput->setPlainText(formatHex(data));
    logMessage(QStringLiteral("已生成 %1 字节随机数").arg(data.size()));
}

void MainWindow::enumerateContainers()
{
    if (!ensureApplication())
        return;

    QStringList names;
    QString error;
    const long rv = m_api.enumContainer(m_app, names, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_EnumContainer 失败：%1").arg(error));
        return;
    }

    m_containers->clear();
    m_containers->addItems(names);
    if (names.isEmpty())
        logMessage(QStringLiteral("未发现容器"));
    else
        logMessage(QStringLiteral("发现 %1 个容器：%2").arg(names.size()).arg(names.join(QStringLiteral(", "))));
    updateUiState();
}

void MainWindow::openSelectedContainer()
{
    if (!ensureApplication())
        return;
    if (m_container) {
        logMessage(QStringLiteral("已有打开的容器，请先关闭"));
        return;
    }
    auto *item = m_containers->currentItem();
    if (!item) {
        logError(QStringLiteral("请先选择一个容器"));
        return;
    }

    const QString name = item->text();
    SkfHandle container = nullptr;
    QString error;
    const long rv = m_api.openContainer(m_app, name, &container, &error);
    if (rv != 0) {
        logError(QStringLiteral("SKF_OpenContainer(%1) 失败：%2").arg(name, error));
        return;
    }

    m_container = container;
    quint32 type = 0;
    QString typeError;
    if (m_api.getContainerType(container, &type, &typeError) == 0)
        m_containerState->setText(
            QStringLiteral("已打开容器：%1（类型 %2）").arg(name, hex32(type)));
    else
        m_containerState->setText(QStringLiteral("已打开容器：%1").arg(name));
    logMessage(QStringLiteral("已打开容器 %1（句柄 %2）").arg(name, handleText(container)));
    updateUiState();
}

void MainWindow::closeCurrentContainer()
{
    if (!m_container)
        return;

    if (m_api.isLoaded()) {
        const long rv = m_api.closeContainer(m_container);
        if (rv != 0)
            logError(QStringLiteral("SKF_CloseContainer 返回 %1").arg(SkfApi::errorText(rv)));
    }
    m_container = nullptr;
    m_containerState->setText(QStringLiteral("未打开容器"));
    logMessage(QStringLiteral("容器已关闭"));
    updateUiState();
}

void MainWindow::clearLog()
{
    m_logView->clear();
}

void MainWindow::saveLog()
{
    const QString path = QFileDialog::getSaveFileName(
        this, QStringLiteral("保存日志"),
        QDir::homePath() + QStringLiteral("/skftools-log.txt"),
        QStringLiteral("文本文件 (*.txt);;所有文件 (*)"));
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        logError(QStringLiteral("无法写入 %1：%2").arg(path, file.errorString()));
        return;
    }
    QTextStream stream(&file);
    stream << m_logView->toPlainText();
    logMessage(QStringLiteral("日志已保存：%1").arg(QDir::toNativeSeparators(path)));
}

void MainWindow::copyFunctionName(int row, int column)
{
    Q_UNUSED(column);
    auto *item = m_funcTable->item(row, 1);
    if (!item)
        return;
    const QString name = item->text();
    if (name.startsWith(QStringLiteral("—"))) {
        logError(QStringLiteral("空槽（序号 92/93）没有函数名可复制"));
        return;
    }
    QApplication::clipboard()->setText(name);
    logMessage(QStringLiteral("已复制函数名：%1").arg(name));
}

void MainWindow::togglePinVisible(bool visible)
{
    m_pinEdit->setEchoMode(visible ? QLineEdit::Normal : QLineEdit::Password);
}
