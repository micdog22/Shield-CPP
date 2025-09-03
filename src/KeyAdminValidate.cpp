#include "KeyAdminValidate.h"
#include <windows.h>
#include <winhttp.h>
#include <sstream>
#include <iomanip>
#include <cctype>

#pragma comment(lib, "winhttp.lib")

static std::wstring toW(const std::string& s){
    if (s.empty()) return L"";
    int sz = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring ws(sz-1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, ws.data(), sz);
    return ws;
}
static std::string urlEncode(const std::string& s){
    std::ostringstream oss;
    for (unsigned char c : s) {
        if (std::isalnum(c) || c=='-'||c=='_'||c=='.'||c=='~') oss<<c;
        else if (c==' ') oss<<'+';
        else oss<<'%'<<std::uppercase<<std::setw(2)<<std::setfill('0')<<(int)c;
    }
    return oss.str();
}
static std::string joinUrl(const std::string& base, const std::string& path){
    if (base.empty()) return path;
    if (base.back()=='/' && !path.empty() && path.front()=='/') return base.substr(0, base.size()-1)+path;
    if (base.back()!='/' && !path.empty() && path.front()!='/') return base + "/" + path;
    return base + path;
}

namespace KeyAdmin {
Response Validate(const std::string& baseUrl,
                  const std::string& cliente_hash,
                  const std::string& software_id,
                  const std::string& key) {
    Response R;
    std::string url = joinUrl(baseUrl, "/painel/api/validar.php");

    std::ostringstream body;
    body << "cliente_hash=" << urlEncode(cliente_hash)
         << "&software_id=" << urlEncode(software_id)
         << "&key=" << urlEncode(key);
    std::string form = body.str();

    bool https=false; int port=80;
    std::wstring host, path;

    std::string u = url;
    if (u.rfind("https://",0)==0){ https=true; port=443; u = u.substr(8); }
    else if (u.rfind("http://",0)==0){ https=false; port=80; u = u.substr(7); }
    auto slash = u.find('/');
    std::string hostport = (slash==std::string::npos) ? u : u.substr(0,slash);
    std::string pathA    = (slash==std::string::npos) ? "/" : u.substr(slash);
    auto colon = hostport.find(':');
    if (colon!=std::string::npos){ host = toW(hostport.substr(0, colon)); port = std::stoi(hostport.substr(colon+1)); }
    else host = toW(hostport);
    path = toW(pathA);

    HINTERNET hSession = WinHttpOpen(L"MicShield-CPP/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, 0, 0, 0);
    if (!hSession) { R.status=-1; R.body="WinHttpOpen failed"; return R; }
    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), port, 0);
    if (!hConnect) { WinHttpCloseHandle(hSession); R.status=-2; R.body="WinHttpConnect failed"; return R; }
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", path.c_str(), 0, 0, 0, https?WINHTTP_FLAG_SECURE:0);
    if (!hRequest) { WinHttpCloseHandle(hConnect); WinHttpCloseHandle(hSession); R.status=-3; R.body="WinHttpOpenRequest failed"; return R; }

    std::wstring hdr = L"Content-Type: application/x-www-form-urlencoded\r\nAccept: application/json\r\n";
    BOOL sent = WinHttpSendRequest(hRequest, hdr.c_str(), (DWORD)-1L, (LPVOID)form.data(), (DWORD)form.size(), (DWORD)form.size(), 0);
    if (!sent) { WinHttpCloseHandle(hRequest); WinHttpCloseHandle(hConnect); WinHttpCloseHandle(hSession); R.status=-4; R.body="WinHttpSendRequest failed"; return R; }
    if (!WinHttpReceiveResponse(hRequest, nullptr)) { WinHttpCloseHandle(hRequest); WinHttpCloseHandle(hConnect); WinHttpCloseHandle(hSession); R.status=-5; R.body="WinHttpReceiveResponse failed"; return R; }

    DWORD status=0; DWORD sz=sizeof(status);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
    R.status = (int)status;

    std::string resp;
    DWORD avail=0;
    do {
        DWORD read=0;
        if (!WinHttpQueryDataAvailable(hRequest, &avail)) break;
        if (!avail) break;
        std::string buff; buff.resize(avail);
        if (!WinHttpReadData(hRequest, buff.data(), avail, &read)) break;
        resp.append(buff.data(), read);
    } while (avail>0);
    R.body = std::move(resp);

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    return R;
}
}
