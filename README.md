📘 Task Scheduler  – C Implementation

A mini real-time task scheduler with priorities, dynamic tasks, and one-shot execution.

----------------------------------------------------------------------------------------------------------

🧩 Overview
This project implements a lightweight Task Scheduler in pure C — similar to what embedded systems use (RTOS-style).

It supports:

✔ Dynamic tasks (Linked List)

✔ Task priority (0 = highest)

✔ Periodic tasks

✔ One-shot tasks

✔ Enable/disable tasks

✔ Accurate time-based scheduling

✔ CPU-friendly sleep

Perfect for beginners learning embedded systems, RTOS concepts, and low-level programming.

---------------------------------------------------------------------------------------------------------
🚀 Features
🔹 1. Dynamic Tasks (Linked List)

Tasks are stored in a linked list, allowing unlimited tasks and runtime flexibility.

🔹 2. Priority Scheduling

The scheduler always executes the highest-priority task first
(priority 0 → highest).

🔹 3. One-Shot Tasks

Some tasks execute only once, then automatically disable themselves.

🔹 4. Periodic Tasks

Each task has its own interval (500ms, 1000ms, …).

🔹 5. CPU Optimization

A tiny sleep_ms(5) prevents 100% CPU usage.

---------------------------------------------------------------------------------------------------------



📂 Project Structure
task_scheduler.c   → main scheduler + tasks + linked list




---------------------------------------------------------------------------------------------------------

🧪 Example Output
=== Task Scheduler  (C) ===

[300 ms] Running: InitOnce (prio=0)
   [Task] Initialization done (one-shot).

[500 ms] Running: BlinkLED (prio=1)
   [Task] Blinking LED...

[1000 ms] Running: BlinkLED (prio=1)
[1000 ms] Running: ReadSensor (prio=2)
   [Task] Reading sensor...

[2000 ms] Running: BlinkLED (prio=1)
[2000 ms] Running: ReadSensor (prio=2)
[2000 ms] Running: PrintStatus (prio=3)
   [Task] System OK

...



---------------------------------------------------------------------------------------------------------

🔧 How It Works

Each task contains:

typedef struct Task {
    char name[32];
    TaskFunc func;
    int interval_ms;
    int last_run;
    int priority;
    bool enabled;
    bool one_shot;
    struct Task* next;
} Task;


The scheduler:

Checks all tasks

Finds tasks ready to run

Chooses the highest-priority ready task

Executes it

Disables it if one-shot

Sleeps 5ms

Repeats until time limit expires




---------------------------------------------------------------------------------------------------------

🖥️ How to Compile
Windows (MinGW)
gcc task_scheduler.c -o scheduler.exe
./scheduler.exe

Linux / Mac
gcc task_scheduler.c -o scheduler
./scheduler




---------------------------------------------------------------------------------------------------------

🎯 Why This Project Is Valuable?

This project demonstrates strong understanding of:

✔ Memory management

✔ Pointer manipulation

✔ Function pointers

✔ Linked lists

✔ Timers and system time

✔ Real-time scheduling concepts

✔ Embedded-style task management

Essential for:

🔧 Embedded Firmware Engineer

💻 C/C++ Developer

⚙️ System Programmer

🧩 OS / Kernel Basics

📜 License

for learning and personal use.



---------------------------------------------------------------------------------------------------------




