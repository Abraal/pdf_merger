#include "QpdfCliMerger.h"
#include <QProcess>
#include <QFileInfo>

QpdfCliMerger::QpdfCliMerger(const QString& qpdfPath)
    : m_qpdfPath(qpdfPath)
{
}

bool QpdfCliMerger::merge(const std::vector<std::string>& inputs, const std::string& output)
{
    QStringList args;
    args << "--empty" << "--pages";
    for (const auto& in : inputs) args << QString::fromStdString(in);
    args << "--" << QString::fromStdString(output);

    QProcess proc;
    proc.start(m_qpdfPath, args);
    if (!proc.waitForStarted(5000)) {
        m_lastError = "Failed to start qpdf process";
        return false;
    }
    if (!proc.waitForFinished(-1)) {
        m_lastError = "qpdf did not finish";
        proc.kill();
        return false;
    }
    int exitCode = proc.exitCode();
    if (exitCode != 0) {
        QByteArray stderr = proc.readAllStandardError();
        m_lastError = stderr.toStdString();
        return false;
    }
    return true;
}

std::string QpdfCliMerger::lastError() const { return m_lastError; }
