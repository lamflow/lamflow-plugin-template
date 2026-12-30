#ifndef LAMFLOW_TEMPLATE_THRESHOLD_KERNEL_HPP_
#define LAMFLOW_TEMPLATE_THRESHOLD_KERNEL_HPP_

#include <cstdint>
#include <string>

#include <lamflow/flow.hpp>

namespace lamflow_template {

// Minimal, idiomatic Core ABI v6 / Plugin ABI v3 kernel:
//   - Declares static port contracts in GetContract() (visible to
//     `lamflow kernels --json --contracts`).
//   - Validates node options once in Initialize().
//   - Resets per-run counters in BeginRun() and logs a summary in EndRun().
//   - Emits scaled I64 packets tagged with metadata for `type: route`.
class ThresholdKernel : public lamflow::Kernel {
 public:
  static void GetContract(lamflow::Contract& c) {
    c.InputSetBuiltin(0, LAMFLOW_TYPE_I64);
    c.OutputSetBuiltin(0, LAMFLOW_TYPE_I64);
  }

  lamflow::Status Initialize(lamflow::Context& cc) override {
    threshold_ = cc.OptionI64("threshold", 10);
    scale_ = cc.OptionI64("scale", 1);
    if (scale_ == 0) {
      return cc.Fail("ThresholdKernel: options.scale must be non-zero");
    }
    return lamflow::Status::Ok();
  }

  lamflow::Status BeginRun(lamflow::Context& /*cc*/) override {
    items_processed_ = 0;
    items_above_ = 0;
    return lamflow::Status::Ok();
  }

  lamflow::Status Process(lamflow::Context& cc) override {
    int64_t value = 0;
    if (!cc.Input(0).AsI64(&value)) {
      return cc.Fail("ThresholdKernel: input 0 must be I64");
    }

    const int64_t scaled = value * scale_;
    const bool above = scaled >= threshold_;
    const int64_t delta = scaled - threshold_;

    lamflow::Packet out = lamflow::Packet::FromI64(scaled).At(cc.InputTimestamp());
    if (out.SetMetadata("above_threshold", above) != LAMFLOW_OK ||
        out.SetMetadata("delta", delta) != LAMFLOW_OK) {
      return cc.Fail("ThresholdKernel: failed to attach packet metadata");
    }

    ++items_processed_;
    cc.CounterAdd("items_processed", 1);
    if (above) {
      ++items_above_;
      cc.CounterAdd("items_above_threshold", 1);
    }

    cc.Emit(0, std::move(out));
    return lamflow::Status::Ok();
  }

  lamflow::Status EndRun(lamflow::Context& cc) override {
    const std::string summary =
        "ThresholdKernel run complete: processed=" + std::to_string(items_processed_) +
        ", above_threshold=" + std::to_string(items_above_);
    cc.LogInfo(summary.c_str());
    return lamflow::Status::Ok();
  }

 private:
  int64_t threshold_ = 10;
  int64_t scale_ = 1;
  int64_t items_processed_ = 0;
  int64_t items_above_ = 0;
};

}  // namespace lamflow_template

#endif  // LAMFLOW_TEMPLATE_THRESHOLD_KERNEL_HPP_
