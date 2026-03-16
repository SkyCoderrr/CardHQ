#include "application/AppBootstrap.h"
#include "domain/shared/ThemeMode.h"
#include "infrastructure/system/ShellIconImageProvider.h"
#include "presentation/ShellFacade.h"

#include <QColor>
#include <QIcon>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStyleHints>
#include <QApplication>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#endif

namespace {

#ifdef Q_OS_WIN
constexpr DWORD kDwmwaUseImmersiveDarkMode = 20;
constexpr DWORD kDwmwaBorderColor = 34;
constexpr DWORD kDwmwaCaptionColor = 35;
constexpr DWORD kDwmwaTextColor = 36;

void applyWindowsTitleBarTheme(QQuickWindow *window, const cardhq::ShellFacade *facade)
{
    if (!window || !facade) {
        return;
    }

    const cardhq::ThemeMode themeMode = cardhq::themeModeFromString(facade->themeMode());
    const bool isDark = themeMode == cardhq::ThemeMode::Dark
        || (themeMode == cardhq::ThemeMode::System
            && QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);

    const QColor captionColor = isDark ? QColor(QStringLiteral("#1e293b"))
                                       : QColor(QStringLiteral("#cbd5e1"));
    const QColor textColor = isDark ? QColor(QStringLiteral("#f8fafc"))
                                    : QColor(QStringLiteral("#0f172a"));
    const QColor borderColor = isDark ? QColor(QStringLiteral("#334155"))
                                      : QColor(QStringLiteral("#94a3b8"));

    const COLORREF nativeCaptionColor = RGB(captionColor.red(), captionColor.green(), captionColor.blue());
    const COLORREF nativeTextColor = RGB(textColor.red(), textColor.green(), textColor.blue());
    const COLORREF nativeBorderColor = RGB(borderColor.red(), borderColor.green(), borderColor.blue());
    const BOOL immersiveDarkMode = isDark ? TRUE : FALSE;

    if (HWND hwnd = reinterpret_cast<HWND>(window->winId())) {
        DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &immersiveDarkMode, sizeof(immersiveDarkMode));
        DwmSetWindowAttribute(hwnd, kDwmwaCaptionColor, &nativeCaptionColor, sizeof(nativeCaptionColor));
        DwmSetWindowAttribute(hwnd, kDwmwaTextColor, &nativeTextColor, sizeof(nativeTextColor));
        DwmSetWindowAttribute(hwnd, kDwmwaBorderColor, &nativeBorderColor, sizeof(nativeBorderColor));
    }
}
#endif

}

int main(int argc, char *argv[])
{
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("CardHQ"));
    QCoreApplication::setApplicationName(QStringLiteral("CardHQ"));
    app.setWindowIcon(QIcon(QStringLiteral(":/assets/icon.png")));

    cardhq::AppBootstrap bootstrap;
    cardhq::ShellFacade *facade = bootstrap.facade();
    facade->initialize();

    QQmlApplicationEngine engine;
    engine.addImportPath(QStringLiteral("qrc:/qt/qml"));
    engine.addImageProvider(QStringLiteral("shellicons"),
                            new cardhq::ShellIconImageProvider(bootstrap.shellIconService()));
    engine.rootContext()->setContextProperty(QStringLiteral("ShellFacade"), facade);
    engine.loadFromModule("CardHQ", "MainWindow");

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst())) {
        facade->setWindow(window);
        window->setIcon(QIcon(QStringLiteral(":/assets/icon.png")));
#ifdef Q_OS_WIN
        applyWindowsTitleBarTheme(window, facade);
        QObject::connect(facade, &cardhq::ShellFacade::settingsChanged, window, [window, facade] {
            applyWindowsTitleBarTheme(window, facade);
        });
        QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, window, [window, facade] {
            applyWindowsTitleBarTheme(window, facade);
        });
#endif
    }

    return app.exec();
}

