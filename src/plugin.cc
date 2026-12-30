#include <lamflow/plugin.hpp>

#include "threshold_kernel.hpp"

namespace lamflow_template {
LAMFLOW_REGISTER_KERNEL(ThresholdKernel);
}  // namespace lamflow_template

// Export optional Plugin ABI v3 compatibility probes when built against
// LamFlow v0.11.0+ SDK headers; gracefully falls back on v0.5.x-v0.10.x SDKs.
#ifdef LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX
LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(
    "0.5.0",
    LAMFLOW_HOST_FEATURE_KERNEL_HOOKS,
    "kernel_hooks")
#else
LAMFLOW_DEFINE_KERNEL_PLUGIN()
#endif
