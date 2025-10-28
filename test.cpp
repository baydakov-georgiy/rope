#include <gtest/gtest.h>
#include <string>
#include "Rope.h"

using namespace std;

TEST(RopeTest, BasicConstruction) {
    Rope rope("Hello");
    EXPECT_EQ(rope.toString(), "Hello");
}

TEST(RopeTest, EmptyString) {
    Rope rope("");
    EXPECT_EQ(rope.toString(), "");
}

TEST(RopeTest, ShortString) {
    Rope rope("abc");
    EXPECT_EQ(rope.toString(), "abc");
}

TEST(RopeTest, LongString) {
    string text = "This is a very long text that should be split into multiple leaf nodes";
    Rope rope(text);
    EXPECT_EQ(rope.toString(), text);
}

TEST(RopeTest, CharacterIndexing) {
    Rope rope("Hello World");
    EXPECT_EQ(rope.index(0), 'H');
    EXPECT_EQ(rope.index(4), 'o');
    EXPECT_EQ(rope.index(6), 'W');
    EXPECT_EQ(rope.index(10), 'd');
}

TEST(RopeTest, IndexingLongString) {
    string text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    Rope rope(text);
    EXPECT_EQ(rope.index(0), 'A');
    EXPECT_EQ(rope.index(13), 'N');
    EXPECT_EQ(rope.index(25), 'Z');
}

TEST(RopeTest, InsertAtBeginning) {
    Rope rope("World");
    Rope newRope = rope.insert(0, "Hello ");
    EXPECT_EQ(newRope.toString(), "Hello World");
    EXPECT_EQ(rope.toString(), "World");
}

TEST(RopeTest, InsertAtEnd) {
    Rope rope("Hello");
    Rope newRope = rope.insert(5, " World");
    EXPECT_EQ(newRope.toString(), "Hello World");
}

TEST(RopeTest, InsertInMiddle) {
    Rope rope("Hello World");
    Rope newRope = rope.insert(6, "Beautiful ");
    EXPECT_EQ(newRope.toString(), "Hello Beautiful World");
}

TEST(RopeTest, InsertExample) {
    Rope rope("This is a text");
    Rope newRope = rope.insert(7, "_not");
    EXPECT_EQ(newRope.toString(), "This is_not a text");
}

TEST(RopeTest, MultipleInserts) {
    Rope rope1("Hello");
    Rope rope2 = rope1.insert(5, " World");
    Rope rope3 = rope2.insert(11, "!");
    EXPECT_EQ(rope1.toString(), "Hello");
    EXPECT_EQ(rope2.toString(), "Hello World");
    EXPECT_EQ(rope3.toString(), "Hello World!");
}

TEST(RopeTest, DeleteFromBeginning) {
    Rope rope("Hello World");
    Rope newRope = rope.deleteSubstring(0, 6);
    EXPECT_EQ(newRope.toString(), "World");
}

TEST(RopeTest, DeleteFromEnd) {
    Rope rope("Hello World");
    Rope newRope = rope.deleteSubstring(5, 6);
    EXPECT_EQ(newRope.toString(), "Hello");
}

TEST(RopeTest, DeleteFromMiddle) {
    Rope rope("Hello Beautiful World");
    Rope newRope = rope.deleteSubstring(6, 10);
    EXPECT_EQ(newRope.toString(), "Hello World");
}

TEST(RopeTest, DeleteExample) {
    Rope rope("This is_not a text");
    Rope newRope = rope.deleteSubstring(14, 3);
    EXPECT_EQ(newRope.toString(), "This is_not a t");
}

TEST(RopeTest, DeleteSingleCharacter) {
    Rope rope("Hello");
    Rope newRope = rope.deleteSubstring(2, 1);
    EXPECT_EQ(newRope.toString(), "Helo");
}

TEST(RopeTest, FullExample) {
    Rope rope1("This is a text");
    EXPECT_EQ(rope1.toString(), "This is a text");
    
    Rope rope2 = rope1.insert(7, "_not");
    EXPECT_EQ(rope2.toString(), "This is_not a text");
    
    Rope rope3 = rope2.deleteSubstring(14, 3);
    EXPECT_EQ(rope3.toString(), "This is_not a t");
}

TEST(RopeTest, Split) {
    Rope rope("Hello World");
    auto [left, right] = rope.split(6);
    EXPECT_EQ(left.toString(), "Hello ");
    EXPECT_EQ(right.toString(), "World");
}

TEST(RopeTest, SplitAtBeginning) {
    Rope rope("Hello");
    auto [left, right] = rope.split(0);
    EXPECT_EQ(left.toString(), "");
    EXPECT_EQ(right.toString(), "Hello");
}

TEST(RopeTest, SplitAtEnd) {
    Rope rope("Hello");
    auto [left, right] = rope.split(5);
    EXPECT_EQ(left.toString(), "Hello");
    EXPECT_EQ(right.toString(), "");
}

TEST(RopeTest, CopyConstructor) {
    Rope rope1("Hello");
    Rope rope2(rope1);
    EXPECT_EQ(rope1.toString(), "Hello");
    EXPECT_EQ(rope2.toString(), "Hello");
    
    Rope rope3 = rope2.insert(5, " World");
    EXPECT_EQ(rope1.toString(), "Hello");
    EXPECT_EQ(rope2.toString(), "Hello");
    EXPECT_EQ(rope3.toString(), "Hello World");
}

