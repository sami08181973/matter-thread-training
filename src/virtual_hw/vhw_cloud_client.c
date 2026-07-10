/**
 * @file    vhw_cloud_client.c
 * @brief   HTTP REST client for cloud virtual hardware (AWS/GCP/Docker)
 * @details Minimal HTTP/1.1 client using BSD sockets. Connects to the
 *          FastAPI simulator on port 8080 (Cloud Run, ECS ALB, or Docker).
 *
 * @req     MAT-REQ-016, MAT-REQ-017, MAT-REQ-018
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "virtual_hw/vhw_cloud_client.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET vhw_socket_t;
#define VHW_INVALID_SOCKET INVALID_SOCKET
#define vhw_close_socket(s) closesocket(s)
#else
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
typedef int vhw_socket_t;
#define VHW_INVALID_SOCKET (-1)
#define vhw_close_socket(s) close(s)
#endif

static struct {
    bool                   initialized;
    bool                   connected;
    vhw_cloud_client_cfg_t cfg;
#ifdef _WIN32
    bool winsock_started;
#endif
} s_client;

/**
 * @brief   Initialize platform socket library (Winsock on Windows)
 *
 * @return  MTT_OK on success
 */
static mtt_status_t vhw_net_init(void)
{
#ifdef _WIN32
    if (!s_client.winsock_started) {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
            return MTT_ERR_IO;
        }
        s_client.winsock_started = true;
    }
#endif
    return MTT_OK;
}

/**
 * @brief   Parse JSON boolean field "level":true/false (minimal parser)
 *
 * @param[in]  json   Response body
 * @param[out] level  Parsed boolean
 *
 * @return  MTT_OK if field found
 */
static mtt_status_t vhw_json_parse_bool(const char *json, const char *key, bool *level)
{
    char pattern[64];
    snprintf(pattern, sizeof(pattern), "\"%s\":true", key);
    if (strstr(json, pattern) != NULL) {
        *level = true;
        return MTT_OK;
    }
    snprintf(pattern, sizeof(pattern), "\"%s\":false", key);
    if (strstr(json, pattern) != NULL) {
        *level = false;
        return MTT_OK;
    }
    return MTT_ERR_IO;
}

/**
 * @brief   Parse JSON float field "value":NN.N
 *
 * @param[in]  json   Response body
 * @param[out] value  Parsed float
 *
 * @return  MTT_OK if field found
 */
static mtt_status_t vhw_json_parse_float(const char *json, const char *key, float *value)
{
    const char *pos = strstr(json, key);
    if (pos == NULL) {
        return MTT_ERR_IO;
    }
    pos = strchr(pos, ':');
    if (pos == NULL) {
        return MTT_ERR_IO;
    }
    *value = (float)atof(pos + 1);
    return MTT_OK;
}

/**
 * @brief   Execute HTTP GET/POST request against cloud simulator
 *
 * @param[in]  method   HTTP method (GET or POST)
 * @param[in]  path     Request path (e.g. /health)
 * @param[in]  body     Optional POST body (JSON)
 * @param[out] response Response buffer
 * @param[in]  resp_sz  Response buffer size
 *
 * @return  MTT_OK on HTTP 2xx
 */
