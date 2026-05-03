#include "lab.cpp" // Замініть на назву вашого файлу з кодом
#include <gtest/gtest.h>

// Тести для цілочисельного типу
TEST(DequeTest, IntOperations) {
  Deque<int> dq;

  dq.push_back(10);
  dq.push_front(20);

  EXPECT_EQ(dq.front(), 20);
  EXPECT_EQ(dq.back(), 10);
  EXPECT_EQ(dq.getSize(), 2);

  dq.pop_front();
  EXPECT_EQ(dq.front(), 10);
  EXPECT_EQ(dq.getSize(), 1);

  dq.pop_back();
  EXPECT_TRUE(dq.isEmpty());
}

// Тести для рядків
TEST(DequeTest, StringOperations) {
  Deque<std::string> dq;

  dq.push_back("world");
  dq.push_front("hello");

  EXPECT_STREQ(dq.front().c_str(), "hello");
  EXPECT_STREQ(dq.back().c_str(), "world");

  dq.pop_back();
  EXPECT_EQ(dq.getSize(), 1);
  EXPECT_STREQ(dq.front().c_str(), "hello");
}

// Тести для типу double
TEST(DequeTest, DoubleOperations) {
  Deque<double> dq;

  dq.push_front(3.14);
  dq.push_back(2.71);

  EXPECT_DOUBLE_EQ(dq.front(), 3.14);
  EXPECT_DOUBLE_EQ(dq.back(), 2.71);
}

// Тестування виняткових ситуацій (Exceptions)
TEST(DequeExceptionTest, PopEmptyThrows) {
  Deque<int> dq;

  // Перевірка викидання винятку при спробі видалення з порожньої черги
  EXPECT_THROW(dq.pop_front(), std::runtime_error);
  EXPECT_THROW(dq.pop_back(), std::runtime_error);
}

TEST(DequeExceptionTest, AccessEmptyThrows) {
  Deque<double> dq;

  // Перевірка викидання винятку при спробі доступу до даних порожньої черги
  EXPECT_THROW(dq.front(), std::runtime_error);
  EXPECT_THROW(dq.back(), std::runtime_error);
}

// Тестування розміру та стану порожнечі
TEST(DequeStateTest, SizeAndEmptyStatus) {
  Deque<int> dq;

  EXPECT_TRUE(dq.isEmpty());
  EXPECT_EQ(dq.getSize(), 0);

  dq.push_back(1);
  dq.push_back(2);
  dq.push_back(3);

  EXPECT_FALSE(dq.isEmpty());
  EXPECT_EQ(dq.getSize(), 3);

  dq.pop_front();
  dq.pop_front();
  dq.pop_front();

  EXPECT_TRUE(dq.isEmpty());
  EXPECT_EQ(dq.getSize(), 0);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}