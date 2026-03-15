#pragma once

#include "domain/shared/WindowState.h"

namespace cardhq {

class WindowStateService
{
public:
    WindowState load() const;
    void save(const WindowState &state) const;
};

}
