#pragma once

#include <memory>
#include <string>
#include <utility>

class Person {
public:
    explicit Person( std::string name ) : _name( std::move( name ) ) {
    }
    void SetName( std::string name ) {
        _name = std::move( name );
    }
    std::string GetName() const {
        return _name;
    }

    Person operator+( const Person& other ) const;
    // Demonstrates returning a dynamically allocated result with shared ownership.
    // Throws std::invalid_argument if other is null.
    std::shared_ptr<Person> operator+( std::shared_ptr<Person> other ) const;

    Person operator-( const Person& other ) const;

    Person& operator+=( const Person& other );

    Person& operator-=( const Person& other );

    // prefix
    Person& operator++();

    // postfix
    // the postfix version takes a dummy int
    Person operator++(int);

    // Removes one byte, not a Unicode character. Intended for ASCII names;
    // removing a byte from UTF-8 text may leave an invalid UTF-8 sequence.
    // An empty name remains empty.
    // prefix
    Person& operator--();
    
    // postfix: has the same byte-oriented behavior as prefix decrement
    // the postfix version takes a dummy int
    Person operator--(int);

private:
    std::string _name;

};
