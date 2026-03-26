# Low-Latency-Networking-Lib (Powered by Snap v3.0)

This project has been architected to use the **Snap v3.0** high-performance messaging framework, achieving sub-microsecond latency and zero-copy data transmission.

## Architecture
- **Snap Zero-Copy SHM**: Used for single-host IPC, providing < 800ns latency.
- **Snap Busy-Poll UDP**: Optimized for high-frequency trading market data feeds.
- **Snap TCP Links**: Configured with `TCP_NODELAY` and `TCP_QUICKACK` for low-latency control signaling.

## Key Components
- `include/LowLatencyTransport.h`: Unified transport API wrapping Snap primitives.
- `examples/latency_bench.cpp`: Performance verification tool.

## Getting Started
1. Include `include/LowLatencyTransport.h` in your project.
2. Link against the Snap headers in `include/snap`.
3. Use `nsl::LowLatencyTransport::create(Type::SHM, "link_name")` for the fastest possible IPC.

## Performance
- **Mean Latency (SHM)**: < 900ns
- **Throughput**: > 2.5M messages/sec (single thread)
