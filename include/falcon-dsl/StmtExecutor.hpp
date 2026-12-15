#pragma once

#include "falcon-atc/AST.hpp"
#include "falcon-dsl/ExecutionScope.hpp"
#include "falcon-dsl/ExprEvaluator.hpp"
#include "falcon-dsl/FunctionRegistry.hpp"
#include "falcon-dsl/TypeRegistry.hpp"
#include <falcon-typing/PrimitiveTypes.hpp>
#include <memory>
#include <string>

namespace falcon::dsl {

struct ControlFlow {
  enum class Type {
    None,       // Continue execution
    Transition, // Move to another state
    Terminal,   // End autotuner execution
  };

  Type type = Type::None;
  std::string target_state;
  std::vector<typing::RuntimeValue> parameters;

  static ControlFlow none() {
    return ControlFlow{
        .type = Type::None,
        .target_state = "",
        .parameters = {},
    };
  }

  static ControlFlow transition(std::string state,
                                std::vector<typing::RuntimeValue> params = {}) {
    return ControlFlow{
        .type = Type::Transition,
        .target_state = std::move(state),
        .parameters = std::move(params),
    };
  }

  static ControlFlow terminal() {
    return ControlFlow{
        .type = Type::Terminal,
        .target_state = "",
        .parameters = {},
    };
  }
};

class StmtExecutor {
public:
  /**
   * @brief Construct executor with variable environment, function registry, and
   * type registry.
   */
  StmtExecutor(typing::ParameterMap &variables,
               std::shared_ptr<FunctionRegistry> functions,
               std::shared_ptr<TypeRegistry> types,
               std::shared_ptr<ExecutionContext> execution_context);

  ControlFlow execute(const atc::Stmt &stmt);
  ControlFlow
  execute_block(const std::vector<std::unique_ptr<atc::Stmt>> &stmts);

private:
  ControlFlow exec_var_decl(const atc::VarDeclStmt &stmt);
  ControlFlow exec_assign(const atc::AssignStmt &stmt);
  ControlFlow exec_expr(const atc::ExprStmt &stmt);
  ControlFlow exec_if(const atc::IfStmt &stmt);
  ControlFlow exec_for(const atc::ForStmt &stmt);
  ControlFlow exec_transition(const atc::TransitionStmt &stmt);
  static ControlFlow exec_terminal(const atc::TerminalStmt &stmt);

  // Helper to wrap execution with error context
  template <typename Func>
  ControlFlow execute_with_context(const atc::Stmt &stmt, Func func);

  typing::ParameterMap &variables_;
  std::shared_ptr<ExecutionContext> execution_context_;
  std::shared_ptr<FunctionRegistry> functions_;
  std::shared_ptr<TypeRegistry> types_;
  ExprEvaluator evaluator_;
};

} // namespace falcon::dsl
