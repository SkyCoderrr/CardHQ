#include "domain/paths/PathTargetTypes.h"

namespace cardhq {

QString toString(TargetKind kind)
{
    switch (kind) {
    case TargetKind::Invalid:
        return QStringLiteral("invalid");
    case TargetKind::Missing:
        return QStringLiteral("missing");
    case TargetKind::Inaccessible:
        return QStringLiteral("inaccessible");
    case TargetKind::Directory:
        return QStringLiteral("directory");
    case TargetKind::File:
        return QStringLiteral("file");
    }

    return QStringLiteral("invalid");
}

}
