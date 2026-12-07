#include "Header.h"
#include <stdexcept>

Person Person::operator+( const Person& other ) const {
	return Person( _name + "+" + other._name );
}

std::shared_ptr<Person> Person::operator+( std::shared_ptr<Person> other ) const {
	if ( !other ) {
		throw std::invalid_argument( "other must not be null" );
	}
	return std::make_shared<Person>( this->GetName() + "+" + other->GetName() );
}

Person& Person::operator+=( const Person& other ) {
	
	this->SetName( this->GetName() + "+" + other.GetName() );
	return *this;
}

// prefix
Person& Person::operator++() {
	this->SetName( this->GetName() + "+" + this->GetName() );
	return *this;
}

// postfix
// the postfix version takes a dummy int
Person Person::operator++(int) {
	auto tmp = *this;
	operator++();
	return tmp;
}

// prefix
Person& Person::operator--() {
	this->SetName( this->GetName().substr(0, this->GetName().size() - 1) );
	return *this;
}

// postfix
// the postfix version takes a dummy int
Person Person::operator--(int) {
	auto tmp = *this;
	operator--();
	return tmp;
}

Person Person::operator-( const Person& other ) const {
	return Person( _name + "-" + other._name );
}

Person& Person::operator-=( const Person& other ) {
	this->SetName( this->GetName() + "-" + other.GetName() );
	return *this;
}
