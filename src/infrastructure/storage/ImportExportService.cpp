#include "infrastructure/storage/ImportExportService.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

namespace cardhq {

namespace {
QJsonObject refToJson(const CardRef &ref)
{
    return {
        {QStringLiteral("type"), toString(ref.type)},
        {QStringLiteral("id"), ref.id}
    };
}

QJsonArray refsToJson(const QVector<CardRef> &refs)
{
    QJsonArray array;
    for (const CardRef &ref : refs) {
        array.append(refToJson(ref));
    }
    return array;
}

CardRef refFromJson(const QJsonObject &object)
{
    CardRef ref;
    ref.type = cardTypeFromString(object.value(QStringLiteral("type")).toString());
    ref.id = object.value(QStringLiteral("id")).toString();
    return ref;
}

QVector<CardRef> refsFromJson(const QJsonArray &array)
{
    QVector<CardRef> refs;
    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }
        const CardRef ref = refFromJson(value.toObject());
        if (!ref.id.isEmpty()) {
            refs.append(ref);
        }
    }
    return refs;
}

QJsonObject orderStateToJson(const CardOrderState &state)
{
    return {
        {QStringLiteral("version"), state.version},
        {QStringLiteral("all"), refsToJson(state.allOrder)},
        {QStringLiteral("snippet"), refsToJson(state.snippetOrder)},
        {QStringLiteral("path"), refsToJson(state.pathOrder)}
    };
}

CardOrderState orderStateFromJson(const QJsonObject &object)
{
    CardOrderState state;
    state.version = object.value(QStringLiteral("version")).toInt(1);
    state.allOrder = refsFromJson(object.value(QStringLiteral("all")).toArray());
    state.snippetOrder = refsFromJson(object.value(QStringLiteral("snippet")).toArray());
    state.pathOrder = refsFromJson(object.value(QStringLiteral("path")).toArray());
    return state;
}
}

bool ImportExportService::exportSnapshot(const QString &filePath,
                                         const AppSettings &settings,
                                         const WindowState &windowState,
                                         const QVector<Group> &groups,
                                         const QVector<SnippetCard> &snippetCards,
                                         const QVector<PathCard> &pathCards,
                                         const CardOrderState &orderState,
                                         QString *errorOut) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        if (errorOut) {
            *errorOut = QStringLiteral("Unable to write export file.");
        }
        return false;
    }

    QJsonArray groupsArray;
    for (const Group &group : groups) {
        groupsArray.append(group.toJson());
    }

    QJsonArray snippetArray;
    for (const SnippetCard &card : snippetCards) {
        snippetArray.append(card.toJson());
    }

    QJsonArray pathArray;
    for (const PathCard &card : pathCards) {
        pathArray.append(card.toJson());
    }

    const QJsonObject root{
        {QStringLiteral("version"), 1},
        {QStringLiteral("settings"), settings.toJson()},
        {QStringLiteral("windowState"), windowState.toJson()},
        {QStringLiteral("groups"), groupsArray},
        {QStringLiteral("snippetCards"), snippetArray},
        {QStringLiteral("pathCards"), pathArray},
        {QStringLiteral("orderState"), orderStateToJson(orderState)}
    };
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

bool ImportExportService::importSnapshot(const QString &filePath,
                                         AppSettings *settingsOut,
                                         WindowState *windowStateOut,
                                         QVector<Group> *groupsOut,
                                         QVector<SnippetCard> *snippetCardsOut,
                                         QVector<PathCard> *pathCardsOut,
                                         CardOrderState *orderStateOut,
                                         bool *hasOrderStateOut,
                                         QString *errorOut) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errorOut) {
            *errorOut = QStringLiteral("Unable to read import file.");
        }
        return false;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) {
        if (errorOut) {
            *errorOut = QStringLiteral("Import file is not valid JSON.");
        }
        return false;
    }

    const QJsonObject root = document.object();
    if (root.value(QStringLiteral("version")).toInt() != 1) {
        if (errorOut) {
            *errorOut = QStringLiteral("Unsupported import version.");
        }
        return false;
    }

    if (settingsOut) {
        *settingsOut = AppSettings::fromJson(root.value(QStringLiteral("settings")).toObject());
    }
    if (windowStateOut) {
        *windowStateOut = WindowState::fromJson(root.value(QStringLiteral("windowState")).toObject());
    }
    if (groupsOut) {
        groupsOut->clear();
        for (const QJsonValue &value : root.value(QStringLiteral("groups")).toArray()) {
            if (value.isObject()) {
                groupsOut->append(Group::fromJson(value.toObject()));
            }
        }
    }
    if (snippetCardsOut) {
        snippetCardsOut->clear();
        for (const QJsonValue &value : root.value(QStringLiteral("snippetCards")).toArray()) {
            if (value.isObject()) {
                snippetCardsOut->append(SnippetCard::fromJson(value.toObject()));
            }
        }
    }
    if (pathCardsOut) {
        pathCardsOut->clear();
        for (const QJsonValue &value : root.value(QStringLiteral("pathCards")).toArray()) {
            if (value.isObject()) {
                pathCardsOut->append(PathCard::fromJson(value.toObject()));
            }
        }
    }
    if (orderStateOut) {
        *orderStateOut = orderStateFromJson(root.value(QStringLiteral("orderState")).toObject());
    }
    if (hasOrderStateOut) {
        *hasOrderStateOut = root.value(QStringLiteral("orderState")).isObject();
    }
    return true;
}

}

