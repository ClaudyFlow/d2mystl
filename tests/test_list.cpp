#include <gtest/gtest.h>

import mySTL.list;
import mySTL.iterator;
import mySTL.range;

TEST(ListTest, DefaultConstruct)
{
    mySTL::List<int> lst;
    EXPECT_EQ(lst.size(), 0u);
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.begin(), lst.end());
}

TEST(ListTest, PushBack)
{
    mySTL::List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);

    EXPECT_EQ(lst.size(), 3u);
    EXPECT_FALSE(lst.empty());

    int expected = 1;
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        EXPECT_EQ(*it, expected);
        ++expected;
    }
}

TEST(ListTest, PushFront)
{
    mySTL::List<int> lst;
    lst.push_front(1);
    lst.push_front(2);
    lst.push_front(3);

    EXPECT_EQ(lst.size(), 3u);

    mySTL::List<int>::Iterator it = lst.begin();
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 1);
}

TEST(ListTest, FrontBack)
{
    mySTL::List<int> lst;
    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);

    EXPECT_EQ(lst.front(), 10);
    EXPECT_EQ(lst.back(), 30);

    const auto& c = lst;
    EXPECT_EQ(c.front(), 10);
    EXPECT_EQ(c.back(), 30);
}

TEST(ListTest, PopBackPopFront)
{
    mySTL::List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);

    lst.pop_front();
    EXPECT_EQ(lst.size(), 2u);
    EXPECT_EQ(lst.front(), 2);

    lst.pop_back();
    EXPECT_EQ(lst.size(), 1u);
    EXPECT_EQ(lst.front(), 2);
    EXPECT_EQ(lst.back(), 2);
}

TEST(ListTest, BidirectionalIteration)
{
    mySTL::List<int> lst;
    for (int i { 0 }; i < 5; ++i) {
        lst.push_back(i);
    }

    int expected { 4 };
    for (auto it = lst.end(); it != lst.begin();) {
        --it;
        EXPECT_EQ(*it, expected);
        --expected;
    }

    int sum { 0 };
    for (const int& v : lst) {
        sum += v;
    }
    EXPECT_EQ(sum, 0 + 1 + 2 + 3 + 4);
}

TEST(ListTest, RangeConcept)
{
    mySTL::List<int> lst;
    EXPECT_TRUE(mySTL::range::Range<mySTL::List<int>>);
    EXPECT_TRUE(mySTL::range::Range<const mySTL::List<int>>);
    EXPECT_TRUE(mySTL::range::IterRange<mySTL::List<int>>);
}

TEST(ListTest, BidirectionalIteratorConcept)
{
    EXPECT_TRUE(mySTL::iterator::BidirectionalIterator<mySTL::List<int>::Iterator>);
    EXPECT_TRUE(mySTL::iterator::BidirectionalIterator<mySTL::List<int>::ConstIterator>);
}

TEST(ListTest, CopyAndMove)
{
    mySTL::List<int> original;
    original.push_back(1);
    original.push_back(2);
    original.push_back(3);

    mySTL::List<int> copy { original };
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(original.size(), 3u);

    int expected { 1 };
    for (int v : copy) {
        EXPECT_EQ(v, expected);
        ++expected;
    }

    mySTL::List<int> moved;
    moved = std::move(copy);
    EXPECT_EQ(moved.size(), 3u);
    EXPECT_EQ(copy.size(), 0u);
    EXPECT_TRUE(copy.empty());
}

TEST(ListTest, Clear)
{
    mySTL::List<int> lst;
    for (int i { 0 }; i < 10; ++i) {
        lst.push_back(i);
    }
    EXPECT_EQ(lst.size(), 10u);

    lst.clear();
    EXPECT_EQ(lst.size(), 0u);
    EXPECT_TRUE(lst.empty());

    lst.push_back(42);
    EXPECT_EQ(lst.size(), 1u);
    EXPECT_EQ(lst.front(), 42);
}

TEST(ListTest, Swap)
{
    mySTL::List<int> a;
    a.push_back(1);
    a.push_back(2);

    mySTL::List<int> b;
    b.push_back(100);

    a.swap(b);

    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a.front(), 100);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(b.back(), 2);
}

TEST(ListTest, GenericType)
{
    mySTL::List<mySTL::List<int>> nested;
    mySTL::List<int> inner;
    inner.push_back(1);
    inner.push_back(2);
    nested.push_back(inner);
    EXPECT_EQ(nested.size(), 1u);
    EXPECT_EQ(nested.front().size(), 2u);
}
