#include "Application.hpp"

extern "C" void app_main() {
  static Application app;
  app.start();
}
