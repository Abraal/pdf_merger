#pragma once

#include "IPdfMerger.h"
#include <QString>

class QpdfCliMerger : public IPdfMerger {
public:
    QpdfCliMerger(const QString& qpdfPath = QStringLiteral("qpdf.exe"));
    bool merge(const std::vector<std::string>& inputs, const std::string& output) override;
    std::string lastError() const override;
private:
    QString m_qpdfPath;
    std::string m_lastError;
};
