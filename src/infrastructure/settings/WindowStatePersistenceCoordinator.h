#pragma once

#include "domain/shared/WindowState.h"

#include <QObject>

class QTimer;

namespace cardhq {

class WindowStateService;

class WindowStatePersistenceCoordinator : public QObject
{
    Q_OBJECT
public:
    explicit WindowStatePersistenceCoordinator(WindowStateService *service, QObject *parent = nullptr);
    ~WindowStatePersistenceCoordinator() override;

    void scheduleSave(const WindowState &state);
    void flush();

private:
    WindowStateService *m_service = nullptr;
    WindowState m_pendingState;
    QTimer *m_timer = nullptr;
};

}