static mtt_status_t vhw_http_request(const char *method, const char *path,
                                       const char *body,
                                       char *response, size_t resp_sz)
{
    struct addrinfo hints;
    struct addrinfo *res = NULL;
    char port_str[8];

    if (vhw_net_init() != MTT_OK) {
        return MTT_ERR_IO;
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    snprintf(port_str, sizeof(port_str), "%u", (unsigned)s_client.cfg.port);

    if (getaddrinfo(s_client.cfg.host, port_str, &hints, &res) != 0 || res == NULL) {
        return MTT_ERR_IO;
    }

    vhw_socket_t sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock == VHW_INVALID_SOCKET) {
        freeaddrinfo(res);
        return MTT_ERR_IO;
    }

    if (connect(sock, res->ai_addr, (int)res->ai_addrlen) != 0) {
        vhw_close_socket(sock);
        freeaddrinfo(res);
        return MTT_ERR_IO;
    }
    freeaddrinfo(res);

    char request[VHW_CLOUD_RESPONSE_MAX];
    int req_len;

    if (body != NULL) {
        req_len = snprintf(request, sizeof(request),
            "%s %s HTTP/1.1\r\n"
            "Host: %s\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n\r\n"
            "%s",
            method, path, s_client.cfg.host, strlen(body), body);
    } else {
        req_len = snprintf(request, sizeof(request),
            "%s %s HTTP/1.1\r\n"
            "Host: %s\r\n"
            "Connection: close\r\n\r\n",
            method, path, s_client.cfg.host);
    }

    if (req_len <= 0 || (size_t)req_len >= sizeof(request)) {
        vhw_close_socket(sock);
        return MTT_ERR_IO;
    }

    if (send(sock, request, (size_t)req_len, 0) < 0) {
        vhw_close_socket(sock);
        return MTT_ERR_IO;
    }

    size_t total = 0U;
    while (total < resp_sz - 1U) {
        int n = recv(sock, response + total, (int)(resp_sz - 1U - total), 0);
        if (n <= 0) {
            break;
        }
        total += (size_t)n;
    }
    response[total] = '\0';
    vhw_close_socket(sock);

    if (strstr(response, "HTTP/1.1 2") == NULL && strstr(response, "HTTP/1.0 2") == NULL) {
        return MTT_ERR_IO;
    }

    return MTT_OK;
}

/**
 * @brief   Load cloud config from environment variables
 *
 * @details Environment variables:
 *            MTT_CLOUD_HOST     — simulator hostname (AWS ALB / GCP Cloud Run URL)
 *            MTT_CLOUD_PORT     — HTTP port (default 8080)
 *            MTT_DEVICE_ID      — virtual board ID
 *            MTT_CLOUD_PROVIDER — aws | gcp | local
 *
 * @param[out] cfg  Populated configuration
 *
 * @return  MTT_OK on success
 */
