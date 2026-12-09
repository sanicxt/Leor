#pragma once

#include "leor/ble_service.hpp"
#include "leor/buzzer_service.hpp"
#include "leor/clock_service.hpp"
#include "leor/command_router.hpp"
#include "leor/config.hpp"
#include "leor/display_backend.hpp"
#include "leor/notification_overlay.hpp"
#include "leor/gesture_service.hpp"
#include "leor/hardware_status.hpp"
#include "leor/wifi_time_sync_service.hpp"
#include "leor/menu_service.hpp"
#include "leor/mochi_eyes_engine.hpp"
#include "leor/power_service.hpp"
#include "leor/preferences.hpp"
#include "leor/shuffle_service.hpp"

#include "esp_err.h"

#include <deque>
#include <memory>
#include <mutex>
#include <string>

namespace leor {

class Application {
public:
  Application();

  esp_err_t start();
  void tick();

private:
  void open_ble_window(uint32_t now_ms, bool start_advertising);
  void enter_sleep(uint32_t now_ms);
  void run_queued_commands(uint32_t now_ms);

  RuntimeConfig config_{};
  Preferences preferences_{};
  std::unique_ptr<DisplayBackend> display_;
  std::unique_ptr<MochiEyesEngine> eyes_;
  GestureService gesture_;
  BuzzerService buzzer_;
  ClockService clock_;
  ShuffleService shuffle_;
  PowerService power_;
  MenuService menu_;
  BleService ble_;
  std::unique_ptr<CommandRouter> commands_;
  NotificationOverlay notif_;
  // BLE writes arrive on the NimBLE host task; they are queued here and run
  // on the main loop so the face engine is only touched from one task.
  std::mutex cmd_mutex_;
  std::deque<std::string> cmd_queue_;
  bool was_clock_enabled_ = false;
  bool was_menu_open_ = false;
  bool ble_window_open_ = false;
  bool was_ble_connected_ = false;
  bool was_tilted_ = false;
  uint32_t ble_window_started_ms_ = 0;
  uint32_t ble_window_duration_ms_ = 60000;
  uint32_t ble_window_deadline_ms_ = 0;
  uint32_t last_short_press_ms_ = 0;
  uint32_t sleep_timer_minutes_ = 0;
  uint32_t sleep_timer_deadline_ms_ = 0;
  HardwareStatus hw_{};
  WifiTimeSyncService wifi_{};
  static constexpr uint32_t kDoubleTapThresholdMs = 400;
};

} // namespace leor
