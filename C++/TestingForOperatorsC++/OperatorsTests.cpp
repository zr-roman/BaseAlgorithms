#include "OperatorsC++/Header.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>

TEST(PersonOperators, AdditionReturnsNewPersonWithoutChangingOperands) {
    const Person left("Ivanov");
    const Person right("Petrov");

    const Person result = left + right;

    EXPECT_EQ(result.GetName(), "Ivanov+Petrov");
    EXPECT_EQ(left.GetName(), "Ivanov");
    EXPECT_EQ(right.GetName(), "Petrov");
}

TEST(PersonOperators, AdditionWithSharedPointerReturnsNewPerson) {
    const Person left("Ivanov");
    auto right = std::make_shared<Person>("Petrov");

    auto result = left + right;

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->GetName(), "Ivanov+Petrov");
    EXPECT_EQ(left.GetName(), "Ivanov");
    EXPECT_EQ(right->GetName(), "Petrov");
}

TEST(PersonOperators, AdditionWithNullSharedPointerThrows) {
    const Person left("Ivanov");
    std::shared_ptr<Person> right;

    EXPECT_THROW(left + right, std::invalid_argument);
    EXPECT_EQ(left.GetName(), "Ivanov");
}

TEST(PersonOperators, SubtractionReturnsNewPersonWithoutChangingOperands) {
    const Person left("Ivanov");
    const Person right("Petrov");

    const Person result = left - right;

    EXPECT_EQ(result.GetName(), "Ivanov-Petrov");
    EXPECT_EQ(left.GetName(), "Ivanov");
    EXPECT_EQ(right.GetName(), "Petrov");
}

TEST(PersonOperators, CompoundAssignmentsChangeAndReturnLeftOperand) {
    Person left("Ivanov");
    Person right("Petrov");

    EXPECT_EQ(&(left += right), &left);
    EXPECT_EQ(left.GetName(), "Ivanov+Petrov");
    EXPECT_EQ(&(left -= right), &left);
    EXPECT_EQ(left.GetName(), "Ivanov+Petrov-Petrov");
    EXPECT_EQ(right.GetName(), "Petrov");
}

TEST(PersonOperators, PrefixIncrementAndDecrementReturnChangedObject) {
    Person person("Anna");

    EXPECT_EQ(&(++person), &person);
    EXPECT_EQ(person.GetName(), "Anna+Anna");
    EXPECT_EQ(&(--person), &person);
    EXPECT_EQ(person.GetName(), "Anna+Ann");
}

TEST(PersonOperators, PostfixIncrementAndDecrementReturnPreviousValue) {
    Person person("Anna");

    Person beforeIncrement = person++;
    EXPECT_EQ(beforeIncrement.GetName(), "Anna");
    EXPECT_EQ(person.GetName(), "Anna+Anna");
    Person beforeDecrement = person--;
    EXPECT_EQ(beforeDecrement.GetName(), "Anna+Anna");
    EXPECT_EQ(person.GetName(), "Anna+Ann");
}

TEST(PersonOperators, DecrementEmptyNameKeepsItEmpty) {
    Person person("");
    --person;
    EXPECT_TRUE(person.GetName().empty());
}
