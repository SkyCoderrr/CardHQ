#include "infrastructure/settings/WindowStatePersistenceCoordinator.h"

#include "infrastructure/settings/WindowStateService.h"

#include <QTimer>

namespace cardhq {

WindowStatePersistenceCoordinator::WindowStatePersistenceCoordinator(WindowStateService *service, QObject *parent)
    : QObject(parent)
    , m_service(service)
    , m_timer(new QTimer(this))
{
    m_timer->setSingleShot(true);
    m_timer->setInterval(200);
    connect(m_timer, &QTimer::timeout, this, [this] {
        if (m_service) {
            m_service->save(m_pendingState);
        }
    });
}

WindowStatePersistenceCoordinator::~WindowStatePersistenceCoordinator()
{
    flush();
}

void WindowStatePersistenceCoordinator::scheduleSave(const WindowState &state)
{
    m_pendingState = state;
    m_timer->start();
}

void WindowStatePersistenceCoordinator::flush()
{
    if (!m_timer->isActive()) {
        return;
    }
    m_timer->stop();
    if (m_service) {
        m_service->save(m_pendingState);
    }
}

}

