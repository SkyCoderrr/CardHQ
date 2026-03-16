#include "infrastructure/system/SystemTrayController.h"

#include <QApplication>
#include <QAction>
#include <QIcon>
#include <QMenu>
#include <QSystemTrayIcon>
#include <QWindow>

namespace cardhq {

SystemTrayController::SystemTrayController(QObject *parent)
    : QObject(parent)
{
}

SystemTrayController::~SystemTrayController()
{
    if (m_trayIcon) {
        m_trayIcon->hide();
    }
    delete m_menu;
}

bool SystemTrayController::isAvailable() const
{
    return QSystemTrayIcon::isSystemTrayAvailable();
}

void SystemTrayController::setWindow(QWindow *window)
{
    m_window = window;
    ensureTrayIcon();
}

bool SystemTrayController::hideToTray()
{
    if (!isAvailable() || !m_window) {
        return false;
    }

    ensureTrayIcon();
    m_window->hide();
    m_trayIcon->show();
    return true;
}

void SystemTrayController::restoreFromTray()
{
    if (!m_window) {
        return;
    }

    m_window->setVisibility(QWindow::Windowed);
    m_window->show();
    m_window->raise();
    m_window->requestActivate();
    if (m_trayIcon) {
        m_trayIcon->hide();
    }
}

void SystemTrayController::quitApplication()
{
    m_quitting = true;
    if (m_trayIcon) {
        m_trayIcon->hide();
    }
    QApplication::quit();
}

void SystemTrayController::ensureTrayIcon()
{
    if (!isAvailable() || m_trayIcon) {
        return;
    }

    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setIcon(QIcon(QStringLiteral(":/assets/icon.png")));
    m_trayIcon->setToolTip(QStringLiteral("CardHQ"));

    m_menu = new QMenu();

    m_openAction = m_menu->addAction(QStringLiteral("Open"), this, [this] { restoreFromTray(); });
    m_menu->addSeparator();
    m_exitAction = m_menu->addAction(QStringLiteral("Exit"), this, [this] { quitApplication(); });
    m_trayIcon->setContextMenu(m_menu);

    connect(m_trayIcon, &QSystemTrayIcon::activated, this,
            [this](QSystemTrayIcon::ActivationReason reason) {
                if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
                    restoreFromTray();
                    return;
                }

                if (reason == QSystemTrayIcon::Context && m_trayIcon && m_menu) {
                    m_trayIcon->show();
                }
            });
}

}
