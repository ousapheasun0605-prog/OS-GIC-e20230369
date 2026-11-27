# Class Activity 3 — Socket Communication & Multithreading

- **Student Name:** SUN Ousaphea
- **Student ID:** e20230369
- **Date:** November 27, 2026

---

# Task 1: TCP Socket Communication (C)

## Compilation and Execution

The server and client programs were compiled using GCC and executed in separate terminals.

The server listened on port 8080, accepted the client's connection, received a message, and sent a response back to the client.

### Server Output

```text
Server: socket created (fd=3)
Server: bound to port 8080
Server: listening... waiting for a client to connect.
Server: client connected!
Server: received from client: "Hello from client!"
Server: sent response: "Hello from server!"
Server: connection closed.
```

### Client Output

```text
Client: socket created
Client: connecting to server on port 8080...
Client: connected!
Client: sent message: "Hello from client!"
Client: received from server: "Hello from server!"
Client: connection closed.
```

### Screenshot

![TCP socket communication](screenshots/task1_socket_exchange.png)

## Questions and Answers

**1. What is the role of `bind()`? Why doesn't the client call it?**

The `bind()` function assigns a specific IP address and port number to a socket. The server uses it to make itself available at a known address so clients can connect.

The client does not normally need to call `bind()` because the operating system automatically assigns an available temporary port when it connects to the server.

**2. What does `accept()` return? Is it the same socket as the listening socket?**

The `accept()` function returns a new socket file descriptor used to communicate with the connected client.

It is different from the original listening socket. The original socket continues listening for new connections, while the new socket handles communication with the connected client.

**3. What happens if you start the client before the server?**

The client cannot establish a connection because the server is not yet listening on the specified port.

The connection attempt normally fails with a connection-refused error. The server must start listening before the client can connect successfully.

**4. What does `htons(PORT)` do?**

`htons()` stands for Host To Network Short. It converts a 16-bit integer from the computer's host byte order into network byte order (Big Endian).

This ensures that the port number is represented correctly when used in network communication.

**5. Draw the socket call sequence for both server and client.**

```text
              SERVER                         CLIENT
                |                              |
             socket()                       socket()
                |                              |
              bind()                           |
                |                              |
             listen()                          |
                |                           connect()
                |                              |
             accept() <-------------------------|
                |                              |
             read() <------------------------ send()
                |                              |
             write() -----------------------> read()
                |                              |
              close()                       close()
                |                              |
```

---

# Task 2: POSIX Threads (C)

## Compilation and Execution

The pthread program was compiled using GCC with the `-pthread` option.

Four worker threads were created. Each thread incremented a shared counter 100,000 times.

The program was tested both without a mutex and with a mutex to observe the difference in synchronization.

## Output Without Mutex — Race Condition

Without mutex protection, multiple threads accessed and modified the shared counter simultaneously.

The actual counter value was lower than the expected value of 400,000.

Example from the recorded execution:

```text
All threads completed.
Expected counter value: 400000
Actual counter value:   304207

Race condition detected! Counter is incorrect.
Multiple threads modified shared_counter simultaneously.
```

## Output With Mutex — Correct Result

After adding a mutex, the shared counter was protected during the increment operation.

The final result matched the expected value.

```text
All threads completed.
Expected counter value: 400000
Actual counter value:   400000
Counter is correct! Mutex prevented the race condition.
```

## Screenshot

The following screenshot contains both experiments:

- Left: Execution without mutex, demonstrating the race condition.
- Right: Execution with mutex, demonstrating the correct counter value.

![POSIX threads with and without mutex](screenshots/task2_threads_output.png)

## Questions and Answers

**1. What is a race condition? Why does `shared_counter` produce an incorrect result in `threads.c`?**

A race condition occurs when multiple threads access and modify shared data simultaneously, and the final result depends on the timing and order of their operations.

In `threads.c`, all four threads increment the same `shared_counter`. Since incrementing involves reading, modifying, and writing the value, simultaneous operations can overwrite one another.

As a result, some increments are lost, and the final counter value may be lower than 400,000.

**2. What does `pthread_mutex_lock()` do? Why does it fix the race condition?**

`pthread_mutex_lock()` locks a mutex before a thread enters a critical section.

Only one thread can hold the mutex at a time. Other threads must wait until the mutex is unlocked.

This prevents multiple threads from modifying the shared counter simultaneously and ensures that all increments are counted correctly.

**3. What happens if you forget to call `pthread_join()`?**

`pthread_join()` makes the main thread wait until a specified worker thread finishes execution.

Without `pthread_join()`, the main thread may finish before all worker threads complete their work.

