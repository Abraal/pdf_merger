#pragma once

#include <string>
#include <vector>

class IPdfMerger {
public:
    virtual ~IPdfMerger() = default;
    virtual bool merge(const std::vector<std::string>& inputs, const std::string& output) = 0;
    virtual std::string lastError() const = 0;
};
