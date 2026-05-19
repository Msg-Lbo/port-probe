#pragma once

#include "core/Models.h"
#include "core/NicService.h"

#include <QString>

#include <functional>

namespace pp {

class UdpScanner {
public:
    using ResponseCallback = std::function<void(const DeviceResponse&)>;

    explicit UdpScanner(const NicService& nicService);

    SearchResult search(const QString& interfaceIp, const SearchConfig& cfg, ResponseCallback onResponse = {}) const;

private:
    const NicService& _nicService;
};

} // namespace pp
