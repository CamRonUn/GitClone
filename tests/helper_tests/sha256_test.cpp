//
// Created by Cameron Taylor on 21/11/2026.
//

#include <gtest/gtest.h>
#include "../../src/helper_lib/Sha256/sha256.h"

TEST(sha256_test, size_test) {
    std::string test = "test";
    ASSERT_TRUE(sha256::hash(test).length() == 64);
}

TEST(sha256_test, mutation_test) {
    std::string test = "test";
    std::string test2 = "test2";
    const std::string result1 = sha256::hash(test);
    const std::string result2 = sha256::hash(test2);
    ASSERT_NE(result1, result2);
}

TEST(sha256_test, same_string_test) {
    std::string test = "test";
    std::string test2 = "test";
    const std::string result1 = sha256::hash(test);
    const std::string result2 = sha256::hash(test2);
    ASSERT_EQ(result1, result2);
}

TEST(sha256_test, empty_test) {
    std::string test = "";
    ASSERT_TRUE(sha256::hash(test).length() == 64);
}



