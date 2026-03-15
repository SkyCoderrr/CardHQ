#pragma once

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QString>
#include <QVector>

namespace cardhq {

class JsonUtil
{
public:
    template <typename T>
    static QVector<T> readArrayFile(const QString &path)
    {
        QFile file(path);
        if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return {};
        }

        const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
        if (!document.isArray()) {
            return {};
        }

        QVector<T> items;
        const QJsonArray array = document.array();
        items.reserve(array.size());
        for (const QJsonValue &value : array) {
            if (value.isObject()) {
                items.append(T::fromJson(value.toObject()));
            }
        }
        return items;
    }

    template <typename T>
    static bool writeArrayFile(const QString &path, const QVector<T> &items)
    {
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
            return false;
        }

        QJsonArray array;
        for (const T &item : items) {
            array.append(item.toJson());
        }
        return file.write(QJsonDocument(array).toJson(QJsonDocument::Indented)) >= 0;
    }
};

}
