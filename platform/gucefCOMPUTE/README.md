# gucefCOMPUTE

Compute work on devices: typeless buffers, kernels, command lists, queues and fences over pluggable backends. A CPU backend is built in; further backends are plugins that register themselves.

## Main classes

`CComputeBackendRegistry`, `CComputeBackend`, `CComputeDevice`; `CComputeBuffer`, `CComputeKernel`, `CComputeKernelRegistry`; `CComputeCommandList`, `CComputeQueue`, `CComputeFence`; `CComputeHostBatch`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS.
- Used by: computebridgeMATH; also the test application(s) gucefCOMPUTE_TestApp.
