#pragma once

#include <QMetaType>
#include <QSize>
#include <QString>

namespace cardhq {

enum class TargetKind {
    Invalid,
    Missing,
    Inaccessible,
    Directory,
    File
};

enum class PathValidationErrorCode {
    None,
    Empty,
    Malformed,
    Missing,
    Inaccessible,
    UnsupportedType
};

struct PathValidationResult {
    bool isValid = false;
    QString normalizedPath;
    TargetKind kind = TargetKind::Invalid;
    PathValidationErrorCode code = PathValidationErrorCode::None;
    QString message;
};

struct PathProbeResult {
    QString normalizedPath;
    TargetKind kind = TargetKind::Invalid;
    bool exists = false;
    bool accessible = false;
    bool iconAvailable = false;
    QString iconKey;
    qint64 generation = 0;
};

struct OpenResult {
    bool success = false;
    QString message;
    int nativeErrorCode = 0;
};

struct ShellIconResult {
    bool success = false;
    QString iconKey;
    QSize logicalSize;
    bool isDefaultFallback = true;
};

QString toString(TargetKind kind);

}

Q_DECLARE_METATYPE(cardhq::PathProbeResult)
