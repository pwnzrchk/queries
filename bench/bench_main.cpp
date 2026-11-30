#include "application.hpp"
#include "structures/avl_tree.hpp"
#include "structures/btree.hpp"
#include "structures/setwrap.hpp"
#include "structures/vector.hpp"

#include <charconv>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>

namespace {

using CommandSpan = std::span<const utils::Commands>;
using Measure = void (*)(CommandSpan, CommandSpan, bool);

template <typename Structure>
void measure(CommandSpan setup, CommandSpan operations, bool print_answers) {
    using Clock = std::chrono::steady_clock;
    utils::Application<Structure> app;

    const auto start = Clock::now();
    app.execute(setup);
    const auto setup_end = Clock::now();
    app.execute(operations);
    const auto end = Clock::now();

    const auto setup_ns =
        std::chrono::duration_cast<std::chrono::nanoseconds>(setup_end - start)
            .count();
    const auto ops_ns =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - setup_end)
            .count();
    std::cout << setup_ns << ',' << ops_ns << '\n';
    if (print_answers) app.print_answers();
}

Measure select_measurement(std::string_view name) {
    if (name == "vector") return measure<query::Vector>;
    if (name == "set") return measure<query::SetWrapper>;
    if (name == "avl") return measure<query::AVLtree>;
    if (name == "btree") return measure<query::BTree<>>;
    return nullptr;
}

struct Options {
    Measure measure;
    std::size_t setup_count;
    bool print_answers;
};

std::optional<Options> parse_options(int argc, char *argv[]) {
    constexpr std::string_view impl_prefix = "--impl=";
    constexpr std::string_view setup_prefix = "--setup-count=";
    Measure selected = nullptr;
    std::optional<std::size_t> setup_count;
    bool print_answers = false;

    for (int i = 1; i < argc; ++i) {
        const std::string_view argument = argv[i];
        if (!selected && argument.starts_with(impl_prefix)) {
            selected = select_measurement(argument.substr(impl_prefix.size()));
            if (!selected) return std::nullopt;
        } else if (!setup_count && argument.starts_with(setup_prefix)) {
            const auto value = argument.substr(setup_prefix.size());
            const auto end = value.data() + value.size();
            std::size_t count{};
            const auto [next, error] =
                std::from_chars(value.data(), end, count);
            if (error != std::errc{} || next != end) return std::nullopt;
            setup_count = count;
        } else if (!print_answers && argument == "--print-answers") {
            print_answers = true;
        } else {
            return std::nullopt;
        }
    }

    if (!selected || !setup_count) return std::nullopt;
    return Options{selected, *setup_count, print_answers};
}

} // namespace

int main(int argc, char *argv[]) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto options = parse_options(argc, argv);
    if (!options) {
        std::cerr << "Usage: tree_bench --impl=vector|set|avl|btree "
                     "--setup-count=N [--print-answers]\n";
        return 1;
    }

    std::string error;
    const auto parsed_commands = utils::detail::parse(std::cin, &error);
    if (!parsed_commands) {
        std::cerr << error;
        return 1;
    }

    const CommandSpan commands = *parsed_commands;
    if (options->setup_count > commands.size()) {
        std::cerr << "Setup count exceeds the number of commands.\n";
        return 1;
    }

    options->measure(commands.first(options->setup_count),
                     commands.subspan(options->setup_count),
                     options->print_answers);
}
