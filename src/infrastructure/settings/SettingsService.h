#pragma once

#include "domain/shared/AppSettings.h"

namespace cardhq {

class SettingsService
{
public:
    AppSettings load() const;
    void save(const AppSettings &settings) const;
};

}
