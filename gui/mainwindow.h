#pragma once

#include <QMainWindow>

#include "skfapi.h"

class QCloseEvent;
class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void reloadDll();
    void refreshDevices();
    void connectSelectedDevice();
    void disconnectDevice();
    void refreshDeviceState();
    void readDeviceInfo();
    void applyLabel();
    void enumerateApplications();
    void createApplication();
    void performDevAuth();
    void openSelectedApplication();
    void closeCurrentApplication();
    void verifyPin();
    void generateRandom();
    void enumerateContainers();
    void openSelectedContainer();
    void closeCurrentContainer();
    void clearLog();
    void saveLog();
    void filterFunctions(const QString &text);
    void copyFunctionName(int row, int column);
    void togglePinVisible(bool visible);

private:
    void buildUi();
    QWidget *buildDevicePanel();
    QWidget *buildDeviceInfoTab();
    QWidget *buildApplicationTab();
    QWidget *buildRandomTab();
    QWidget *buildFunctionTab();
    void populateFunctionTable();
    void updateUiState();
    bool ensureLoaded();
    bool ensureConnected();
    bool ensureApplication();
    void cleanupHandles();
    void logMessage(const QString &text);
    void logError(const QString &text);

    SkfApi m_api;
    SkfHandle m_dev = nullptr;
    SkfHandle m_app = nullptr;
    SkfHandle m_container = nullptr;
    QString m_deviceName;

    QLabel *m_dllStatus = nullptr;
    QLabel *m_dllPath = nullptr;
    QLabel *m_connState = nullptr;
    QLabel *m_devState = nullptr;
    QLabel *m_appState = nullptr;
    QLabel *m_containerState = nullptr;
    QLabel *m_pinResult = nullptr;
    QLabel *m_devAuthResult = nullptr;
    QLabel *m_funcCount = nullptr;
    QLabel *m_status = nullptr;

    QListWidget *m_devices = nullptr;
    QListWidget *m_apps = nullptr;
    QListWidget *m_containers = nullptr;

    QPushButton *m_connectBtn = nullptr;
    QPushButton *m_disconnectBtn = nullptr;
    QPushButton *m_refreshStateBtn = nullptr;
    QPushButton *m_readInfoBtn = nullptr;
    QPushButton *m_setLabelBtn = nullptr;
    QPushButton *m_enumAppsBtn = nullptr;
    QPushButton *m_createAppBtn = nullptr;
    QPushButton *m_devAuthBtn = nullptr;
    QPushButton *m_openAppBtn = nullptr;
    QPushButton *m_closeAppBtn = nullptr;
    QPushButton *m_verifyPinBtn = nullptr;
    QPushButton *m_genRandomBtn = nullptr;
    QPushButton *m_enumContainersBtn = nullptr;
    QPushButton *m_openContainerBtn = nullptr;
    QPushButton *m_closeContainerBtn = nullptr;

    QTableWidget *m_devInfoTable = nullptr;
    QTableWidget *m_funcTable = nullptr;

    QLineEdit *m_labelEdit = nullptr;
    QLineEdit *m_devAuthEdit = nullptr;
    QLineEdit *m_pinEdit = nullptr;
    QLineEdit *m_funcFilter = nullptr;
    QComboBox *m_pinType = nullptr;
    QCheckBox *m_pinVisible = nullptr;
    QSpinBox *m_randomLength = nullptr;

    QPlainTextEdit *m_rawInfo = nullptr;
    QPlainTextEdit *m_randomOutput = nullptr;
    QPlainTextEdit *m_logView = nullptr;
};
