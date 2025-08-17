# 0) Setup & Ground Rules

**Goals:** Toolchain ready; know how the kernel “ticks”.

* Install & run: ESP32-C3 (Arduino or ESP-IDF) / STM32CubeIDE.
* Files to know: `FreeRTOS.h`, `task.h`, `queue.h`, `semphr.h`, `timers.h`, `event_groups.h`.
* Config basics: `FreeRTOSConfig.h` → `configTICK_RATE_HZ`, `configUSE_PREEMPTION`, `configUSE_TIME_SLICING`.
* Terms: tick, context switch, ready/running/blocked/suspended.
  **Mini-project:** Build a blank app that compiles FreeRTOS, prints chip info.

---

# 1) Tasks & Scheduler (the core)

**APIs:** `xTaskCreate()`, `vTaskDelete()`, `vTaskDelay()`, `vTaskDelayUntil()`, `taskYIELD()`
**Know:** priorities, time slicing, stack size (words vs bytes), `portTICK_PERIOD_MS`.
**Mini-project:** Two tasks: one blinks LED (200 ms), one prints serial (1000 ms). Change priorities and observe who “wins”.

---

# 2) Precise Timing & Periodic Work

**APIs:** `vTaskDelayUntil()`, `xTaskGetTickCount()`
**Know:** drift vs. no-drift loops; tick math; measuring jitter.
**Mini-project:** Sample a timer/`millis()` every 10 ms exactly with `vTaskDelayUntil()`; log max jitter.

---

# 3) Queues — safe data passing (producer/consumer)

**APIs:** `xQueueCreate()`, `xQueueSend() / xQueueSendToBack()`, `xQueueReceive()`, timeouts
**Know:** queue length, item size, blocking reads/writes.
**Mini-project:** Sensor task → queue → logger task. Drop rate test when logger is slow.

---

# 4) Semaphores — signaling

**APIs:** `xSemaphoreCreateBinary()`, `xSemaphoreGive()`, `xSemaphoreTake()`
**Know:** binary vs counting; wake a task on an event.
**Mini-project:** Button ISR gives a semaphore; task debounces + toggles LED.

---

# 5) Mutex — protect shared resources

**APIs:** `xSemaphoreCreateMutex()`, `xSemaphoreTake() / Give()`
**Know:** critical sections, **priority inversion** & **priority inheritance** (why mutex, not binary semaphore).
**Mini-project:** Two tasks print over UART with a mutex; intentionally remove mutex to see garbled output.

---

# 6) Direct-to-Task Notifications (fastest signaling)

**APIs:** `xTaskNotifyGive()`, `ulTaskNotifyTake()`, `xTaskNotify()`
**Know:** lighter than queues/semaphores; 1:1 signaling; counters vs bits.
**Mini-project:** ISR notifies a worker task that processes a small job (mailbox pattern).

---

# 7) Timers (software timers)

**APIs:** `xTimerCreate()`, `xTimerStart()`, `xTimerStop()`, one-shot vs periodic
**Know:** timer service/daemon task; when to use timer vs dedicated task.
**Mini-project:** Periodic health LED via software timer; one-shot timer for timeout.

---

# 8) Event Groups (multi-event sync)

**APIs:** `xEventGroupCreate()`, `xEventGroupSetBits()`, `xEventGroupWaitBits()`
**Know:** wait for **any** vs **all** bits; auto-clear; combine multiple sources.
**Mini-project:** Start a task only when (Wi-Fi connected) **and** (sensor ready).

---

# 9) Stream & Message Buffers (byte streams)

**APIs:** `xStreamBufferCreate()`, `xMessageBufferCreate()`, send/receive
**Know:** continuous streams (UART, audio) vs framed messages.
**Mini-project:** Producer streams bytes; consumer reconstructs messages.

---

# 10) From ISR: doing it right

**APIs:** `…FromISR` variants for queues/semaphores/notifications, `portYIELD_FROM_ISR()`
**Know:** what’s safe in interrupts; defer heavy work to tasks.
**Mini-project:** UART RX ISR pushes bytes to stream buffer; task parses lines.

---

# 11) Memory & Stack Mastery

**APIs/Config:** heaps `heap_1`…`heap_5`, `pvPortMalloc()`, static APIs (`xTaskCreateStatic`, etc.), `uxTaskGetStackHighWaterMark()`
**Know:** dynamic vs static allocation; tune `configTOTAL_HEAP_SIZE`; detect fragmentation.
**Mini-project:** Create tasks/queues statically; print stack high-water marks; trim stacks safely.

---

# 12) Diagnostics, Tracing & Safety

**APIs/Config:** `vTaskList()`, `vTaskGetRunTimeStats()`, `configCHECK_FOR_STACK_OVERFLOW`, `configASSERT`, idle hook
**Tools (optional):** run-time stats, trace tools (e.g., SystemView), task list dumps.
**Mini-project:** Enable stack overflow checking; print task list and CPU % per task.

---

# 13) Power & Tickless Idle

**Config/APIs:** `configUSE_TICKLESS_IDLE`, idle hooks, light/deep sleep (ESP32)
**Know:** reduce wakeups; align timers; what work belongs in idle.
**Mini-project:** Compare current draw with normal vs tickless idle (if you have a meter).

---

# 14) Multicore & Affinity (if you move to dual-core ESP32)

**APIs (IDF):** pin tasks to core, CPU affinity, cross-core notifications.
**Know:** when to pin; avoiding contention.

---

# 15) Design Patterns (how pros structure RTOS apps)

* **Producer–Consumer**, **Command Queue per Task**, **Supervisor/Watchdog Task**, **Mailbox**, **Pub-Sub (EventGroups)**, **FSM in a task**.
  **Mini-project:** Command queue to a “device task”: messages = `{CMD, args}` (start/stop/sample-rate).

---

# 16) Capstone Ideas (pick one)

* **Data logger**: sensor task → queue → SD/Wi-Fi task; CLI task to set sample rate.
* **Industrial node**: MODBUS/RS485 task + sensor task + control task; watchdog/supervisor.
* **I/O hub**: UART bridge with stream buffers + command parser; timers for periodic status.

---

