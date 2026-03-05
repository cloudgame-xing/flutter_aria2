#ifndef FLUTTER_PLUGIN_FLUTTER_ARIA2_PLUGIN_H_
#define FLUTTER_PLUGIN_FLUTTER_ARIA2_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>

#include <atomic>
#include <memory>
#include <optional>
#include <thread>

#include <aria2_c_api.h>
#include "../common/aria2_core.h"

namespace flutter_aria2 {

class FlutterAria2Plugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(flutter::PluginRegistrarWindows *registrar);

  FlutterAria2Plugin();

  virtual ~FlutterAria2Plugin();

  // Disallow copy and assign.
  FlutterAria2Plugin(const FlutterAria2Plugin&) = delete;
  FlutterAria2Plugin& operator=(const FlutterAria2Plugin&) = delete;

  // Called when a method is called on this plugin's channel from Dart.
  void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue> &method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

 private:
  flutter_aria2::core::RuntimeState core_;
  aria2_session_t*& session_ = core_.session;
  bool& library_initialized_ = core_.library_initialized;
  std::thread& run_thread_ = core_.run_thread;
  std::atomic<bool>& run_loop_active_ = core_.run_loop_active;
  std::atomic<bool>& run_in_progress_ = core_.run_in_progress;

  // Stop the background run loop (if active) and block until it exits.
  void StopRunLoop();

  // Block until a pending one-shot aria2_run finishes.
  void WaitForPendingRun();

  // Method channel for sending events back to Dart.
  std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_;

  // Registrar (for posting download events to the main thread).
  flutter::PluginRegistrarWindows* registrar_ = nullptr;
  int window_proc_id_ = 0;
  UINT post_download_event_msg_ = 0;

  // Handles custom window message to run download event on the main thread.
  std::optional<LRESULT> TopLevelWindowProcDelegate(HWND hwnd, UINT message,
                                                    WPARAM wparam,
                                                    LPARAM lparam);

  // Singleton instance pointer (used by the event callback).
  static FlutterAria2Plugin* instance_;

  // aria2 download event callback (C-compatible static function).
  static int DownloadEventCallback(aria2_session_t* session,
                                   aria2_download_event_t event,
                                   aria2_gid_t gid,
                                   void* user_data);
};

}  // namespace flutter_aria2

#endif  // FLUTTER_PLUGIN_FLUTTER_ARIA2_PLUGIN_H_
