#pragma once

#include <QCoreApplication>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QUuid>

inline void configureTestStorage(const QString &prefix)
{
    QStandardPaths::setTestModeEnabled(true);
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,
                       QSettings::UserScope,
                       QDir::tempPath() + QStringLiteral("/cardhq-tests-settings"));

    const QString suffix = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QCoreApplication::setOrganizationName(prefix + QStringLiteral("-org-") + suffix);
    QCoreApplication::setApplicationName(prefix + QStringLiteral("-app-") + suffix);

    QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).removeRecursively();
    QSettings settings;
    settings.clear();
    settings.sync();
}
