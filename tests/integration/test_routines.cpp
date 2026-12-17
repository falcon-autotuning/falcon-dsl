#include "dsl_test_base.hpp"
using namespace falcon::dsl;
using namespace falcon::dsl::test;
using namespace falcon::typing;

class RoutineTest : public DSLTestBase {};

TEST_F(RoutineTest, ConditionalNestGood) {
  ParameterMap params;
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/simple-routine.fal"),
      "ConditionalNest", params, true};
  params.emplace("a", static_cast<int64_t>(5));
  params.emplace("b", static_cast<int64_t>(0));
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  ASSERT_GE(outputs.size(), 1);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(0));
}

TEST_F(RoutineTest, ForLoopSum) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/simple-for.fal"),
      "ForLoopSum", params, true};
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(10));
}

TEST_F(RoutineTest, RangeForLoopSum) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/range-for.fal"),
      "ForLoopSum", params, true};
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(15));
}

TEST_F(RoutineTest, NestedForLoopSum) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(3));
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/nested-loop.fal"),
      "ForLoopSum", params, true};
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(9));
}

TEST_F(RoutineTest, ForLoopCallsRoutine) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/nested-loop-routine.fal"),
      "ForLoopSum", params, true};
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(10));
}

TEST_F(RoutineTest, NoLoopNoError) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));
  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/no-loop.fal"),
      "ForLoopSum", params, true};
  auto [success, outputs] = compile_and_run(cenv);
  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(0));
}

TEST_F(RoutineTest, BadVariableShadowing) {
  falcon::dsl::AutotunerEngine engine;
  bool loaded = engine.load_fal_file(
      "test-autotuners/routines/bad-variable-shadowing.fal");
  EXPECT_FALSE(loaded)
      << "Expected load to fail due to variable shadowing, but it succeeded";
}

TEST_F(RoutineTest, BadNestedReuse) {
  falcon::dsl::AutotunerEngine engine;
  bool loaded =
      engine.load_fal_file("test-autotuners/routines/bad-nested-reuse.fal");
  EXPECT_FALSE(loaded) << "Expected load to fail due to variable nesting "
                          "shadowing, but it succeeded";
}

TEST_F(RoutineTest, RoutineIfAssignment) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/if-assignment.fal"),
      "RoutineIfAssignment", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 10);
}

TEST_F(RoutineTest, RoutineIfCondition) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/if-condition.fal"),
      "RoutineIfCondition", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 1);
}

TEST_F(RoutineTest, RoutineElIfCondition) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/elif-condition.fal"),
      "RoutineElifCondition", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 5);
}

TEST_F(RoutineTest, StructField) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/struct-field.fal"),
      "RoutineStructField", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 14);
}

TEST_F(RoutineTest, StructAssignment) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/struct-assignment.fal"),
      "RoutineStructAssignment", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 10);
}

TEST_F(RoutineTest, RoutineCallAsMethodArgument) {
  ParameterMap params;

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/method-argument.fal"),
      "RoutineCallAsMethodArgument", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  ASSERT_EQ(outputs.size(), 1);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(5));
}

TEST_F(RoutineTest, ForLoopMethodRange) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path(
          "test-autotuners/routines/for-loop-method-range.fal"),
      "ForLoopMethodRange", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  ASSERT_EQ(outputs.size(), 1u);

  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(10));
}

TEST_F(RoutineTest, ForLoopNestedMethodRange) {
  ParameterMap params;
  params.emplace("n", static_cast<int64_t>(5));

  SingleCompileEnvironment cenv{
      std::filesystem::path(
          "test-autotuners/routines/for-loop-nested-method-range.fal"),
      "ForLoopNestedMethodRange", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  ASSERT_EQ(outputs.size(), 1u);

  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(10));
}

TEST_F(RoutineTest, TrailingCommaCallArgs) {
  ParameterMap params;
  params["a"] = static_cast<int64_t>(10);
  params["b"] = static_cast<int64_t>(5);

  SingleCompileEnvironment cenv{
      std::filesystem::path("test-autotuners/routines/trailing-comma-call.fal"),
      "TrailingCommaCall", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 15);
}

