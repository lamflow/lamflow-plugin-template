#include <lmflow/plugin.hpp>

#include "threshold_kernel.hpp"

namespace lmflow_template {
LMFLOW_REGISTER_KERNEL(ThresholdKernel);
}  // namespace lmflow_template

// Export optional Plugin ABI v3 compatibility probes when built against
// LMFlow v0.11.0+ SDK headers; gracefully falls back on v0.5.x-v0.10.x SDKs.
#ifdef LMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX
LMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(
    "0.5.0",
    LMFLOW_HOST_FEATURE_KERNEL_HOOKS,
    "kernel_hooks")
#else
LMFLOW_DEFINE_KERNEL_PLUGIN()
#endif
