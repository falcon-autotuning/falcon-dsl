#define FALCON_IMPLEMENT_RUNTIME_HOOK

#include <falcon-typing/FFIHelpers.hpp>
#include <falcon-typing/FalconRuntime.hpp>

#include <stdexcept>
#include <string>

using namespace falcon::typing;
using namespace falcon::typing::ffi::wrapper;

extern "C" {

// ---------------------------------------------------------------------------
// GetWorkingDirectory
// ---------------------------------------------------------------------------

void GetWorkingDirectory(const FalconParamEntry *params, int32_t count,
                         FalconResultSlot *out, int32_t *out_count) {

  (void)params;
  (void)count;

  const std::string directory = Runtime::working_directory();

  pack_single(directory, out, out_count);
}

// ---------------------------------------------------------------------------
// SetWorkingDirectory
// ---------------------------------------------------------------------------

void SetWorkingDirectory(const FalconParamEntry *params, int32_t count,
                         FalconResultSlot * /*out*/, int32_t *out_count) {

  auto pm = unpack_params(params, count);

  const auto &directory = std::get<std::string>(pm.at("path"));

  Runtime::set_working_directory(directory);

  *out_count = 0;
}

// ---------------------------------------------------------------------------
// GetScriptDirectory
// ---------------------------------------------------------------------------

void GetScriptDirectory(const FalconParamEntry *params, int32_t count,
                        FalconResultSlot *out, int32_t *out_count) {

  (void)params;
  (void)count;

  const std::string directory = Runtime::script_directory();

  pack_single(directory, out, out_count);
}

// ---------------------------------------------------------------------------
// TrySetWorkingDirectory
//
// Returns true if the runtime correctly rejects an invalid directory.
// ---------------------------------------------------------------------------

void TrySetWorkingDirectory(const FalconParamEntry *params, int32_t count,
                            FalconResultSlot *out, int32_t *out_count) {

  auto pm = unpack_params(params, count);

  const auto &directory = std::get<std::string>(pm.at("path"));

  bool rejected = false;

  try {
    Runtime::set_working_directory(directory);
  } catch (const std::runtime_error &) {
    rejected = true;
  }

  pack_single(rejected, out, out_count);
}

// ---------------------------------------------------------------------------
// Script directory getters for nested execution-context tests
// ---------------------------------------------------------------------------

void GetMainScriptDirectory(const FalconParamEntry *params, int32_t count,
                            FalconResultSlot *out, int32_t *out_count) {

  (void)params;
  (void)count;

  pack_single(Runtime::script_directory(), out, out_count);
}

void GetImportedScriptDirectory(const FalconParamEntry *params, int32_t count,
                                FalconResultSlot *out, int32_t *out_count) {

  (void)params;
  (void)count;

  pack_single(Runtime::script_directory(), out, out_count);
}

void GetNestedScriptDirectory(const FalconParamEntry *params, int32_t count,
                              FalconResultSlot *out, int32_t *out_count) {

  (void)params;
  (void)count;

  pack_single(Runtime::script_directory(), out, out_count);
}
}
