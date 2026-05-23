#include "api_client.h"
#include <windows.h>
#include <winhttp.h>
#include <stdexcept>
#include <vector>

ApiClient::ApiClient(const Config& config) : config_(config) {}

std::string ApiClient::http_post(const std::string& url,
                                  const std::string& body,
                                  const std::vector<std::pair<std::string, std::string>>& headers) {
    // Parse URL
    std::wstring wurl(url.begin(), url.end());

    URL_COMPONENTS urlComp = {};
    urlComp.dwStructSize = sizeof(urlComp);
    urlComp.dwSchemeLength = 1;
    urlComp.dwHostNameLength = 1;
    urlComp.dwUrlPathLength = 1;
    urlComp.dwExtraInfoLength = 1;

    if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &urlComp)) {
        throw std::runtime_error("Failed to parse URL");
    }

    std::wstring host(urlComp.lpszHostName, urlComp.dwHostNameLength);
    std::wstring path(urlComp.lpszUrlPath, urlComp.dwUrlPathLength);
    if (urlComp.lpszExtraInfo && urlComp.dwExtraInfoLength > 0) {
        path += std::wstring(urlComp.lpszExtraInfo, urlComp.dwExtraInfoLength);
    }

    bool is_https = (urlComp.nScheme == INTERNET_SCHEME_HTTPS);

    // Open session
    HINTERNET hSession = WinHttpOpen(L"CppInterviewAgent/1.0",
                                      WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                      WINHTTP_NO_PROXY_NAME,
                                      WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) throw std::runtime_error("WinHttpOpen failed");

    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(),
                                         urlComp.nPort, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        throw std::runtime_error("WinHttpConnect failed");
    }

    DWORD flags = is_https ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", path.c_str(),
                                             nullptr, WINHTTP_NO_REFERER,
                                             WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        throw std::runtime_error("WinHttpOpenRequest failed");
    }

    // Set headers
    std::wstring all_headers;
    for (const auto& [key, value] : headers) {
        all_headers += std::wstring(key.begin(), key.end()) +
                       L": " + std::wstring(value.begin(), value.end()) + L"\r\n";
    }

    // Send request
    std::wstring wbody(body.begin(), body.end());
    BOOL result = WinHttpSendRequest(hRequest,
                                      all_headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : all_headers.c_str(),
                                      -1L,
                                      (LPVOID)body.c_str(),
                                      (DWORD)body.size(),
                                      (DWORD)body.size(),
                                      0);

    if (!result) {
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        throw std::runtime_error("WinHttpSendRequest failed");
    }

    // Receive response
    if (!WinHttpReceiveResponse(hRequest, nullptr)) {
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        throw std::runtime_error("WinHttpReceiveResponse failed");
    }

    // Read response body
    std::string response;
    DWORD bytesAvailable = 0;
    while (WinHttpQueryDataAvailable(hRequest, &bytesAvailable) && bytesAvailable > 0) {
        std::vector<char> buffer(bytesAvailable);
        DWORD bytesRead = 0;
        WinHttpReadData(hRequest, buffer.data(), bytesAvailable, &bytesRead);
        response.append(buffer.data(), bytesRead);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    return response;
}

json ApiClient::chat(const std::vector<Message>& messages, const json& tools) {
    // Build request body
    json body;
    body["model"] = config_.model;

    json msgs = json::array();
    for (const auto& msg : messages) {
        json m;
        m["role"] = msg.role;
        if (!msg.content.empty()) {
            m["content"] = msg.content;
        }
        if (!msg.tool_call_id.empty()) {
            m["tool_call_id"] = msg.tool_call_id;
        }
        if (!msg.tool_calls.is_null() && !msg.tool_calls.empty()) {
            m["tool_calls"] = msg.tool_calls;
        }
        msgs.push_back(m);
    }
    body["messages"] = msgs;

    if (!tools.empty()) {
        body["tools"] = tools;
        body["tool_choice"] = "auto";
    }

    std::string request_body = body.dump();

    std::vector<std::pair<std::string, std::string>> headers = {
        {"Content-Type", "application/json"},
        {"Authorization", "Bearer " + config_.api_key}
    };

    std::string response = http_post(config_.base_url, request_body, headers);
    return json::parse(response);
}
