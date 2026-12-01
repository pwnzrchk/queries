#include "application.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <variant>

namespace {

TEST(ParserTest, AcceptsAllCommandKinds) {
    //Assign
    std::istringstream input{"k -8 q -10 10 m 1 n 5"};
    std::string error;

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    ASSERT_TRUE(commands.has_value()) << error;
    ASSERT_EQ(commands->size(), 4u);
    EXPECT_TRUE(error.empty());

    const auto* insert = std::get_if<utils::Insert>(&(*commands)[0]);
    ASSERT_NE(insert, nullptr);
    EXPECT_EQ(insert->key, -8);

    const auto* query = std::get_if<utils::Query>(&(*commands)[1]);
    ASSERT_NE(query, nullptr);
    EXPECT_EQ(query->left, -10);
    EXPECT_EQ(query->right, 10);

    const auto* min_i = std::get_if<utils::MinI>(&(*commands)[2]);
    ASSERT_NE(min_i, nullptr);
    EXPECT_EQ(min_i->ind, 1);

    const auto* number_less = std::get_if<utils::NumberLess>(&(*commands)[3]);
    ASSERT_NE(number_less, nullptr);
    EXPECT_EQ(number_less->elem, 5);
}

TEST(ParserTest, AcceptsEmptyInput) {
    //Assign
    std::istringstream input{""};
    std::string error = "previous error";

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    ASSERT_TRUE(commands.has_value()) << error;
    EXPECT_TRUE(commands->empty());
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsWhitespaceOnlyInput) {
    //Assign
    std::istringstream input{" \t\n "};
    std::string error;

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    ASSERT_TRUE(commands.has_value()) << error;
    EXPECT_TRUE(commands->empty());
    EXPECT_TRUE(error.empty());
}

TEST(ParserTest, AcceptsTrailingWhitespace) {
    //Assign
    std::istringstream input{"k 8 \t\n "};
    std::string error;

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    ASSERT_TRUE(commands.has_value()) << error;
    ASSERT_EQ(commands->size(), 1u);
    EXPECT_TRUE(error.empty());

    const auto* insert = std::get_if<utils::Insert>(&commands->front());
    ASSERT_NE(insert, nullptr);
    EXPECT_EQ(insert->key, 8);
}

TEST(ParserTest, AcceptsExtremeIntegerKeys) {
    //Assign
    const int smallest = std::numeric_limits<int>::min();
    const int largest = std::numeric_limits<int>::max();
    const std::string left = std::to_string(smallest);
    const std::string right = std::to_string(largest);
    std::istringstream input{"k " + left + " q " + left + " " + right + " n " + right};
    std::string error;

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    ASSERT_TRUE(commands.has_value()) << error;
    ASSERT_EQ(commands->size(), 3u);
    EXPECT_TRUE(error.empty());

    const auto* insert = std::get_if<utils::Insert>(&(*commands)[0]);
    ASSERT_NE(insert, nullptr);
    EXPECT_EQ(insert->key, smallest);

    const auto* query = std::get_if<utils::Query>(&(*commands)[1]);
    ASSERT_NE(query, nullptr);
    EXPECT_EQ(query->left, smallest);
    EXPECT_EQ(query->right, largest);

    const auto* number_less = std::get_if<utils::NumberLess>(&(*commands)[2]);
    ASSERT_NE(number_less, nullptr);
    EXPECT_EQ(number_less->elem, largest);
}

TEST(ParserTest, RejectsUnknownCommand) {
    //Assign
    std::istringstream input{"k 8 z 1"};
    std::string error;

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    EXPECT_FALSE(commands.has_value());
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
        std::string error;

        //Act
        const auto commands = utils::detail::parse(input, &error);

        //Assert
        EXPECT_FALSE(commands.has_value());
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
        std::string error;

        //Act
        const auto commands = utils::detail::parse(input, &error);

        //Assert
        EXPECT_FALSE(commands.has_value());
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
        std::string error;

        //Act
        const auto commands = utils::detail::parse(input, &error);

        //Assert
        EXPECT_FALSE(commands.has_value());
        EXPECT_EQ(error, "invalid argument after k\n");
    }
}

TEST(ParserTest, RejectsInitiallyFailedStream) {
    //Assign
    std::istringstream input{"k 8"};
    input.setstate(std::ios::failbit);
    std::string error = "previous error";

    //Act
    const auto commands = utils::detail::parse(input, &error);

    //Assert
    EXPECT_FALSE(commands.has_value());
    EXPECT_EQ(error, "invalid input stream\n");
}

} // namespace
