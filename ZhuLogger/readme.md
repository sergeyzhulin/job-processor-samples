### This project implements a small C++17 logging library that matches the assignment requirements:

- Implementation in **modern C++ (C++17)**.
- **Thread-safe** logging from multiple threads.
- Support for **multiple outputs** (sinks) such as console and file. And can be extended.
- Support for **user-defined types** via `operator<<`.
- A **synchronous** logger with **pluggable sink processing policy**.
- Public API documented in headers and **validated with unit tests**.
- Portable implementation (Windows / Linux / macOS).

The design focuses on:

- **Safety & Reliability** – clearly defined ownership, no raw resource leaks.
- **Modularity** – logger core, sink interface, policies and concrete sinks are separated.
- **Efficiency** – minimal locking (single mutex for sink list), no unnecessary copies.
- **Readability & Maintainability** – small, focused classes, documented interfaces.
- **Simplicity** – straight synchronous design, with a clear extension point for more advanced behavior.

- **Warning level** is set to 4
- **Treat warning as Error** is ON

### Exception policy and integration with existing code

The assignment description does not state whether the rest of the codebase uses C++ exceptions, or whether 
exceptions might even be disabled at the compiler level. Because of this uncertainty, the logger is designed 
to keep exception handling configurable rather than hard-wired:

- The decision of **how to react to sink failures** is moved into a pluggable sink processing policy 
(`ISinkProcessingPolicy`). Different policies can:
  - swallow all exceptions (`BestEffortSinkPolicy`),
  - propagate them and effectively fail fast (`FailFastSinkPolicy`),
  - or implement project-specific reporting and metrics.
- A dedicated compile-time switch `LOG_ALLOW_SINK_EXCEPTIONS` is provided. When this macro is defined 
(e.g. in unit tests), `ILogSink::write` is allowed to throw so that policies can be tested realistically.
In normal builds the macro is not defined, and the interface can be treated as `noexcept`-friendly if that 
matches the host project’s error-handling strategy.

This approach allows the logger to be integrated into both exception-driven and exception-free environments 
without changing the public API or the logging call sites.

### How to build

There is CMakeLists.txt file in root folder.
Solution was tested with Visual Studio only.

Command to generate Visual Studio solution:
cmake -S . -B build -G "Visual Studio 17 2022"

After that: 
- Open the ZhuLogger.sln solution in Visual Studio.
- In Solution Explorer, find the logger_app project.
- Right-click on logger_app -> select Set as Startup Project.

Compile and run.


### Known Limitations and Shortcomings

**Synchronous I/O**

- All sink writes happen in the calling thread under a mutex.
- Heavy or slow sinks (e.g. network sinks, slow disks) can impact application latency.

**No built-in log level filtering per sink**

- The current implementation formats the message and sends it to all sinks.
- Filtering (e.g. per sink minimum level) would require an additional configuration layer.

**No log file rotation**

- FileSink simply appends to a single file.
- There is no size-based or time-based rotation logic built in.

**No asynchronous buffering / queueing**

- There is no internal queue for log messages; calls block until sinks complete.
- All these limitations are intentional to keep the implementation compact and focused for the assignment.

### Ideas for Further Development

If this code were to be evolved into a production logging component, reasonable next steps would be:

**Asynchronous logger backend

- Replace the direct sink invocation with a producer/consumer model:
	a. multiple threads enqueue log messages;
	b. dedicated logging thread dequeues and writes to sinks.

- This can be implemented first with a simple std::mutex + std::condition_variable queue, 
and later with a lock-free MPSC queue if needed.

**Log record structure

- Introduce a LogRecord containing structured data:
  timestamp, level, thread id, message text, optional category, etc.

- Sinks could then decide whether to use the preformatted line or format their own representation from structured fields.

**Per-sink configuration

- Minimal log level per sink;
- Optional filters by category or module;
- Different formats per sink (for example human-readable vs JSON)

**Error reporting / metrics

- Extend policies to call a user-provided error handler when a sink fails.
- Collect metrics such as number of failed writes, retry counts, etc.

**Log file rotation

- Add a RotatingFileSink that:
	rolls over daily or by size;
	manages old log files (for example keep N files).

**Integration with existing frameworks

- Adapter sinks for standard frameworks (for example spdlog, Boost.Log) if integration is required in a larger codebase.





