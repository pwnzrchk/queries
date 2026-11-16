#include "application.hpp"

#include <gtest/gtest.h>

#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>

namespace {

std::string run_application(std::istream& input) {
    utils::Application application;
    std::ostringstream errors;
    auto* previous_buffer = std::cerr.rdbuf(errors.rdbuf());

    application.run(input);

    std::cerr.rdbuf(previous_buffer);
    return errors.str();
}

TEST(ParserTest, AcceptsAllCommandKinds) {
    //Assign
    std::istringstream input{"k -8 q -10 10 m 1 n 5"};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsEmptyInput) {
    //Assign
    std::istringstream input{""};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsWhitespaceOnlyInput) {
    //Assign
    std::istringstream input{" \t\n "};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsTrailingWhitespace) {
    //Assign
    std::istringstream input{"k 8 \t\n "};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsExtremeIntegerKeys) {
    //Assign
    const std::string smallest = std::to_string(std::numeric_limits<int>::min());
    const std::string largest = std::to_string(std::numeric_limits<int>::max());
    std::istringstream input{"k " + smallest + " q " + smallest + " " + largest + " n " + largest};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, RejectsUnknownCommand) {
    //Assign
    std::istringstream input{"k 8 z 1"};

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_EQ(error, "incorrect argument\n");
}

TEST(ParserTest, RejectsMissingArguments) {
    //Assign
    const std::pair<const char*, const char*> cases[] = {
        {"k", "invalid argument after k\n"},
        {"k ", "invalid argument after k\n"},
        {"q", "invalid arguments after q\n"},
        {"q 2", "invalid arguments after q\n"},
        {"m", "invalid argument after m\n"},
        {"n", "invalid argument after n\n"},
        {"k 8 q 2 ", "invalid arguments after q\n"}
    };

    for (const auto& [text, expected] : cases) {
        SCOPED_TRACE(text);
        //Assign
        std::istringstream input{text};

        //Act
        const std::string error = run_application(input);

        //Assert
        EXPECT_EQ(error, expected);
    }
}

TEST(ParserTest, RejectsNonIntegerArguments) {
    //Assign
    const std::pair<const char*, const char*> cases[] = {
        {"k text", "invalid argument after k\n"},
        {"q text 2", "invalid arguments after q\n"},
        {"q 2 text", "invalid arguments after q\n"},
        {"m text", "invalid argument after m\n"},
        {"n text", "invalid argument after n\n"}
    };

    for (const auto& [text, expected] : cases) {
        SCOPED_TRACE(text);
        //Assign
        std::istringstream input{text};

        //Act
        const std::string error = run_application(input);

        //Assert
        EXPECT_EQ(error, expected);
    }
}

TEST(ParserTest, RejectsOutOfRangeIntegers) {
    //Assign
    const std::string values[] = {
        std::to_string(std::numeric_limits<int>::max()) + "0",
        std::to_string(std::numeric_limits<int>::min()) + "0"
    };

    for (const std::string& value : values) {
        SCOPED_TRACE(value);
        //Assign
        std::istringstream input{"k " + value};

        //Act
        const std::string error = run_application(input);

        //Assert
        EXPECT_EQ(error, "invalid argument after k\n");
    }
}

TEST(ParserTest, RejectsInitiallyFailedStream) {
    //Assign
    std::istringstream input{"k 8"};
    input.setstate(std::ios::failbit);

    //Act
    const std::string error = run_application(input);

    //Assert
    EXPECT_EQ(error, "invalid input stream\n");
}

} // namespace
