#include "PdfMergeWorker.h"

#include <QThread>

PdfMergeWorker::PdfMergeWorker(std::unique_ptr<IPdfMerger> merger, QObject* parent)
    : QObject(parent), m_merger(std::move(merger))
{
}

void PdfMergeWorker::doMerge(const QStringList& inputs, const QString& output)
{
    emit started();
    std::vector<std::string> in;
    for (const QString& s : inputs) in.push_back(s.toStdString());
    bool ok = m_merger->merge(in, output.toStdString());
    QString msg = ok ? QStringLiteral("Merge completed") : QString::fromStdString(m_merger->lastError());
    emit finished(ok, msg);
}