TEST(RopeTest, PersistenceInsert) {
    Rope rope1("ABC");
    Rope rope2 = rope1.insert(1, "XYZ");
    Rope rope3 = rope2.insert(4, "123");
    
    EXPECT_EQ(rope1.toString(), "ABC");
    EXPECT_EQ(rope2.toString(), "AXYZBC");
    EXPECT_EQ(rope3.toString(), "AXYZ123BC");
}

TEST(RopeTest, PersistenceDelete) {
    Rope rope1("ABCDEFGH");
    Rope rope2 = rope1.deleteSubstring(2, 3);
    Rope rope3 = rope2.deleteSubstring(1, 2);
    
    EXPECT_EQ(rope1.toString(), "ABCDEFGH");
    EXPECT_EQ(rope2.toString(), "ABFGH");
    EXPECT_EQ(rope3.toString(), "AGH");
}

TEST(RopeTest, InsertEdgeCases) {
    Rope rope("AB");
    
    Rope r1 = rope.insert(0, "X");
    EXPECT_EQ(r1.toString(), "XAB");
    
    Rope r2 = rope.insert(1, "Y");
    EXPECT_EQ(r2.toString(), "AYB");
    
    Rope r3 = rope.insert(2, "Z");
    EXPECT_EQ(r3.toString(), "ABZ");
}

TEST(RopeTest, DeleteEdgeCases) {
    Rope rope("ABCDE");
    
    Rope r1 = rope.deleteSubstring(0, 1);
    EXPECT_EQ(r1.toString(), "BCDE");
    
    Rope r2 = rope.deleteSubstring(4, 1);
    EXPECT_EQ(r2.toString(), "ABCD");
    
    Rope r3 = rope.deleteSubstring(0, 5);
    EXPECT_EQ(r3.toString(), "");
}

TEST(RopeTest, LongTextOperations) {
    string text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.";
    Rope rope(text);
    
    EXPECT_EQ(rope.toString(), text);
    
    Rope rope2 = rope.insert(50, " [INSERTED] ");
    EXPECT_TRUE(rope2.toString().find("[INSERTED]") != string::npos);
    
    Rope rope3 = rope2.deleteSubstring(50, 12);
    EXPECT_EQ(rope3.toString(), text);
}

TEST(RopeTest, MultipleOperations) {
    Rope r1("Hello");
    Rope r2 = r1.insert(5, " World");
    Rope r3 = r2.insert(11, "!");
    Rope r4 = r3.deleteSubstring(5, 6);
    Rope r5 = r4.insert(5, " C++");
    
    EXPECT_EQ(r1.toString(), "Hello");
    EXPECT_EQ(r2.toString(), "Hello World");
    EXPECT_EQ(r3.toString(), "Hello World!");
    EXPECT_EQ(r4.toString(), "Hello!");
    EXPECT_EQ(r5.toString(), "Hello C++!");
}

TEST(RopeTest, InsertEmptyString) {
    Rope rope("Hello");
    Rope newRope = rope.insert(2, "");
    EXPECT_EQ(newRope.toString(), "Hello");
}

TEST(RopeTest, DeleteZeroLength) {
    Rope rope("Hello");
    Rope newRope = rope.deleteSubstring(2, 0);
    EXPECT_EQ(newRope.toString(), "Hello");
}

TEST(RopeTest, SpecialCharacters) {
    Rope rope("Hello\nWorld\t!");
    EXPECT_EQ(rope.toString(), "Hello\nWorld\t!");
    EXPECT_EQ(rope.index(5), '\n');
    EXPECT_EQ(rope.index(11), '\t');
}

TEST(RopeTest, AlphanumericAndSymbols) {
    string text = "ABC123!@#xyz";
    Rope rope(text);
    EXPECT_EQ(rope.toString(), text);
    EXPECT_EQ(rope.index(3), '1');
    EXPECT_EQ(rope.index(6), '!');
    EXPECT_EQ(rope.index(9), 'x');
}

TEST(RopeTest, IndexOutOfBounds) {
    Rope rope("Hello");
    EXPECT_EQ(rope.index(100), '\0');
    EXPECT_EQ(rope.index(-1), '\0');
}

TEST(RopeTest, ChainedSplits) {
    Rope rope("ABCDEFGH");
    auto [l1, r1] = rope.split(4);
    EXPECT_EQ(l1.toString(), "ABCD");
    EXPECT_EQ(r1.toString(), "EFGH");
    
    auto [l2, r2] = l1.split(2);
    EXPECT_EQ(l2.toString(), "AB");
    EXPECT_EQ(r2.toString(), "CD");
}

TEST(RopeTest, MediumSizePerformance) {
    string text(1000, 'A');
    Rope rope(text);
    EXPECT_EQ(rope.toString().length(), 1000);
    
    Rope rope2 = rope.insert(500, "BBB");
    EXPECT_EQ(rope2.toString().length(), 1003);
    
    Rope rope3 = rope2.deleteSubstring(500, 3);
    EXPECT_EQ(rope3.toString().length(), 1000);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
