/**
 * @file src/p2p_bridge.h
 * @brief Embedded P2P Remote Link sidecar lifecycle manager & local HTTP reverse proxy.
 */
#pragma once

#include <string>

namespace p2p_bridge {
  struct proxy_response_t {
    long status_code = 502;
    std::string content_type = "application/json; charset=utf-8";
    std::string body;
  };

  /**
   * @brief Starts the bundled headless p2plink-core sidecar (loopback 127.0.0.1:19877 only).
   */
  void start();

  /**
   * @brief Gracefully terminates the bundled p2plink-core sidecar when Apollo shuts down.
   */
  void stop();

  /**
   * @brief Forwards an authenticated Apollo HTTPS /api/p2p/... request to the local sidecar.
   * @param method HTTP method ("GET" or "POST").
   * @param sidecar_path Path on sidecar, e.g. "/api/app/state".
   * @param request_body Optional JSON request body.
   */
  proxy_response_t proxy_http(const std::string &method, const std::string &sidecar_path, const std::string &request_body);
}  // namespace p2p_bridge
