#include <esp_system.h>

// Convert reset reason into readable text
const char* getResetReason(esp_reset_reason_t reason) {

  switch (reason) {

    case ESP_RST_POWERON:
      return "Power ON Reset";

    case ESP_RST_EXT:
      return "External Reset";

    case ESP_RST_SW:
      return "Software Reset";

    case ESP_RST_PANIC:
      return "Software Panic";

    case ESP_RST_INT_WDT:
      return "Interrupt Watchdog Reset";

    case ESP_RST_TASK_WDT:
      return "Task Watchdog Reset";

    case ESP_RST_WDT:
      return "Other Watchdog Reset";

    case ESP_RST_DEEPSLEEP:
      return "Wake from Deep Sleep";

    case ESP_RST_BROWNOUT:
      return "Brownout Reset";

    case ESP_RST_SDIO:
      return "SDIO Reset";

    default:
      return "Unknown Reset Reason";
  }
}

void setup() {

  Serial.begin(115200);

  delay(1000);

  // Get the previous reset reason
  esp_reset_reason_t reason = esp_reset_reason();

  Serial.println("\n------------------------------");
  Serial.println("   ESP32 RESET REASON CHECKER");
  Serial.println("------------------------------");

  Serial.print("Reset Reason: ");
  Serial.println(getResetReason(reason));

  Serial.print("Reset Code: ");
  Serial.println((int)reason);

  Serial.println("------------------------------");
  Serial.println("Send R to restart ESP32");
  Serial.println("------------------------------");
}

void loop() {

  if (Serial.available()) {

    char command = Serial.read();

    if (command == 'R' || command == 'r') {

      Serial.println("\nRestarting ESP32...");

      Serial.flush();

      ESP.restart();
    }
  }
}