In the no-join experiment, the actual counter value was 100,000 instead of the expected 400,000. This demonstrated that the main thread could continue before all worker threads completed.

**4. How is a thread different from a process? What do threads share and what is private to each thread?**

A process is an independent program in execution with its own address space and resources.

A thread is an individual execution unit within a process.

Threads belonging to the same process share:

- Code section
- Data section
- Heap memory
- Open files and other process resources

Each thread has its own:

- Stack
- Registers
- Program counter
- Thread ID

Threads are generally lighter than processes because they share resources within the same address space.

---

# Task 3: Java Multithreading

Three Java programs were implemented to demonstrate different approaches to multithreading:

1. `ThreadDemo.java`
2. `RunnableDemo.java`
3. `PoolDemo.java`

## 1. ThreadDemo

The `ThreadDemo.java` program demonstrates creating threads by extending the `Thread` class.

Three worker threads named Alpha, Beta, and Gamma were created. Each thread counted from 1 to 5 and displayed its thread ID.

The main thread used `join()` to wait for all three worker threads to finish.

### Recorded Output

```text
Main thread (ID: 1): starting...
PID: 1980 — observe threads with ps or htop

[Alpha] Count: 1 (Thread ID: 18)
[Beta] Count: 1 (Thread ID: 19)
[Gamma] Count: 1 (Thread ID: 20)

[Alpha] Count: 2 (Thread ID: 18)
[Beta] Count: 2 (Thread ID: 19)
[Gamma] Count: 2 (Thread ID: 20)

[Alpha] Count: 3 (Thread ID: 18)
[Beta] Count: 3 (Thread ID: 19)
[Gamma] Count: 3 (Thread ID: 20)

[Alpha] Count: 4 (Thread ID: 18)
[Beta] Count: 4 (Thread ID: 19)
[Gamma] Count: 4 (Thread ID: 20)

[Alpha] Count: 5 (Thread ID: 18)
[Beta] Count: 5 (Thread ID: 19)
[Gamma] Count: 5 (Thread ID: 20)

[Alpha] Finished!
[Beta] Finished!
[Gamma] Finished!

Main thread: all threads finished.
```

## 2. RunnableDemo

The `RunnableDemo.java` program demonstrates creating threads by implementing the `Runnable` interface.

Three worker threads were created:

- Download
- Process
- Upload

Each thread performed three steps. The main thread waited for all tasks to complete using `join()`.

### Recorded Output

```text
Main: creating threads with Runnable interface

[Download] Step 1 (Thread: downloader, ID: 18)
[Process] Step 1 (Thread: processor, ID: 19)
[Upload] Step 1 (Thread: uploader, ID: 20)

[Process] Step 2 (Thread: processor, ID: 19)
[Download] Step 2 (Thread: downloader, ID: 18)
[Upload] Step 2 (Thread: uploader, ID: 20)

[Process] Step 3 (Thread: processor, ID: 19)
[Download] Step 3 (Thread: downloader, ID: 18)
[Upload] Step 3 (Thread: uploader, ID: 20)

Main: all tasks completed.
```

## 3. PoolDemo

The `PoolDemo.java` program demonstrates thread pool management using `ExecutorService`.

A fixed thread pool containing two worker threads was created to execute six tasks.

Only two tasks could execute simultaneously. The remaining tasks waited until a worker thread became available.

### Recorded Output

```text
Main: creating thread pool with 2 threads for 6 tasks

Task 1 started on thread pool-1-thread-1 (ID: 18)
Task 2 started on thread pool-1-thread-2 (ID: 19)

Task 1 completed on thread pool-1-thread-1
Task 3 started on thread pool-1-thread-1 (ID: 18)

Task 2 completed on thread pool-1-thread-2
Task 4 started on thread pool-1-thread-2 (ID: 19)

Task 3 completed on thread pool-1-thread-1
Task 5 started on thread pool-1-thread-1 (ID: 18)

Task 4 completed on thread pool-1-thread-2
Task 6 started on thread pool-1-thread-2 (ID: 19)

Task 5 completed on thread pool-1-thread-1
Task 6 completed on thread pool-1-thread-2

Main: all tasks completed. Pool shut down.
```

## Screenshot

The following combined screenshot contains the output of all three Java programs:

- Upper-left: RunnableDemo
- Lower-left: PoolDemo
- Right: ThreadDemo

![Java multithreading programs](screenshots/task3_java_output.png)

## Questions and Answers

**1. What is the difference between extending `Thread` and implementing `Runnable`? When would you prefer one over the other?**

