#include "infrastructure/storage/LegacyDataMigrationService.h"

#include "domain/snippets/SnippetCard.h"
#include "infrastructure/storage\JsonUtil.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>

namespace cardhq {

LegacyDataMigrationService::LegacyDataMigrationService(StoragePaths paths)
    : m_paths(std::move(paths))
{
}

void LegacyDataMigrationService::runOnce() const
{
    QSettings settings;
    if (settings.value(QStringLiteral("migration/legacyTextCardsComplete"), false).toBool()) {
        return;
    }

    const QString legacyCardsPath = m_paths.dataDirectory() + QStringLiteral("/cards.json");
    if (QFile::exists(legacyCardsPath) && !QFile::exists(m_paths.snippetCardsPath())) {
        QFile file(legacyCardsPath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
            QVector<SnippetCard> cards;
            if (document.isArray()) {
                int index = 0;
                for (const QJsonValue &value : document.array()) {
                    if (!value.isObject()) {
                        continue;
                    }
                    const QJsonObject obj = value.toObject();
                    SnippetCard card;
                    card.id = obj.value(QStringLiteral("id")).toString();
                    card.alias = obj.value(QStringLiteral("title")).toString();
                    card.content = obj.value(QStringLiteral("text")).toString();
                    card.groupId = obj.value(QStringLiteral("groupId")).toString(QStringLiteral("general"));
                    if (card.groupId.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0) {
                        card.groupId = QStringLiteral("general");
                    }
                    card.accentColor = obj.value(QStringLiteral("color")).toString(QStringLiteral("#64748b"));
                    card.orderIndex = index++;
                    card.createdAt = QDateTime::fromString(obj.value(QStringLiteral("createdAt")).toString(), Qt::ISODateWithMs);
                    card.updatedAt = QDateTime::fromString(obj.value(QStringLiteral("updatedAt")).toString(), Qt::ISODateWithMs);
                    cards.append(card);
                }
            }
            QDir().mkpath(m_paths.dataDirectory());
            JsonUtil::writeArrayFile(m_paths.snippetCardsPath(), cards);
        }
    }

    if (settings.contains(QStringLiteral("darkMode")) && !settings.contains(QStringLiteral("themeMode"))) {
        settings.setValue(QStringLiteral("themeMode"), settings.value(QStringLiteral("darkMode")).toBool() ? QStringLiteral("dark") : QStringLiteral("light"));
    }

    settings.setValue(QStringLiteral("migration/legacyTextCardsComplete"), true);
}

}

