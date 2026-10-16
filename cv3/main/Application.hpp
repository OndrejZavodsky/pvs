#pragma once

class Application {
public:
  void start();

private:
  static void taskEntry(void *context);
  void run();
};
