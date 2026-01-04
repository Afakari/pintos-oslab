
# Pintos OS Lab Assignment

This project uses the **Pintos educational operating system** together with a **predefined Docker environment** to avoid manual setup of system dependencies such as **Bochs, QEMU, and libvirt**.

Special thanks to **[PKU-OS](https://github.com/PKU-OS)** for providing the Docker-based Pintos environment.

## Docker Environment Setup

Instead of installing Pintos dependencies locally, we use a prebuilt Docker image based on **Ubuntu 18.04**.

Clone the Dockerfile repository:

```bash
git clone git@github.com:PKU-OS/Pintos-dockerfile.git
```

This repository contains everything needed to run Pintos inside a container.
## Download and Extract Pintos

Download the official Pintos source code:

```bash
wget https://web.stanford.edu/class/cs140/projects/pintos/pintos.tar.gz`
```

> Alternatively, you may use the Pintos fork provided by **PKU-OS**.

Extract the archive:

```bash
tar xvf pintos.tar.gz
```

This creates a `pintos/` directory. Enter it:

```bash
cd pintos
```


## Running Pintos Using Docker

Launch the Docker container and mount the Pintos source directory:

```bash
docker run --rm --name pintos -it \
  -v $(pwd):/home/PKUOS/pintos \
  pkuflyingpig/pintos bash
  ```

This mounts your local Pintos directory into the container so all changes persist outside Docker.
## Booting the Pintos Kernel

Inside the container:

```bash
cd pintos/src/threads
make
pintos --
``` 

Expected output:

```perl
qemu-system-i386 -device isa-debug-exit -drive format=raw,media=disk,index=0,file=/tmp/dMWwtrdIdV.dsk -m 4 -net none -nographic -monitor null
Pintos hda1
Loading............
Kernel command line:
Thread main Initialized
Pintos booting with 3,968 kB RAM... 367 pages available in kernel pool. 367 pages available in user pool.
Thread idle Initialized
Calibrating timer... 117,760,000 loops/s.
Boot complete.
``` 

This confirms that Pintos is running correctly.
## Harmless Modification: Thread Initialization
To verify that kernel modifications work, we add a simple log message.
Edit the file`src/threads/thread.c`
Add a line inside the `init_thread()` function:
```c
printf("Happy threading\n");
```
Rebuild the kernel:
```bash
make clean
make
```
Run Pintos with a test:
```bash
pintos -- run alarm-multiple
```

You should see your message printed during thread initialization.

## Implementing an Alarm Clock

The alarm clock is implemented by modifying the **timer subsystem** located in:

```bash
src/devices/timer.c
```

### Design Overview

-   Introduce a global `sleep_list` to track sleeping threads
-   Store threads ordered by **wake-up tick (ascending order)**
-   Each sleeping thread records its `wake_tick`
-   Threads block instead of busy-waiting
-   The timer interrupt handler wakes threads whose time has arrived

### Key Components
1.  **Ordered Sleep List**
    -   Maintains threads sorted by wake-up time
    -   Comparison function based on `wake_tick`

2.  **`timer_sleep()`**
    -   Calculates wake-up time
    -   Inserts the current thread into `sleep_list`
    -   Blocks the thread

3.  **`timer_interrupt()`**
    -   Runs on every timer tick
    -   Checks the front of `sleep_list`
    -   Unblocks threads whose wake-up time has elapsed

4.  **Interrupt Safety**
    -   Interrupts are disabled while manipulating `sleep_list`
    -   Ensures correctness under concurrent access

## Adding Tests

All thread-related tests are located in:

`src/tests/threads/`

### New Test: `alarm-multiple`
Steps:
1.  Create a new test file:
    ```bash
    alarm-multiple.c
    ``` 
    This test spawns multiple threads that sleep for different durations and verifies correct wake-up order.
2.  Add expected output:
    ```bash
    alarm-multiple.ck
    ``` 
3.  Register the test in:
    -   `test.c`
    -   `test.h`
    -   `Makefile`
    -   `make.tests`

This allows the Pintos test framework to discover and execute the test.

## Running the Test Suite

Rebuild and execute all thread tests:
```bash
cd src/threads
make clean
make
make check
```

Expected output:

```bash
pass tests/threads/alarm-single
pass tests/threads/new-alarm-order
pass tests/threads/new-alarm-simultaneous
pass tests/threads/alarm-multiple
pass tests/threads/alarm-simultaneous
```

All tests passing confirms the alarm clock implementation is correct.