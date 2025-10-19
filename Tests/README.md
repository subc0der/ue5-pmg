# Tests Directory

This directory contains unit tests and integration tests for the UE5-PMG plugin.

## Test Structure

```
Tests/
├── Source/
│   └── UE5PMGTests.cpp - Main test implementations
└── README.md - This file
```

## Running Tests

### C++ Tests (UE5)

Tests are integrated with Unreal Engine's automation system:

1. Open your project in UE5
2. Go to Window > Developer Tools > Session Frontend
3. Navigate to the Automation tab
4. Find "PMG" tests in the test list
5. Select and run desired tests

### Command Line Testing

```bash
# Run all tests
UnrealEditor-Cmd.exe YourProject.uproject -ExecCmds="Automation RunTests PMG" -unattended

# Run specific test
UnrealEditor-Cmd.exe YourProject.uproject -ExecCmds="Automation RunTest PMG.Generation.Basic" -unattended
```

## Test Coverage

### Core Module Tests
- Music generation with valid prompts
- Music generation with invalid parameters
- Audio processor functions
- Adaptive music transitions

### ML Module Tests
- ONNX model loading
- Text tokenization
- Inference engine initialization
- Model inference

### Runtime Module Tests
- Blueprint library functions
- Adaptive music component
- Sound wave creation and playback

## Adding New Tests

To add a new test:

1. Add test function to `Source/UE5PMGTests.cpp`
2. Use UE's `IMPLEMENT_SIMPLE_AUTOMATION_TEST` macro
3. Follow AAA pattern (Arrange, Act, Assert)
4. Include appropriate test categories

Example:
```cpp
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGYourTest, "PMG.Category.TestName",
    EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGYourTest::RunTest(const FString& Parameters)
{
    // Arrange
    // Set up test conditions

    // Act
    // Execute the code being tested

    // Assert
    TestTrue("Description", Condition);

    return true;
}
```

## Continuous Integration

Tests are automatically run on:
- Pull requests
- Commits to main branch
- Tagged releases

See `.github/workflows/ci.yml` for CI configuration.
