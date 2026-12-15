#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace falcon::dsl {

class ExecutionContext {
public:
  void push(const std::filesystem::path &source_file) {
    source_files_.push_back(source_file);
  }

  void pop() noexcept {
    if (!source_files_.empty()) {
      source_files_.pop_back();
    }
  }

  [[nodiscard]]
  bool empty() const noexcept {
    return source_files_.empty();
  }

  [[nodiscard]]
  const std::filesystem::path &current_source_file() const {
    static const std::filesystem::path empty_path;

    if (source_files_.empty()) {
      return empty_path;
    }

    return source_files_.back();
  }

  [[nodiscard]]
  std::string script_directory() const {
    if (source_files_.empty()) {
      return {};
    }

    return source_files_.back().parent_path().string();
  }

private:
  std::vector<std::filesystem::path> source_files_;
};

class ExecutionScope {
public:
  ExecutionScope(ExecutionContext &context,
                 const std::filesystem::path &source_file)
      : context_(context) {

    context_.push(source_file);
  }

  ~ExecutionScope() noexcept { context_.pop(); }

  ExecutionScope(const ExecutionScope &) = delete;
  ExecutionScope &operator=(const ExecutionScope &) = delete;

  ExecutionScope(ExecutionScope &&) = delete;
  ExecutionScope &operator=(ExecutionScope &&) = delete;

private:
  ExecutionContext &context_;
};

} // namespace falcon::dsl
