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

/*
 * Guess tests
 */
TEST(WerdTest, smoke_test) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

TEST(WerdTest, empty_secret_guess) {
  Werd game("");
  ASSERT_EQ( true, game.guess("") );
}

TEST(WerdTest, nonempty_secret_empty_guess){
  Werd game("Buffardi");
  ASSERT_EQ( false, game.guess("") );
}

TEST(WerdTest, special_characters_correct){
  Werd game("Buff@rdi");
  ASSERT_EQ( true, game.guess("Buff@rdi") );
}

TEST(WerdTest, special_characters_incorrect){
  Werd game("Buff@rdi");
  ASSERT_EQ( false, game.guess("Buffardi") );
}

TEST(WerdTest, numeric_secret_correct){
  Werd game("43110");
  ASSERT_EQ( true, game.guess("43110") );
}

TEST(WerdTest, numeric_secret_incorrect){
  Werd game("43110");
  ASSERT_EQ( false, game.guess("12345") );
}

TEST(WerdTest, multiple_guesses_then_correct){
  Werd game("Buffardi");
  for(int i = 0; i < 10; i++){ game.guess("wrong"); }
  ASSERT_EQ( true, game.guess("Buffardi") );
}


/*
 * Distance tests
 */
TEST(WerdTest, different_lengths_distance) {
  Werd game("Secret");
  ASSERT_EQ(6, game.distance("Software") );
}

TEST(WerdTest, correct_guess_distance) {
  Werd game("Prismatic");
  ASSERT_EQ(0, game.distance("Prismatic") );
}

TEST(WerdTest, one_off_distance) {
  Werd game("Prismatic");
  ASSERT_EQ(1, game.distance("Prismatiy") );
}

TEST(WerdTest, empty_string_distance) {
  Werd game("Prismatic");
  ASSERT_EQ(9, game.distance("") );
}

/*
 * Guesses tests
 * m_guesses never initialized to 0 all will fail
 */
TEST(WerdTest, no_guesses) {
  Werd game("Prismatic");
  ASSERT_EQ(0, game.guesses() );
}

TEST(WerdTest, one_guess) {
  Werd game("Prismatic");
  game.guess("Prismatic");
  ASSERT_EQ(1, game.guesses() );
}

TEST(WerdTest, two_guesses) {
  Werd game("Prismatic");
  game.guess("Prismatiy");
  game.guess("Prismatid");
  ASSERT_EQ(2, game.guesses() );
}

TEST(WerdTest, nine_guesses) {
  Werd game("Prismatic");
  for(int i = 0; i < 9; i++){ game.guess("Prismatiy"); }
  ASSERT_EQ(9, game.guesses() );
}