mtt_status_t vhw_cloud_client_load_env(vhw_cloud_client_cfg_t *cfg)
{
    if (cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(cfg, 0, sizeof(*cfg));

    const char *host = getenv("MTT_CLOUD_HOST");
    const char *port = getenv("MTT_CLOUD_PORT");
    const char *device = getenv("MTT_DEVICE_ID");

    if (host == NULL || host[0] == '\0') {
        host = "localhost";
    }
    if (device == NULL || device[0] == '\0') {
        device = "virtual-esp32-001";
    }

    (void)strncpy(cfg->host, host, VHW_CLOUD_HOST_MAX - 1U);
    (void)strncpy(cfg->device_id, device, VHW_CLOUD_DEVICE_MAX - 1U);
    cfg->port       = (port != NULL) ? (uint16_t)atoi(port) : VHW_CLOUD_HTTP_PORT;
    cfg->timeout_ms = 5000U;
    cfg->use_tls    = false;

    return MTT_OK;
}

/**
 * @brief   Initialize cloud HTTP client
 *
 * @param[in] cfg  Cloud endpoint configuration
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_cloud_client_init(const vhw_cloud_client_cfg_t *cfg)
{
    if (cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    s_client.cfg = *cfg;
    s_client.initialized = true;

    mtt_status_t status = vhw_cloud_client_health_check();
    s_client.connected = (status == MTT_OK);

    printf("[VHW-CLOUD] Connected to %s:%u (device=%s) status=%s\n",
           cfg->host, cfg->port, cfg->device_id,
           s_client.connected ? "OK" : "OFFLINE-STUB");

    return MTT_OK;
}

/**
 * @brief   Deinitialize cloud client and release sockets
 *
 * @return  MTT_OK always
 */
mtt_status_t vhw_cloud_client_deinit(void)
{
#ifdef _WIN32
    if (s_client.winsock_started) {
        WSACleanup();
        s_client.winsock_started = false;
    }
#endif
    s_client.initialized = false;
    s_client.connected   = false;
    return MTT_OK;
}

/**
 * @brief   Ping cloud simulator /health endpoint
 *
 * @return  MTT_OK if simulator responds
 */
mtt_status_t vhw_cloud_client_health_check(void)
{
    char response[VHW_CLOUD_RESPONSE_MAX];
    return vhw_http_request("GET", "/health", NULL, response, sizeof(response));
}

/**
 * @brief   Query cloud connection status
 *
 * @return  true if last health check succeeded
 */
bool vhw_cloud_client_is_connected(void)
{
    return s_client.connected;
}

/**
 * @brief   Write GPIO level to cloud simulator
 *
 * @param[in] pin   GPIO pin index
 * @param[in] level Logic level
 * @param[in] dir   Pin direction
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_cloud_client_gpio_write(uint8_t pin, bool level, vhw_gpio_dir_t dir)
{
    if (!s_client.initialized || !s_client.connected) {
        return MTT_ERR_NOT_INIT;
    }

    char path[256];
    char body[128];
    char response[VHW_CLOUD_RESPONSE_MAX];

    snprintf(path, sizeof(path), "/api/v1/devices/%s/gpio/%u",
             s_client.cfg.device_id, pin);
    snprintf(body, sizeof(body), "{\"level\":%s,\"direction\":%d}",
             level ? "true" : "false", (int)dir);

    return vhw_http_request("POST", path, body, response, sizeof(response));
}

/**
 * @brief   Read GPIO level from cloud simulator
 *
 * @param[in]  pin    GPIO pin index
 * @param[out] level  Output logic level
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_cloud_client_gpio_read(uint8_t pin, bool *level)
{
    if (!s_client.initialized || !s_client.connected || level == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    char path[256];
    char response[VHW_CLOUD_RESPONSE_MAX];

    snprintf(path, sizeof(path), "/api/v1/devices/%s/gpio/%u",
             s_client.cfg.device_id, pin);

    mtt_status_t status = vhw_http_request("GET", path, NULL, response, sizeof(response));
    if (status != MTT_OK) {
        return status;
    }

    const char *body = strstr(response, "\r\n\r\n");
    if (body == NULL) {
        return MTT_ERR_IO;
    }
    body += 4;

    return vhw_json_parse_bool(body, "level", level);
}

/**
 * @brief   Read sensor value from cloud simulator
 *
 * @param[in]  type     Sensor type
 * @param[out] reading  Populated reading
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-017
 */
mtt_status_t vhw_cloud_client_sensor_read(vhw_sensor_type_t type, vhw_sensor_reading_t *reading)
{
    if (!s_client.initialized || !s_client.connected || reading == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    char path[256];
    char response[VHW_CLOUD_RESPONSE_MAX];

    snprintf(path, sizeof(path), "/api/v1/devices/%s/sensors/%d",
             s_client.cfg.device_id, (int)type);

    mtt_status_t status = vhw_http_request("GET", path, NULL, response, sizeof(response));
    if (status != MTT_OK) {
        return status;
    }

    const char *body = strstr(response, "\r\n\r\n");
    if (body == NULL) {
        return MTT_ERR_IO;
    }
    body += 4;

    reading->type = type;
    reading->valid = true;
    return vhw_json_parse_float(body, "value", &reading->value);
}

/**
 * @brief   Execute actuator command on cloud simulator
 *
 * @param[in] cmd  Actuator command
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-018
 */
mtt_status_t vhw_cloud_client_actuator_execute(const vhw_actuator_cmd_t *cmd)
{
    if (!s_client.initialized || !s_client.connected || cmd == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    char path[256];
    char body[128];
    char response[VHW_CLOUD_RESPONSE_MAX];

    snprintf(path, sizeof(path), "/api/v1/devices/%s/actuators", s_client.cfg.device_id);
    snprintf(body, sizeof(body), "{\"type\":%d,\"channel\":%u,\"setpoint\":%.2f}",
             (int)cmd->type, cmd->channel, cmd->setpoint);

    return vhw_http_request("POST", path, body, response, sizeof(response));
}
