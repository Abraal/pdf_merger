#pragma once

#include <QObject>
#include <memory>
#include <QStringList>
#include "IPdfMerger.h"

class PdfMergeWorker : public QObject {
    Q_OBJECT
public:
    explicit PdfMergeWorker(std::unique_ptr<IPdfMerger> merger, QObject* parent = nullptr);
public slots:
    void doMerge(const QStringList& inputs, const QString& output);
signals:
    void started();
    void finished(bool success, const QString& message);
private:
    std::unique_ptr<IPdfMerger> m_merger;
};
