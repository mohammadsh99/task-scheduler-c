#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifdef _WIN32
  #include <windows.h>
  // وقت بالميلي ثانية من النظام (monotonic)
  long long now_ms() {
      return (long long)GetTickCount64();
  }
  void sleep_ms(int ms) {
      Sleep(ms);
  }
#else
  #include <time.h>
  #include <unistd.h>
  long long now_ms() {
      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000LL;
  }
  void sleep_ms(int ms) {
      usleep(ms * 1000);
  }
#endif

typedef void (*TaskFunc)(void);

typedef struct Task {
    char name[32];
    TaskFunc func;

    int interval_ms;          // كل كم ms تعمل
    int priority;             // رقم أقل = أولوية أعلى
    bool enabled;             // تشغيل/إيقاف
    bool one_shot;            // تعمل مرة واحدة فقط

    long long last_run_ms;    // آخر مرة اشتغلت
    struct Task *next;
} Task;

static Task *head = NULL;

/* -------------------- إدارة المهام -------------------- */

Task* add_task(const char *name, TaskFunc func, int interval_ms, int priority, bool one_shot) {
    Task *t = (Task*)malloc(sizeof(Task));
    if (!t) return NULL;

    strncpy(t->name, name, sizeof(t->name)-1);
    t->name[sizeof(t->name)-1] = '\0';

    t->func = func;
    t->interval_ms = interval_ms;
    t->priority = priority;
    t->enabled = true;
    t->one_shot = one_shot;
    t->last_run_ms = 0;

    t->next = head;
    head = t;
    return t;
}

Task* find_task(const char *name) {
    for (Task *c = head; c; c = c->next)
        if (strcmp(c->name, name) == 0) return c;
    return NULL;
}

void set_task_enabled(const char *name, bool enabled) {
    Task *t = find_task(name);
    if (!t) {
        printf("Task not found: %s\n", name);
        return;
    }
    t->enabled = enabled;
}

void remove_task(const char *name) {
    Task *cur = head, *prev = NULL;
    while (cur) {
        if (strcmp(cur->name, name) == 0) {
            if (prev) prev->next = cur->next;
            else head = cur->next;
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void clear_tasks() {
    Task *cur = head;
    while (cur) {
        Task *n = cur->next;
        free(cur);
        cur = n;
    }
    head = NULL;
}

/* -------------------- الـ Scheduler -------------------- */
/*
  كل دورة:
  1) نبحث عن كل المهام "المستحقة" (Due)
  2) نشغّلها حسب Priority (الأعلى أولاً)
  3) لو one_shot نوقفها أو نحذفها بعد التشغيل
  4) نعمل sleep صغير لتخفيف CPU
*/

Task* pick_highest_priority_due(long long now) {
    Task *best = NULL;

    for (Task *c = head; c; c = c->next) {
        if (!c->enabled) continue;

        long long elapsed = now - c->last_run_ms;
        if (elapsed >= c->interval_ms) {
            if (!best || c->priority < best->priority) {
                best = c;
            }
        }
    }
    return best;
}

void run_scheduler(long long run_for_ms, int idle_sleep_ms) {
    long long start = now_ms();

    while (now_ms() - start < run_for_ms) {
        long long now = now_ms();

        // شغّل كل المهام المستحقة حسب الأولوية
        while (1) {
            Task *due = pick_highest_priority_due(now);
            if (!due) break;

            printf("[%lld ms] Running: %s (prio=%d)\n", now - start, due->name, due->priority);
            due->func();
            due->last_run_ms = now;

            if (due->one_shot) {
                // تعمل مرة واحدة ثم تتوقف
                due->enabled = false;
                // إذا تحب حذفها نهائيًا:
                // remove_task(due->name);
            }

            // تحديث الوقت بعد تنفيذ مهمة (لضمان دقة)
            now = now_ms();
        }

        // Sleep صغير لتقليل استهلاك CPU
        sleep_ms(idle_sleep_ms);
    }
}

/* -------------------- مهام مثال (نفس الثلاثة) -------------------- */

void task_read_sensor() {
    printf("   [Task] Reading sensor...\n");
}

void task_blink_led() {
    printf("   [Task] Blinking LED...\n");
}

void task_print_status() {
    printf("   [Task] System OK ✅\n");
}

/* -------------------- main -------------------- */


void task_init_once() {
    printf("   [Task] Initialization done (one-shot).\n");
}

int main() {
    printf("=== Task Scheduler V2 (C) ===\n");

    add_task("BlinkLED",   task_blink_led,   500,  1, false);
    add_task("ReadSensor", task_read_sensor, 1000, 2, false);
    add_task("PrintStatus",task_print_status,2000, 3, false);

    // مهمة تعمل مرة واحدة فقط
    add_task("InitOnce", task_init_once, 300, 0, true);

    run_scheduler(10000, 5);
    clear_tasks();
    printf("Done.\n");
    return 0;
}
