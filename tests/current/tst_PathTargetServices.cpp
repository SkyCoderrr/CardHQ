#include "application/paths/PathActivationService.h"
#include "infrastructure/system/ExplorerService.h"
#include "infrastructure/system/PathValidatorService.h"
#include "infrastructure/system/ShellOpenService.h"

#include <QtTest>
#include <QFile>
#include <QTemporaryDir>

using namespace cardhq;

namespace {

class FakeExplorerService final : public ExplorerService
{
public:
    bool openFolder(const QString &normalizedPath) const override
    {
        lastOpenedPath = normalizedPath;
        openCalls += 1;
        return openResult;
    }

    mutable QString lastOpenedPath;
    mutable int openCalls = 0;
    bool openResult = true;
};

class FakeShellOpenService final : public ShellOpenService
{
public:
    OpenResult open(const QString &targetPath) const override
    {
        lastOpenedPath = targetPath;
        openCalls += 1;
        return nextResult;
    }

    mutable QString lastOpenedPath;
    mutable int openCalls = 0;
    OpenResult nextResult{true, {}, 0};
};

}

class tst_PathTargetServices : public QObject
{
    Q_OBJECT

private slots:
    void validator_acceptsExistingFileAndDirectory()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        QFile file(dir.filePath(QStringLiteral("test.txt")));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("hello");
        file.close();

        PathValidatorService validator;

        const PathValidationResult dirResult = validator.validateTargetPath(dir.path());
        QVERIFY(dirResult.isValid);
        QCOMPARE(toString(dirResult.kind), QStringLiteral("directory"));

        const PathValidationResult fileResult = validator.validateTargetPath(file.fileName());
        QVERIFY(fileResult.isValid);
        QCOMPARE(toString(fileResult.kind), QStringLiteral("file"));
    }

    void validator_rejectsMissingTarget()
    {
        PathValidatorService validator;
        const PathValidationResult result = validator.validateTargetPath(QStringLiteral("C:/definitely/missing/target.txt"));
        QVERIFY(!result.isValid);
        QCOMPARE(toString(result.kind), QStringLiteral("missing"));
        QCOMPARE(result.message, QStringLiteral("Target does not exist"));
    }

    void activation_routesDirectoryToExplorer()
    {
        FakeExplorerService explorer;
        FakeShellOpenService shellOpen;
        PathActivationService activation(&explorer, &shellOpen, nullptr);

        const PathActivationResult result = activation.open(QStringLiteral("C:/Temp"), TargetKind::Directory);
        QVERIFY(result.success);
        QCOMPARE(explorer.openCalls, 1);
        QCOMPARE(shellOpen.openCalls, 0);
        QCOMPARE(explorer.lastOpenedPath, QStringLiteral("C:/Temp"));
    }

    void activation_routesFileToShellOpen()
    {
        FakeExplorerService explorer;
        FakeShellOpenService shellOpen;
        PathActivationService activation(&explorer, &shellOpen, nullptr);

        const PathActivationResult result = activation.open(QStringLiteral("C:/Temp/file.txt"), TargetKind::File);
        QVERIFY(result.success);
        QCOMPARE(explorer.openCalls, 0);
        QCOMPARE(shellOpen.openCalls, 1);
        QCOMPARE(shellOpen.lastOpenedPath, QStringLiteral("C:/Temp/file.txt"));
    }

    void activation_returnsFailureForUnsupportedKind()
    {
        FakeExplorerService explorer;
        FakeShellOpenService shellOpen;
        PathActivationService activation(&explorer, &shellOpen, nullptr);

        const PathActivationResult result = activation.open(QStringLiteral("C:/Temp/missing.txt"), TargetKind::Missing);
        QVERIFY(!result.success);
        QCOMPARE(result.toastTitle, QStringLiteral("Unable to open target"));
    }
};

int run_tst_PathTargetServices(int argc, char **argv)
{
    tst_PathTargetServices tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_PathTargetServices.moc"
