#include <M5Unified.h>
#include <time.h>

#include "wifi_setup.h"
#include "secrets/wifi_configs.h"

static struct tm timeInfo;
static const char NTP_PRIMARY[] = "ntp.nict.jp";
static const char NTP_SECONDARY[] = "ntp.jst.mfeed.ad.jp";

void WiFiStationConnected(WiFiEvent_t event, WiFiEventInfo_t info) {
    M5.Log.println("Connected to AP successfully!");
}

void WiFiGotIP(WiFiEvent_t event, WiFiEventInfo_t info) {
    M5.Log.println("WiFi connected");
    M5.Log.print("IP address: ");
    M5.Log.printf("%s\n", IPAddress(info.got_ip.ip_info.ip.addr).toString().c_str());
}

void WiFiStationDisconnected(WiFiEvent_t event, WiFiEventInfo_t info) {
    M5.Log.println("Disconnected from WiFi access point");
    M5.Log.print("WiFi lost connection. Reason: ");
    M5.Log.printf("%s\n", info.wifi_sta_disconnected.reason);
    M5.Log.println("Trying to Reconnect");
    if (strcmp(WIFI_SSID, "eduroam") == 0) {
        WiFi.begin(WIFI_SSID, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD);
    } else {
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
}

void setupWiFi() {
    M5.Log.println("Starting wifi");
    M5.Log.print("Connecting to network: ");
    M5.Log.println(WIFI_SSID);

    WiFi.disconnect(true);
    WiFi.onEvent(WiFiStationConnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_CONNECTED);
    WiFi.onEvent(WiFiGotIP, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_GOT_IP);
    WiFi.onEvent(WiFiStationDisconnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_DISCONNECTED);

    WiFi.mode(WIFI_STA);
    // WiFi.setSleep(false); // May help with disconnect? Seems to have been removed from WiFi

    if (strcmp(WIFI_SSID, "eduroam") == 0) {
        WiFi.begin(WIFI_SSID, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD);
    } else {
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }

    M5.Log.println("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        M5.Log.print(".");
    }
    M5.Log.println();

    configTime(9 * 3600L, 0, NTP_PRIMARY, NTP_SECONDARY);
    M5.Log.println("Waiting on time sync...");
    while (time(nullptr) < 1510644967) {
        delay(10);
    }
    getLocalTime(&timeInfo);
    M5.Log.printf("%04d/%02d/%02d %02d:%02d:%02d\n", timeInfo.tm_year + 1900, timeInfo.tm_mon + 1, timeInfo.tm_mday, timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
}