TEST_F(RoutineTest, RoutineMultipleReturnInRoutine) {
  ParameterMap params;
  params["n"] = static_cast<int64_t>(5);

  SingleCompileEnvironment cenv{
      std::filesystem::path(
          "test-autotuners/routines/multiple-return-routine.fal"),
      "RoutineMultipleReturnInRoutine", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 11);
}

TEST_F(RoutineTest, RoutineMultipleReturnInState) {
  ParameterMap params;
  params["n"] = static_cast<int64_t>(5);

  SingleCompileEnvironment cenv{
      std::filesystem::path(
          "test-autotuners/routines/multiple-return-state.fal"),
      "MultipleReturnState", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  EXPECT_EQ(std::get<int64_t>(outputs[0]), 11);
}

TEST_F(RoutineTest, MultipleReturnOrdering) {
  ParameterMap params;

  SingleCompileEnvironment cenv{
      std::filesystem::path(
          "test-autotuners/routines/multiple-return-ordering.fal"),
      "MultipleReturnOrdering", params, true};

  auto [success, outputs] = compile_and_run(cenv);

  ASSERT_TRUE(success);
  ASSERT_EQ(outputs.size(), 1u);

  // Ensures values are bound in declaration order:
  // first -> a (10)
  // second -> b (20)
  EXPECT_EQ(std::get<int64_t>(outputs[0]), static_cast<int64_t>(1020));
}

TEST_F(RoutineTest, NestedLoopInsideIf) {
  for (const auto &[n, expected] : std::vector<std::pair<int64_t, int64_t>>{
           {3, 9},
           {5, 25},
           {0, 0},
       }) {
    ParameterMap params;
    params.emplace("n", n);

    SingleCompileEnvironment cenv{
        std::filesystem::path("test-autotuners/routines/nested-loop-if.fal"),
        "NestedLoopIfTest", params, true};

    auto [success, outputs] = compile_and_run(cenv);

    ASSERT_TRUE(success) << "Failed for n=" << n;
    ASSERT_EQ(outputs.size(), 1u);

    EXPECT_EQ(std::get<int64_t>(outputs[0]), expected)
        << "Incorrect result for n=" << n;
  }
}

TEST_F(RoutineTest, NestedLoopInsideElse) {
  for (const auto &[n, expected] : std::vector<std::pair<int64_t, int64_t>>{
           {3, 9},
           {5, 25},
           {0, 100},
       }) {
    ParameterMap params;
    params.emplace("n", n);

    SingleCompileEnvironment cenv{
        std::filesystem::path("test-autotuners/routines/nested-loop-else.fal"),
        "NestedLoopElseTest", params, true};

    auto [success, outputs] = compile_and_run(cenv);

    ASSERT_TRUE(success) << "Failed for n=" << n;
    ASSERT_EQ(outputs.size(), 1u);

    EXPECT_EQ(std::get<int64_t>(outputs[0]), expected)
        << "Incorrect result for n=" << n;
  }
}

TEST_F(RoutineTest, NestedLoopInsideElif) {
  for (const auto &[n, expected] : std::vector<std::pair<int64_t, int64_t>>{
           {3, 9},
           {5, 25},
           {0, 100},
           {-1, 200},
       }) {
    ParameterMap params;
    params.emplace("n", n);

    SingleCompileEnvironment cenv{
        std::filesystem::path("test-autotuners/routines/nested-loop-elif.fal"),
        "NestedLoopElifTest", params, true};

    auto [success, outputs] = compile_and_run(cenv);

    ASSERT_TRUE(success) << "Failed for n=" << n;
    ASSERT_EQ(outputs.size(), 1u);

    EXPECT_EQ(std::get<int64_t>(outputs[0]), expected)
        << "Incorrect result for n=" << n;
  }
}
