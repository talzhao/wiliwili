//
// CDN optimization, ported from "Make Bilibili Great Than Ever Before"
// https://github.com/SukkaW/Make-Bilibili-Great-Than-Ever-Before (src/utils/get-cdn-url.ts)
//

#pragma once
#include <functional>

#include <string>
#include <vector>
#include <unordered_set>

namespace CDNHelper {

enum class Mode {
    OFF         = 0,
    MIRROR_ONLY = 1,
    FULL        = 2,
};

Mode getMode();

enum class URLType {
    MIRROR,
    BCACHE,
    P2P_UPGCXCODE,
    MCDN_TF,
    SZBDYD,
    UNKNOWN,
};

URLType classify(const std::string& url);

bool isP2PHost(const std::string& host);

struct HostPool {
    std::unordered_set<std::string> mirrorHosts;
    std::unordered_set<std::string> bcacheHosts;

    void collect(const std::string& url);
};

std::vector<std::string> optimize(const std::string& baseUrl, const std::vector<std::string>& backupUrls,
                                  const HostPool& pool);

std::string stripSmtcdns(const std::string& url);

std::vector<std::string> rankLive(const std::vector<std::string>& urls);
std::string shortHostLabel(const std::string& url);
void setLiveLines(const std::vector<std::string>& urls, size_t currentIndex, std::function<void(size_t)> onSelect);
void clearLiveLines();
const std::vector<std::string>& getLiveLines();
size_t getCurrentLiveLineIndex();
void selectLiveLine(size_t index);

};  // namespace CDNHelper