Extending `Thread` means creating a subclass of the `Thread` class and overriding its `run()` method to define the task.

Implementing `Runnable` means creating a class that implements the `Runnable` interface and defines the task inside its `run()` method. The object can then be passed to a `Thread` constructor.

I would generally prefer implementing `Runnable` because it separates the task from the thread executing it. It also allows the class to extend another class because Java does not support multiple class inheritance.

**2. In `PoolDemo`, why do only 2 tasks run simultaneously even though 6 are submitted?**

Only two tasks run simultaneously because the program uses a fixed thread pool created with `Executors.newFixedThreadPool(2)`.

This creates exactly two worker threads. The other four tasks wait in the task queue until a worker thread becomes available.

**3. What does `thread.join()` do in Java? What happens if you remove it from `ThreadDemo`?**

`thread.join()` makes the calling thread wait until the specified thread finishes execution.

In `ThreadDemo`, the main thread calls `join()` on all three worker threads to ensure they finish before printing the final completion message.

If `join()` is removed, the main thread may continue before all workers finish. However, Java's default worker threads are non-daemon threads, so the JVM normally continues running until they complete.

**4. Why is `ExecutorService` considered better than manually creating threads for large applications?**

`ExecutorService` makes thread management easier by providing a thread pool.

Its advantages include:

- Reusing existing threads.
- Limiting the number of simultaneously running threads.
- Managing tasks through a queue.
- Providing methods to shut down the pool.
- Making concurrent applications easier to organize and maintain.

It is useful for applications that need to execute many tasks efficiently.

---

# Task 4: Observing Threads in Linux & Windows

## 1. Linux Thread Observation Using `ps -eLf`

The `ps -eLf` command was used to display threads running on the Linux system.

The output showed multiple entries belonging to the same process, with different LWP values representing individual threads.

## 2. Linux Thread Observation Using htop

The `htop` utility was used to observe the threads created by `threads_observe`.

The program created four worker threads and one main thread, giving a total of five threads.

The process list displayed information such as:

- PID
- NLWP
- CPU
- PROCESSOR
- Command

### Screenshot — htop Threads

![htop thread observation](screenshots/task4_htop_threads.png)

## 3. Kernel Thread Observation

The `K` key was used to toggle kernel-thread visibility in htop.

However, the WSL environment did not expose the expected Linux kernel-thread hierarchy. The htop header displayed `0 kthr`.

PID 2 appeared as `init-systemd(Ub...)` instead of `kthreadd`.

Therefore, the expected kernel-thread hierarchy could not be observed in this environment.

### Screenshot — htop Kernel Thread Visibility

![htop kernel thread observation](screenshots/task4_htop_kernel_threads.png)

## 4. Inspecting PID 2 and Its Child Processes

The following commands were used:

```bash
ps -p 2 -o pid,ppid,comm

ps --ppid 2 -o pid,ppid,psr,comm | head -15

ls -l /proc/2
```

In this WSL environment, PID 2 appeared as `init-systemd(Ub...)` rather than `kthreadd`.

Some entries under `/proc/2` also returned permission-denied messages because they were restricted to root.

### Screenshot — Kernel Process Inspection

![PID 2 and process tree](screenshots/task4_kernel_threads.png)

## 5. Linux Thread Details Using ps -L

The following command was used to inspect the individual threads:

```bash
ps -L -o pid,lwp,nlwp,psr,stat,comm -p 3317
```

### Recorded Output

```text
PID    LWP    NLWP   PSR   STAT   COMMAND
3317   3317   5      0     Sl     threads_observe
3317   3322   5      0     Sl     threads_observe
3317   3323   5      0     Sl     threads_observe
3317   3324   5      1     Sl     threads_observe
3317   3325   5      1     Sl     threads_observe
```

The output showed:

- Process PID: 3317
- Total threads (NLWP): 5
- Main thread LWP: 3317
- Four additional worker threads.
- Three threads last ran on CPU core 0.
- Two threads last ran on CPU core 1.

### Screenshot — Linux ps Thread Details

![Linux ps thread details](screenshots/task4_linux_ps_threads.png)

## 6. Windows Thread Observation Using Task Manager

Windows Task Manager was used to observe Java processes and their thread counts.

The Details tab was selected, and the Threads column was displayed.

### Recorded Results

| Process | PID | Threads |
|---|---:|---:|
| java.exe | 5468 | 3 |
| java.exe | 12908 | 25 |

The second Java process was consistent with the temporary Java thread observation program.

This demonstrated that the JVM creates additional internal threads beyond the application threads.

### Screenshot — Windows Task Manager

