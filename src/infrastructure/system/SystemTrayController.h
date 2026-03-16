#pragma once

#include <QObject>
#include <QPointer>

class QMenu;
class QSystemTrayIcon;
class QWindow;
class QAction;

namespace cardhq {

class SystemTrayController : public QObject
{
    Q_OBJECT

public:
    explicit SystemTrayController(QObject *parent = nullptr);
    ~SystemTrayController() override;

    bool isAvailable() const;
    void setWindow(QWindow *window);
    bool hideToTray();
    void restoreFromTray();
    void quitApplication();

private:
    void ensureTrayIcon();

    QPointer<QWindow> m_window;
    QSystemTrayIcon *m_trayIcon = nullptr;
    QMenu *m_menu = nullptr;
    QAction *m_openAction = nullptr;
    QAction *m_exitAction = nullptr;
    bool m_quitting = false;
};

}
