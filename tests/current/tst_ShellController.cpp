#include "application/CardCatalogStore.h"
#include "application/CardOrderingController.h"
#include "application/GroupStore.h"
#include "application/SettingsStore.h"
#include "application/paths/PathActivationService.h"
#include "application/paths/PathCardsController.h"
#include "application/snippets/SnippetActivationService.h"
#include "application/snippets/SnippetCardsController.h"
#include "infrastructure/settings/SettingsService.h"
#include "infrastructure/settings/WindowStatePersistenceCoordinator.h"
#include "infrastructure/settings/WindowStateService.h"
#include "infrastructure/storage/CardOrderRepository.h"
#include "infrastructure/storage/GroupRepository.h"
#include "infrastructure/storage/PathCardRepository.h"
#include "infrastructure/storage/SnippetCardRepository.h"
#include "infrastructure/system/ClipboardService.h"
#include "infrastructure/system/ExplorerService.h"
#include "infrastructure/system/FileClipboardService.h"
#include "infrastructure/system/ForegroundWindowService.h"
#include "infrastructure/system/InputSimulationService.h"
#include "infrastructure/system/PathValidatorService.h"
#include "infrastructure/system/ShellOpenService.h"
#include "infrastructure/system/TopmostWindowService.h"
#include "infrastructure/ui/ThemeService.h"
#include "presentation/CatalogReadModelBuilder.h"
#include "presentation/GroupsModel.h"
#include "presentation/ShellController.h"
#include "presentation/VisibleItemsModel.h"

#include "../TestEnvironment.h"

#include <QtTest>
#include <QTemporaryDir>

using namespace cardhq;

namespace {

struct ShellControllerHarness {
    SnippetCardRepository snippetRepo;
    PathCardRepository pathRepo;
    GroupRepository groupRepo;
    CardOrderRepository orderRepo;
    SettingsService settingsService;
    WindowStateService windowStateService;
    WindowStatePersistenceCoordinator windowStatePersistence{&windowStateService};
    ClipboardService clipboardService;
    ForegroundWindowService foregroundWindowService;
    InputSimulationService inputSimulationService;
    ExplorerService explorerService;
    ShellOpenService shellOpenService;
    PathValidatorService pathValidatorService;
    FileClipboardService fileClipboardService;
    TopmostWindowService topmostWindowService;
    ThemeService themeService;
    SnippetActivationService snippetActivationService{&clipboardService, &foregroundWindowService, &inputSimulationService};
    PathActivationService pathActivationService{&explorerService, &shellOpenService, &fileClipboardService};
    SnippetCardsController snippetController{&snippetRepo, &snippetActivationService};
    PathCardsController pathController{&pathRepo, &pathValidatorService, &pathActivationService, &fileClipboardService};
    CardOrderingController cardOrderingController{&orderRepo};
    CardCatalogStore cardCatalogStore{&snippetController, &pathController, &cardOrderingController, nullptr};
    GroupStore groupStore{&groupRepo, &snippetController, &pathController};
    SettingsStore settingsStore{&settingsService,
                                &windowStateService,
                                &windowStatePersistence,
                                &topmostWindowService,
                                &themeService};
    CatalogReadModelBuilder readModelBuilder;
    VisibleItemsModel visibleItemsModel;
    GroupsModel groupsModel;
    ShellController controller{&cardCatalogStore,
                               &groupStore,
                               &settingsStore,
                               nullptr,
                               nullptr,
                               nullptr,
                               nullptr,
                               &readModelBuilder,
                               &visibleItemsModel,
                               &groupsModel,
                               25};

    ShellControllerHarness()
    {
        controller.initialize();
    }
};

}

class tst_ShellController : public QObject
{
    Q_OBJECT

private slots:
    void init()
    {
        configureTestStorage(QStringLiteral("shell-controller"));
    }

    void successToast_autoDismisses()
    {
        ShellControllerHarness harness;

        harness.controller.openCreateCardDialog(QStringLiteral("snippet"));
        harness.controller.updateEditorDraftField(QStringLiteral("alias"), QStringLiteral("Auto-dismiss"));
        harness.controller.updateEditorDraftField(QStringLiteral("snippetContent"), QStringLiteral("Body"));

        QVERIFY(harness.controller.saveEditorDraft());
        QVERIFY(harness.controller.toastState().visible);
        QCOMPARE(harness.controller.toastState().title, QStringLiteral("Saved"));
        QVERIFY(!harness.controller.hasUndoAction());

        QTRY_VERIFY_WITH_TIMEOUT(!harness.controller.toastState().visible, 500);
        QVERIFY(!harness.controller.hasUndoAction());
    }

    void groupDeleteToast_isNotUndoable()
    {
        ShellControllerHarness harness;
        QVERIFY(harness.controller.createGroup(QStringLiteral("Temp Group")));

        const QString groupId = harness.groupStore.groups().last().id;
        QVERIFY(harness.controller.deleteGroup(groupId));
        QVERIFY(harness.controller.toastState().visible);
        QVERIFY(!harness.controller.toastState().undoAvailable);
        QVERIFY(!harness.controller.hasUndoAction());

        QTRY_VERIFY_WITH_TIMEOUT(!harness.controller.toastState().visible, 500);
        QVERIFY(!harness.controller.hasUndoAction());
        QVERIFY(!harness.controller.undoLastAction());
    }

    void editingCard_canConvertPathToSnippet()
    {
        ShellControllerHarness harness;
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        harness.controller.openCreateCardDialog(QStringLiteral("path"));
        harness.controller.updateEditorDraftField(QStringLiteral("alias"), QStringLiteral("Target Card"));
        harness.controller.updateEditorDraftField(QStringLiteral("pathValue"), dir.path());
        QVERIFY(harness.controller.saveEditorDraft());

        QCOMPARE(harness.pathController.cards().size(), 1);
        const QString cardId = harness.pathController.cards().first().id;

        harness.controller.openEditCardDialog(cardId, QStringLiteral("path"));
        harness.controller.updateEditorDraftField(QStringLiteral("cardType"), QStringLiteral("snippet"));
        harness.controller.updateEditorDraftField(QStringLiteral("snippetContent"), QStringLiteral("Converted body"));
        QVERIFY(harness.controller.saveEditorDraft());

        QCOMPARE(harness.pathController.cards().size(), 0);
        QCOMPARE(harness.snippetController.cards().size(), 1);
        QCOMPARE(harness.snippetController.cards().first().id, cardId);
        QCOMPARE(harness.snippetController.cards().first().content, QStringLiteral("Converted body"));
    }
};

int run_tst_ShellController(int argc, char **argv)
{
    tst_ShellController tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_ShellController.moc"
