# Test Code Guidelines

- **NEVER remove try-catch blocks from test code** - exception handling is critical
- Tests can fail and throw exceptions - that's the whole point of having tests
- One test's uncaught exception should NOT crash and prevent other tests from running
- When converting tests to use the test framework:
  - Keep all existing try-catch blocks
  - The `GUCEF_TESTFW_TESTCASE` / `GUCEF_TESTFW_TESTCASE_END` macros work alongside try-catch, not as replacements
  - Wrap the test body in try-catch INSIDE the test case macros
- Example pattern:
  ```cpp
  GUCEF_TESTFW_TESTCASE( "Test name" )
      try
      {
          // test code with ASSERT_TRUE etc.
      }
      catch( ... )
      {
          ERRORHERE;
      }
  GUCEF_TESTFW_TESTCASE_END
  ```
