/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// FUNCTION #1

TEST(WerdTest, identical_strings)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abcde");

    ASSERT_EQ(0, actual);
}

TEST(WerdTest, different_letter)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abcdq");

    ASSERT_EQ(1, actual);
}

TEST(WerdTest, length_increase_by_one)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abcdef");

    ASSERT_EQ(1, actual);
}

TEST(WerdTest, length_decrease_by_one)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abcd");

    ASSERT_EQ(1, actual);
}

TEST(WerdTest, max_length)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abcdefghijkl");

    ASSERT_EQ(5, actual);
}

TEST(WerdTest, secret_truncated_to_32)
{
    Werd object("abcdefghijklmnopqrstuvwxyz1234567");

    unsigned int actual = object.distance("abcdefghijklmnopqrstuvwxyz123456");

    ASSERT_EQ(0, actual);
}

// FUNCTION #2

TEST(WerdTest, guess_matches_secret)
{
    Werd object("Secret");

    ASSERT_TRUE(object.guess("Secret"));
}

TEST(WerdTest, character_differs_by_one)
{
    Werd object("Secret");

    ASSERT_FALSE(object.guess("Sxcret"));
}

TEST(WerdTest, brute_force_locks_secret)
{
    Werd object("Secret");

    ASSERT_FALSE(object.guess("Secretxxx"));
    ASSERT_FALSE(object.guess("Secret"));
}


// Empty string
TEST(WerdTest, empty_guess)
{
    Werd object("abcde");

    unsigned int actual = object.distance("");

    ASSERT_EQ(5, actual);
}

// Multiple different characters
TEST(WerdTest, multiple_different_characters)
{
    Werd object("abcde");

    unsigned int actual = object.distance("abxyz");

    ASSERT_EQ(3, actual);
}

// Constructor: exactly at the limit
TEST(WerdTest, secret_exactly_32_characters)
{
    Werd object("abcdefghijklmnopqrstuvwxyz123456");

    unsigned int actual = object.distance("abcdefghijklmnopqrstuvwxyz123456");

    ASSERT_EQ(0, actual);
}

// Boundary: distance of exactly 2
TEST(WerdTest, distance_two_does_not_lock)
{
    Werd object("Secret");

    ASSERT_FALSE(object.guess("Sxxret"));
    ASSERT_TRUE(object.guess("Secret"));
}

// Three consecutive incorrect guesses
TEST(WerdTest, three_wrong_guesses_lock_secret)
{
    Werd object("Secret");

    ASSERT_FALSE(object.guess("Sxcret"));
    ASSERT_FALSE(object.guess("Sxcret"));
    ASSERT_FALSE(object.guess("Sxcret"));

    ASSERT_FALSE(object.guess("Secret"));
}

// Successful match resets remaining attempts
TEST(WerdTest, successful_match_resets_attempts)
{
    Werd object("Secret");

    ASSERT_FALSE(object.guess("Sxcret"));
    ASSERT_FALSE(object.guess("Sxcret"));

    ASSERT_TRUE(object.guess("Secret"));

    ASSERT_FALSE(object.guess("Sxcret"));
    ASSERT_FALSE(object.guess("Sxcret"));

    ASSERT_TRUE(object.guess("Secret"));
}
