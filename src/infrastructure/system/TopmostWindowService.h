#pragma once

class QWindow;

namespace cardhq {

class TopmostWindowService
{
public:
    void apply(bool enabled, QWindow *window) const;
    void apply(bool enabled, void *windowHandle) const;
};

}
