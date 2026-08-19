// Uncomment the next line to use precompiled headers
#include "pch.h"
// uncomment the next line if you do not use precompiled headers
//#include "gtest/gtest.h"
//
// the global test environment setup and tear down
// you should not need to change anything here
class Environment : public ::testing::Environment
{
public:
    ~Environment() override {}

    // Override this to define how to set up the environment.
    void SetUp() override
    {
        //  initialize random seed
        srand(time(nullptr));
    }

    // Override this to define how to tear down the environment.
    void TearDown() override {}
};

// create our test class to house shared data between tests
// you should not need to change anything here
class CollectionTest : public ::testing::Test
{
protected:
    // create a smart point to hold our collection
    std::unique_ptr<std::vector<int>> collection;

    void SetUp() override
    { // create a new collection to be used in the test
        collection.reset(new std::vector<int>);
    }

    void TearDown() override
    { //  erase all elements in the collection, if any remain
        collection->clear();
        // free the pointer
        collection.reset(nullptr);
    }

    // helper function to add random values from 0 to 99 count times to the collection
    void add_entries(int count)
    {
        assert(count > 0);
        for (auto i = 0; i < count; ++i)
            collection->push_back(rand() % 100);
    }
};

// When should you use the EXPECT_xxx or ASSERT_xxx macros?
// Use ASSERT when failure should terminate processing, such as the reason for the test case.
// Use EXPECT when failure should notify, but processing should continue

// Test that a collection is empty when created.
// Prior to calling this (and all other TEST_F defined methods),
//  CollectionTest::StartUp is called.
// Following this method (and all other TEST_F defined methods),
//  CollectionTest::TearDown is called
TEST_F(CollectionTest, CollectionSmartPointerIsNotNull)
{
    // is the collection created
    ASSERT_TRUE(collection);

    // if empty, the size must be 0
    ASSERT_NE(collection.get(), nullptr);
}

// Test that a collection is empty when created.
TEST_F(CollectionTest, IsEmptyOnCreate)
{
    // is the collection empty?
    ASSERT_TRUE(collection->empty());

    // if empty, the size must be 0
    ASSERT_EQ(collection->size(), 0);
}

/* Comment this test out to prevent the test from running
 * Uncomment this test to see a failure in the test explorer */

 /*------------------------------------------------commented out at the start
TEST_F(CollectionTest, AlwaysFail)
{
    FAIL();
}
*/

// Test to verify single value can be added to an empty collection
TEST_F(CollectionTest, CanAddToEmptyVector)
{
    // Verify the collection begins empty with a size of 0.
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    add_entries(1);

    // Verify the collection now contains 1 value.
    EXPECT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 1);
}

// Test to verify five values can be added to an empty collection.
TEST_F(CollectionTest, CanAddFiveValuesToVector)
{
    // Verify the collection begins empty.
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    add_entries(5);

    // Verify the collection now contains exactly 5 values.
    EXPECT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 5);
}

// Test to verify that max size is greater than or equal to size for 0, 1, 5, 10 entries
TEST_F(CollectionTest, MaxSizeIsGreaterThanOrEqualToSize)
{
    // Verify the condition with 0 entries.
    EXPECT_GE(collection->max_size(), collection->size());

    // Verify the condition with 1 entry.
    add_entries(1);
    EXPECT_EQ(collection->size(), 1);
    EXPECT_GE(collection->max_size(), collection->size());

    // Add four more entries to verify 5 entries.
    add_entries(4);
    EXPECT_EQ(collection->size(), 5);
    EXPECT_GE(collection->max_size(), collection->size());

    // Add five more entries to verify 10 entries.
    add_entries(5);
    EXPECT_EQ(collection->size(), 10);
    EXPECT_GE(collection->max_size(), collection->size());
}

// Test to verify that capacity is greater than or equal to size for 0, 1, 5, 10 entries
TEST_F(CollectionTest, CapacityIsGreaterThanOrEqualToSize)
{
    // Verify the condition with 0 entries.
    EXPECT_GE(collection->capacity(), collection->size());

    // Verify the condition with 1 entry.
    add_entries(1);
    EXPECT_EQ(collection->size(), 1);
    EXPECT_GE(collection->capacity(), collection->size());

    // Add four more entries to verify 5 entries
    add_entries(4);
    EXPECT_EQ(collection->size(), 5);
    EXPECT_GE(collection->capacity(), collection->size());

    // Add five more entries to verify 10 entries.
    add_entries(5);
    EXPECT_EQ(collection->size(), 10);
    EXPECT_GE(collection->capacity(), collection->size());
}

