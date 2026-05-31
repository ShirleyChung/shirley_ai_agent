#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct AgentState {
    std::string agent_name = "agent";
    std::vector<std::string> prompt_history;
};

struct ParsedCommand {
    std::string name;
    std::string args;
};

enum class CommandOutcome {
    kNotCommand,
    kContinue,
    kExit
};

std::string trim(const std::string& input) {
    const auto first = std::find_if_not(input.begin(), input.end(), [](unsigned char c) {
        return std::isspace(c) != 0;
    });
    const auto last = std::find_if_not(input.rbegin(), input.rend(), [](unsigned char c) {
        return std::isspace(c) != 0;
    }).base();

    if (first >= last) {
        return "";
    }
    return std::string(first, last);
}

std::string to_lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

std::string join_args(const int start, const int argc, char* argv[]) {
    std::ostringstream joined;
    for (int i = start; i < argc; ++i) {
        if (i > start) {
            joined << ' ';
        }
        joined << argv[i];
    }
    return joined.str();
}

ParsedCommand parse_command(const std::string& input) {
    const auto first_space = input.find(' ');
    if (first_space == std::string::npos) {
        return ParsedCommand{to_lower(input), ""};
    }
    const std::string name = to_lower(trim(input.substr(0, first_space)));
    const std::string args = trim(input.substr(first_space + 1));
    return ParsedCommand{name, args};
}

std::string current_local_time() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm local_tm{};
#if defined(_WIN32)
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif

    std::ostringstream out;
    out << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

void print_help() {
    std::cout
        << "Available commands:\n"
        << "  help          - Show command list\n"
        << "  status        - Show agent status\n"
        << "  time          - Show local time\n"
        << "  history       - Show prompt history\n"
        << "  reset         - Clear prompt history\n"
        << "  name          - Show current agent name\n"
        << "  name <value>  - Set current agent name\n"
        << "  exit          - Quit program\n"
        << "Any other input is treated as a prompt.\n";
}

void print_cli_usage(const char* program_name) {
    std::cout
        << "Usage:\n"
        << "  " << program_name << "                 # interactive mode\n"
        << "  " << program_name << " --prompt <text> # single prompt mode\n"
        << "  " << program_name << " --help\n";
}

void respond_to_prompt(AgentState& state, const std::string& prompt) {
    state.prompt_history.push_back(prompt);
    std::cout << "[" << state.agent_name << "] I heard: " << prompt << '\n';
}

CommandOutcome handle_command(AgentState& state, const std::string& input) {
    const ParsedCommand cmd = parse_command(input);
    if (cmd.name == "help") {
        print_help();
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "status") {
        std::cout
            << "Agent status: ready (local deterministic mode).\n"
            << "Agent name: " << state.agent_name << '\n'
            << "Prompt history size: " << state.prompt_history.size() << '\n';
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "time") {
        std::cout << "Local time: " << current_local_time() << '\n';
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "history") {
        if (state.prompt_history.empty()) {
            std::cout << "(history is empty)\n";
            return CommandOutcome::kContinue;
        }
        for (std::size_t i = 0; i < state.prompt_history.size(); ++i) {
            std::cout << (i + 1) << ". " << state.prompt_history[i] << '\n';
        }
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "reset") {
        state.prompt_history.clear();
        std::cout << "Prompt history cleared.\n";
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "name") {
        if (cmd.args.empty()) {
            std::cout << "Current agent name: " << state.agent_name << '\n';
        } else {
            state.agent_name = cmd.args;
            std::cout << "Agent name updated: " << state.agent_name << '\n';
        }
        return CommandOutcome::kContinue;
    }
    if (cmd.name == "exit") {
        std::cout << "Goodbye.\n";
        return CommandOutcome::kExit;
    }

    return CommandOutcome::kNotCommand;
}

}  // namespace

int main(int argc, char* argv[]) {
    AgentState state;

    if (argc > 1) {
        const std::string arg1 = argv[1];
        if (arg1 == "--help") {
            print_cli_usage(argv[0]);
            return 0;
        }
        if (arg1 == "--prompt") {
            if (argc < 3) {
                std::cerr << "Missing prompt text after --prompt.\n";
                return 1;
            }
            respond_to_prompt(state, join_args(2, argc, argv));
            return 0;
        }
        std::cerr << "Unknown option: " << arg1 << '\n';
        print_cli_usage(argv[0]);
        return 1;
    }

    std::cout << "shirley_ai_agent started. Type 'help' for commands.\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            std::cout << "\nGoodbye.\n";
            break;
        }

        const std::string input = trim(line);
        if (input.empty()) {
            continue;
        }

        const CommandOutcome outcome = handle_command(state, input);
        if (outcome == CommandOutcome::kContinue) {
            continue;
        }
        if (outcome == CommandOutcome::kExit) {
            break;
        }

        respond_to_prompt(state, input);
    }

    return 0;
}
