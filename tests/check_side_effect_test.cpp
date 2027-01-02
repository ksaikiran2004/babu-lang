#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#define main babu_interpreter_main
#include "../src/main.cpp"
#undef main

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

int runCheck(const std::string& source, const std::string& input,
             std::string& output, std::string& remainingInput) {
    const std::string path = "check_side_effect_test.babu";
    {
        std::ofstream file(path, std::ios::binary);
        file << source;
    }
    std::ostringstream capturedOutput;
    std::istringstream capturedInput(input);
    std::streambuf* oldOutput = std::cout.rdbuf(capturedOutput.rdbuf());
    std::streambuf* oldInput = std::cin.rdbuf(capturedInput.rdbuf());
    char* argv[] = {
        const_cast<char*>("babu"),
        const_cast<char*>("check"),
        const_cast<char*>(path.c_str())
    };
    int exitCode = babu_interpreter_main(3, argv);
    std::getline(std::cin, remainingInput);
    std::cout.rdbuf(oldOutput);
    std::cin.rdbuf(oldInput);
    output = capturedOutput.str();
    return exitCode;
}

} // namespace

int main() {
    std::string output;
    std::string remainingInput;

    sdlWindowCreateCount = 0;
    sdlPumpEventsCount = 0;
    sdlPollEventsCount = 0;
    int exitCode = runCheck(
        "game_open(800,600,\"check\"); key_down(\"W\"); "
        "game_next_frame(); clear(\"#ffffff\"); "
        "draw_rect(1,2,3,4,\"#ffffff\"); "
        "draw_text(1,2,\"ok\",16,\"#ffffff\"); present();",
        "", output, remainingInput);
    expect(exitCode == 0, "native check should succeed");
    expect(output.empty(), "native check should not print output");
    expect(sdlWindowCreateCount == 0,
           "check should not create an SDL window");
    expect(sdlPumpEventsCount == 0,
           "check should not pump game input");
    expect(sdlPollEventsCount == 0,
           "check should not poll SDL events");

    exitCode = runCheck("chupi(\"CHECK_SENTINEL\");", "",
                        output, remainingInput);
    expect(exitCode == 0, "output check should succeed");
    expect(output.empty(), "check should not execute program output");

    exitCode = runCheck("padam s=read_line(); chupi(s);",
                        "INTERACTIVE_SENTINEL\n", output, remainingInput);
    expect(exitCode == 0, "input check should succeed");
    expect(output.empty(), "input check should not print output");
    expect(remainingInput == "INTERACTIVE_SENTINEL",
           "check should not read interactive input");

    std::remove("check_side_effect_test.babu");
    std::cout << "All check side-effect tests passed.\n";
    return 0;
}