// Test to verify resizing increases the collection
TEST_F(CollectionTest, ResizingIncreasesCollectionSize)
{
    // Create a collection containing 5 entries.
    add_entries(5);
    ASSERT_EQ(collection->size(), 5);

    // Increase the collection's size to 10 entries.
    collection->resize(10);

    // Verify that resizing increased the size.
    EXPECT_EQ(collection->size(), 10);
    EXPECT_FALSE(collection->empty());
}

// Test to verify resizing decreases the collection
TEST_F(CollectionTest, ResizingDecreasesCollectionSize)
{
    // Create a collection containing ten entries.
    add_entries(10);
    ASSERT_EQ(collection->size(), 10);

    // Decrease the collection's size to 5 entries.
    collection->resize(5);

    // Verify that resizing decreased the size.
    EXPECT_EQ(collection->size(), 5);
    EXPECT_FALSE(collection->empty());
}

// Test to verify resizing decreases the collection to zero
TEST_F(CollectionTest, ResizingToZeroEmptiesCollection)
{
    // Create a collection containing ten entries.
    add_entries(10);
    ASSERT_EQ(collection->size(), 10);
    ASSERT_FALSE(collection->empty());

    // Resize the collection to zero.
    collection->resize(0);

    // Verify that no entries remain.
    EXPECT_EQ(collection->size(), 0);
    EXPECT_TRUE(collection->empty());
}

// Test to verify clear erases the collection
TEST_F(CollectionTest, ClearErasesCollection)
{
    // Create a collection containing 10 entries.
    add_entries(10);
    ASSERT_EQ(collection->size(), 10);
    ASSERT_FALSE(collection->empty());

    // Remove all entries from the collection.
    collection->clear();

    // Verify that the collection is empty.
    EXPECT_EQ(collection->size(), 0);
    EXPECT_TRUE(collection->empty());
}

// Test to verify erase(begin,end) erases the collection
TEST_F(CollectionTest, EraseRangeErasesCollection)
{
    // Create a collection containing 10 entries.
    add_entries(10);
    ASSERT_EQ(collection->size(), 10);
    ASSERT_FALSE(collection->empty());

    // Erase the entire range of entries.
    collection->erase(collection->begin(), collection->end());

    // Verify that the collection is empty.
    EXPECT_EQ(collection->size(), 0);
    EXPECT_TRUE(collection->empty());
}

// Test to verify reserve increases the capacity but not the size of the collection
TEST_F(CollectionTest, ReserveIncreasesCapacityWithoutChangingSize)
{
    // Create a collection containing 5 entries.
    add_entries(5);
    ASSERT_EQ(collection->size(), 5);

    const auto originalSize = collection->size();
    const auto originalCapacity = collection->capacity();
    const auto requestedCapacity = originalCapacity + 10;

    // Reserve additional storage without adding elements.
    collection->reserve(requestedCapacity);

    // Verify that capacity increased but size remained unchanged.
    EXPECT_GT(collection->capacity(), originalCapacity);
    EXPECT_GE(collection->capacity(), requestedCapacity);
    EXPECT_EQ(collection->size(), originalSize);
}

// Test to verify the std::out_of_range exception is thrown when calling at() with an index out of bounds
TEST_F(CollectionTest, AtThrowsOutOfRangeForInvalidIndex)
{
    // Confirm that the collection has no valid indexes.
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Verify that accessing index 0 throws the expected exception.
    EXPECT_THROW(static_cast<void>(collection->at(0)), std::out_of_range);
}

// Positive test: Verify that swapping exchanges the contents of two collections.
TEST_F(CollectionTest, SwapExchangesCollectionContents)
{
    // Give the collection two known values.
    collection->push_back(10);
    collection->push_back(20);

    // Create a second collection with different values.
    std::vector<int> secondCollection{ 30, 40, 50 };

    ASSERT_EQ(collection->size(), 2);
    ASSERT_EQ(secondCollection.size(), 3);

    // Exchange the contents of the two collections.
    collection->swap(secondCollection);

    // Verify that the fixture collection received the second collection's values.
    ASSERT_EQ(collection->size(), 3);
    EXPECT_EQ(collection->at(0), 30);
    EXPECT_EQ(collection->at(1), 40);
    EXPECT_EQ(collection->at(2), 50);

    // Verify that the second collection received the original values.
    ASSERT_EQ(secondCollection.size(), 2);
    EXPECT_EQ(secondCollection.at(0), 10);
    EXPECT_EQ(secondCollection.at(1), 20);
}

// Negative test: Verify that an element cannot be accessed after clearing.
TEST_F(CollectionTest, AccessAfterClearThrowsOutOfRange)
{
    // Create a collection.
    add_entries(5);
    ASSERT_EQ(collection->size(), 5);
    ASSERT_FALSE(collection->empty());

    // Remove every element.
    collection->clear();
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Verify that try to access a removed element throws the expected exception.
    EXPECT_THROW(
        static_cast<void>(collection->at(0)),
        std::out_of_range
    );
}