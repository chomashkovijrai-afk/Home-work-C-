#include "SparseVector.h"
#include <gtest/gtest.h>

TEST(SparseVector, Constructor) {
    Sparse_vector v(10);
    EXPECT_EQ(v.get_size(), 10);

    for (int i = 0; i < 10; i++) {
        EXPECT_EQ(v.get_elem(i), 0);
    }
}

TEST(SparseVector, BasicOperations) {
    Sparse_vector v(5);

    v.add_elem(1, 10);
    v.add_elem(3, 20);
    v.add_elem(4, 30);

    EXPECT_EQ(v.get_elem(0), 0);
    EXPECT_EQ(v.get_elem(1), 10);
    EXPECT_EQ(v.get_elem(2), 0);
    EXPECT_EQ(v.get_elem(3), 20);
    EXPECT_EQ(v.get_elem(4), 30);

    v.add_elem(1, 15);
    EXPECT_EQ(v.get_elem(1), 15);

    v.add_elem(3, 0);
    EXPECT_EQ(v.get_elem(3), 0);
}

TEST(SparseVector, EdgeCases) {
    Sparse_vector v(3);

    EXPECT_EQ(v.get_elem(-1), 0);
    EXPECT_EQ(v.get_elem(5), 0);

    v.add_elem(-1, 10);
    v.add_elem(5, 20);
    EXPECT_EQ(v.get_elem(-1), 0);
    EXPECT_EQ(v.get_elem(5), 0);

    v.add_elem(1, 0);
    EXPECT_EQ(v.get_elem(1), 0);
}

TEST(SparseVector, CopyConstructorDeepCopy) {
    Sparse_vector original(5);
    original.add_elem(1, 10);
    original.add_elem(3, 20);
    original.add_elem(4, 30);

    Sparse_vector copy(original);

    EXPECT_EQ(copy.get_size(), 5);
    EXPECT_EQ(copy.get_elem(1), 10);
    EXPECT_EQ(copy.get_elem(3), 20);
    EXPECT_EQ(copy.get_elem(4), 30);

    original.add_elem(1, 999);
    EXPECT_EQ(copy.get_elem(1), 10);

    copy.add_elem(3, 888);
    EXPECT_EQ(original.get_elem(3), 20);
}

TEST(SparseVector, AssignmentOperatorDeepCopyAndSelfAssign) {
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);

    v2 = v1;

    EXPECT_EQ(v2.get_size(), 5);
    EXPECT_EQ(v2.get_elem(1), 10);
    EXPECT_EQ(v2.get_elem(3), 20);

    v1.add_elem(1, 999);
    EXPECT_EQ(v2.get_elem(1), 10);

    v2 = v2; // self-assign
    EXPECT_EQ(v2.get_elem(1), 10);
}

TEST(SparseVector, AdditionAndPlusEquals) {
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    v2.add_elem(1, 5);
    v2.add_elem(2, 15);
    v2.add_elem(4, 25);

    Sparse_vector result1 = v1 + v2;
    EXPECT_EQ(result1.get_elem(0), 0);
    EXPECT_EQ(result1.get_elem(1), 15);
    EXPECT_EQ(result1.get_elem(2), 15);
    EXPECT_EQ(result1.get_elem(3), 20);
    EXPECT_EQ(result1.get_elem(4), 25);

    Sparse_vector result2 = v1;
    result2 += v2;
    EXPECT_EQ(result2.get_elem(1), 15);
    EXPECT_EQ(result2.get_elem(2), 15);

    Sparse_vector small(3);
    small.add_elem(1, 5);
    result2 = v1;
    result2 += small;
    EXPECT_EQ(result2.get_elem(1), 10); // как у тебя было в assert
}

TEST(SparseVector, SubtractionAndMinusEquals) {
    Sparse_vector v1(5), v2(5);
    v1.add_elem(1, 10);
    v1.add_elem(3, 20);
    v2.add_elem(1, 5);
    v2.add_elem(2, 15);

    Sparse_vector result1 = v1 - v2;
    EXPECT_EQ(result1.get_elem(0), 0);
    EXPECT_EQ(result1.get_elem(1), 5);
    EXPECT_EQ(result1.get_elem(2), -15);
    EXPECT_EQ(result1.get_elem(3), 20);

    Sparse_vector result2 = v1;
    result2 -= v2;
    EXPECT_EQ(result2.get_elem(1), 5);
    EXPECT_EQ(result2.get_elem(2), -15);
}

TEST(SparseVector, ComparisonOperators) {
    Sparse_vector v1(5), v2(5), v3(5), v4(4);

    v1.add_elem(1, 10);
    v1.add_elem(3, 20);

    v2.add_elem(1, 10);
    v2.add_elem(3, 20);

    v3.add_elem(1, 10);
    v3.add_elem(3, 25);

    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);

    EXPECT_TRUE(v1 != v3);
    EXPECT_FALSE(v1 != v2);

    EXPECT_TRUE(v1 != v4);
}

TEST(SparseVector, ComplexScenarios) {
    Sparse_vector v1(5), v2(5), v3(5);
    v1.add_elem(1, 10);
    v2.add_elem(1, 5);
    v3.add_elem(2, 15);

    Sparse_vector result = v1 + v2 - v3;
    EXPECT_EQ(result.get_elem(1), 15);
    EXPECT_EQ(result.get_elem(2), -15);

    Sparse_vector v(5);
    v.add_elem(2, 5);
    v.add_elem(2, 10);
    v.add_elem(2, 15);
    EXPECT_EQ(v.get_elem(2), 15);

    v.add_elem(2, 0);
    EXPECT_EQ(v.get_elem(2), 0);
}

TEST(SparseVector, MemoryManagementSmoke) {
    {
        Sparse_vector v1(5);
        v1.add_elem(1, 10);
        v1.add_elem(2, 20);
        v1.add_elem(3, 30);

        Sparse_vector v2 = v1;
        Sparse_vector v3(v1);

        Sparse_vector v4(5);
        v4 = v1;
    }
    SUCCEED();
}

