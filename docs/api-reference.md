# API Reference

- **Pipeline:** Embedding validation → Poincaré projection → distance kernel → hierarchy index/search
- **Verification Strategy:** Numerical edge cases; reference distances; recall/latency benchmarks
- Every entrypoint validates finite numbers, bounded lengths, and returns explicit typed errors rather than crashing.