![Windows Task Manager thread observation](screenshots/task4_taskmanager_threads.png)

## Questions and Answers

**1. In the `ps -eLf` output, what is the LWP column? How does it relate to threads?**

LWP stands for Lightweight Process. It represents the individual thread ID within a process.

Threads belonging to the same process share the same PID but have different LWP values. Each LWP identifies an individual thread that can be scheduled independently.

**2. How many entries did you find in `/proc/<PID>/task/`? Does it match the number of threads in your program (including the main thread)?**

I found five entries in `/proc/2497/task/`.

The entries were:

```text
2497
2500
2501
2502
2504
```

Yes, this matches the five threads in the observation program: one main thread and four worker threads.

**3. In Task Manager, why does `java.exe` show more threads than the three you created? What are the extra threads?**

The Java Virtual Machine (JVM) creates additional internal threads to manage its operations.

These threads perform background activities such as garbage collection, Just-In-Time (JIT) compilation, and other JVM management tasks.

Therefore, the total number of threads shown in Task Manager can be greater than the number of application threads created by the programmer.

**4. Compare how Linux (`ps`, `/proc`) and Windows (Task Manager) display threads. Which gives more detail?**

Linux provides more detailed thread information through commands such as `ps -eLf`, `ps -L`, and `/proc/<PID>/task/`.

It allows users to inspect individual thread IDs, process IDs, thread counts, processor cores, and thread states.

Windows Task Manager provides a simpler overview by displaying the total number of threads belonging to each process.

Linux provides more detailed information because individual threads can be inspected directly through system commands and virtual filesystem entries.

**5. What is `kthreadd`, and what is its PID? Name three kernel threads you found in htop or ps, and say how you can tell that they are kernel threads.**

`kthreadd` is a Linux kernel thread responsible for creating and managing other kernel threads. Its PID is 2.

In a normal Linux environment, kernel threads can be identified by their position under `kthreadd` in the process tree and by their names, which commonly appear in square brackets in process listings.

However, in my WSL environment, PID 2 appeared as `init-systemd(Ub...)` instead of `kthreadd`. The htop display also showed zero kernel threads.

Therefore, I could not identify three kernel threads because the WSL environment did not expose the expected kernel-thread hierarchy.

**6. In htop and in the output of `ps -L`, which thread has an ID equal to the PID, and what is NLWP? On which cores (PSR or PROCESSOR) did your threads run?**

The main thread has an ID equal to the process PID.

In my observation, the process PID was 3317, and its NLWP value was 5, representing the main thread and four worker threads.

According to the PSR column:

- Three threads last ran on CPU core 0.
- Two threads last ran on CPU core 1.

**7. What do the keys `H` and `K` do in htop? What would you not see without them?**

The `H` key toggles the display of user threads, while the `K` key toggles the display of kernel threads.

Without `H`, individual user threads would not be displayed in the process list. Without `K`, kernel threads would be hidden from the display.

---

# Reflection

Through this activity, I learned how processes communicate using TCP sockets and how multiple threads can execute concurrently within the same process.

The socket communication task helped me understand how a server listens for connections and how a client sends and receives messages using socket functions.

The POSIX Threads task demonstrated the importance of synchronization. I observed how a race condition can produce incorrect results when multiple threads modify shared data simultaneously. Using a mutex solved the problem and ensured that the final counter value was correct.

The Java multithreading task helped me understand the differences between extending the `Thread` class, implementing `Runnable`, and using `ExecutorService` to manage a thread pool.

Finally, observing threads through Linux commands, htop, and Windows Task Manager helped me understand how operating systems manage processes and threads. I also learned that WSL may restrict access to certain kernel-level information compared with a native Linux environment.

Overall, this activity improved my understanding of socket communication, concurrency, thread synchronization, and operating system process and thread management.

---

# Screenshot Checklist

The following screenshots are included in the `screenshots/` directory:

| No. | Screenshot | Description |
|---:|---|---|
| 1 | `task1_socket_exchange.png` | TCP client and server communication |
| 2 | `task2_threads_output.png` | Race condition and mutex comparison |
| 3 | `task3_java_output.png` | ThreadDemo, RunnableDemo, and PoolDemo |
| 4 | `task4_htop_threads.png` | Linux thread observation |
| 5 | `task4_htop_kernel_threads.png` | Kernel-thread visibility in WSL |
| 6 | `task4_kernel_threads.png` | PID 2 and process tree inspection |
| 7 | `task4_linux_ps_threads.png` | Linux thread details using ps -L |
| 8 | `task4_taskmanager_threads.png` | Windows Task Manager thread observation |

