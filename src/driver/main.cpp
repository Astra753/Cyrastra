#include "cyrastra/support/version.hpp"

#include <iostream>
#include <string_view>

namespace {

void print_help(std::ostream& output) {
    output << "Cyrastra Stage 0 bootstrap compiler (development skeleton)\n"
           << "\n"
           << "Usage: cyrastra [--help] [--version]\n"
           << "\n"
           << "Options:\n"
           << "  -h, --help       Show this help text\n"
           << "  --version        Show compiler version\n"
           << "\n"
           << "Source compilation is not implemented yet.\n";
}

} // namespace

int main(int argc, char** argv) {
    if (argc == 1) {
        print_help(std::cout);
        return 0;
    }

    if (argc > 2) {
        std::cerr << "error: unexpected extra argument '" << argv[2] << "'\\n"
                  << "Run 'cyrastra --help' for usage.\\n";
        return 2;
    }

    const std::string_view argument{argv[1]};

    if (argument == "--help" || argument == "-h") {
        print_help(std::cout);
        return 0;
    }

    if (argument == "--version") {
        std::cout << "Cyrastra Stage 0 bootstrap compiler "
                  << cyrastra::support::compiler_version()
                  << " (skeleton)\n";
        return 0;
    }

    std::cerr << "error: unknown option '" << argument << "'\n"
              << "Run 'cyrastra --help' for usage.\n";
    return 2;
}
