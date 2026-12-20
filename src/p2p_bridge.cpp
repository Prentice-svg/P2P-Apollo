/**
 * @file src/p2p_bridge.cpp
 * @brief Definitions for the embedded P2P Remote Link sidecar manager & loopback proxy.
 */
#include "p2p_bridge.h"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <iterator>
#include <mutex>
#include <thread>

#include <curl/curl.h>

#include "config.h"
#include "logging.h"

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

using namespace std::literals;

namespace p2p_bridge {
  namespace fs = std::filesystem;

  namespace {
    constexpr const char *SIDECAR_ADDR = "127.0.0.1:19877";
    constexpr const char *SIDECAR_BASE_URL = "http://127.0.0.1:19877";

    std::atomic<bool> g_stopping {false};
    std::mutex g_proc_mu;
    std::thread g_watchdog;

#ifdef _WIN32
    HANDLE g_child_process = nullptr;

    fs::path resolve_sidecar_exe() {
      wchar_t exe_buf[MAX_PATH * 2] = {};
      DWORD len = GetModuleFileNameW(nullptr, exe_buf, static_cast<DWORD>(std::size(exe_buf)));
      if (len == 0) {
        return {};
      }
      fs::path exe_dir = fs::path(exe_buf).parent_path();
      fs::path candidate = exe_dir / L"tools" / L"p2plink-core.exe";
      if (fs::exists(candidate)) {
        return candidate;
      }
      candidate = exe_dir / L"p2plink-core.exe";
      if (fs::exists(candidate)) {
        return candidate;
      }
      return {};
    }

    fs::path resolve_state_dir() {
      std::error_code ec;
      fs::path base;
      if (!config::sunshine.config_file.empty()) {
        base = fs::path(config::sunshine.config_file).parent_path();
      }
      if (base.empty()) {
        wchar_t exe_buf[MAX_PATH * 2] = {};
        if (GetModuleFileNameW(nullptr, exe_buf, static_cast<DWORD>(std::size(exe_buf))) > 0) {
          base = fs::path(exe_buf).parent_path() / L"config";
        }
      }
      fs::path state_dir = base / L"p2plink";
      fs::create_directories(state_dir, ec);
      return state_dir;
    }

    void watchdog_loop(fs::path exe_path, fs::path state_dir) {
      DWORD self_pid = GetCurrentProcessId();
      while (!g_stopping.load()) {
        std::wstring cmd = L"\"" + exe_path.wstring() + L"\" --state-dir \"" + state_dir.wstring() +
                           L"\" --listen 127.0.0.1:19877 --auto-host=true --parent-pid " +
                           std::to_wstring(self_pid);

        STARTUPINFOW si {};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;

        PROCESS_INFORMATION pi {};
        std::wstring mutable_cmd = cmd;
        BOOL ok = CreateProcessW(
          exe_path.c_str(),
          mutable_cmd.data(),
          nullptr,
          nullptr,
          FALSE,
          CREATE_NO_WINDOW,
          nullptr,
          exe_path.parent_path().c_str(),
          &si,
          &pi
        );

        if (!ok) {
          BOOST_LOG(warning) << "P2P sidecar CreateProcessW failed (err="sv << GetLastError() << ")"sv;
          for (int i = 0; i < 50 && !g_stopping.load(); ++i) {
            std::this_thread::sleep_for(100ms);
          }
          continue;
        }

        BOOST_LOG(info) << "P2P sidecar started (pid="sv << pi.dwProcessId << ", addr="sv << SIDECAR_ADDR << ")"sv;
        CloseHandle(pi.hThread);
        {
          std::lock_guard<std::mutex> lk(g_proc_mu);
          g_child_process = pi.hProcess;
        }

        WaitForSingleObject(pi.hProcess, INFINITE);

        {
          std::lock_guard<std::mutex> lk(g_proc_mu);
          if (g_child_process == pi.hProcess) {
            g_child_process = nullptr;
          }
        }
        CloseHandle(pi.hProcess);

        if (!g_stopping.load()) {
          BOOST_LOG(warning) << "P2P sidecar exited unexpectedly; restarting in 3s"sv;
          for (int i = 0; i < 30 && !g_stopping.load(); ++i) {
            std::this_thread::sleep_for(100ms);
          }
        }
      }
    }
#endif

    size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
      auto *out = static_cast<std::string *>(userdata);
      out->append(ptr, size * nmemb);
      return size * nmemb;
    }
  }  // namespace

  void start() {
#ifdef _WIN32
    g_stopping.store(false);
    fs::path exe_path = resolve_sidecar_exe();
    if (exe_path.empty()) {
      BOOST_LOG(warning) << "P2P sidecar executable (tools/p2plink-core.exe) not found; P2P tab will remain offline until installed"sv;
      return;
    }
    fs::path state_dir = resolve_state_dir();
    g_watchdog = std::thread(watchdog_loop, std::move(exe_path), std::move(state_dir));
#endif
  }

  void stop() {
#ifdef _WIN32
    g_stopping.store(true);
    {
      std::lock_guard<std::mutex> lk(g_proc_mu);
      if (g_child_process != nullptr) {
        TerminateProcess(g_child_process, 0);
      }
    }
    if (g_watchdog.joinable()) {
      g_watchdog.join();
    }
#endif
  }

  proxy_response_t proxy_http(const std::string &method, const std::string &sidecar_path, const std::string &request_body) {
    proxy_response_t res;
    CURL *curl = curl_easy_init();
    if (!curl) {
      res.status_code = 500;
      res.body = R"({"error":"curl_easy_init failed"})";
      return res;
    }

    std::string url = std::string(SIDECAR_BASE_URL) + sidecar_path;
    struct curl_slist *headers = nullptr;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 2000L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 25000L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res.body);

    if (method == "POST") {
      curl_easy_setopt(curl, CURLOPT_POST, 1L);
      curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_body.c_str());
      curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(request_body.size()));
      headers = curl_slist_append(headers, "Content-Type: application/json");
      curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }

    CURLcode rc = curl_easy_perform(curl);
    if (rc != CURLE_OK) {
      res.status_code = 503;
      res.body = R"({"error":"P2P 内核正在启动或未运行，请稍后重试"})";
    } else {
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &res.status_code);
      char *ct = nullptr;
      if (curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &ct) == CURLE_OK && ct != nullptr) {
        res.content_type = ct;
      }
    }

    if (headers) {
      curl_slist_free_all(headers);
    }
    curl_easy_cleanup(curl);
    return res;
  }
}  // namespace p2p_bridge
