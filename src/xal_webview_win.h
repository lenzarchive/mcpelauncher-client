#pragma once

#include "xal_webview.h"

class XalWebViewWin : public XalWebView {
public:
    std::string show(std::string starturl, std::string endurlprefix) override;
};
