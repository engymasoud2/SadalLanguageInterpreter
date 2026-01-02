
#include <iostream>
#include <string>
#include <queue>
#include <map>
#include <iomanip>
#include <stdexcept>
#include <cmath>
#include <sstream>
#include "val.h"
using namespace std;

// numeric overloaded add this to op
Value Value::operator+(const Value& op) const{
    if (this->IsInt() && op.IsInt()){
        return Value(this->GetInt() + op.GetInt());
    }
    else if(this->IsReal() && op.IsInt()){
        return Value(this->GetReal() + op.GetInt());
    }
    else if(this->IsInt() && op.IsReal()){
        return Value(this->GetInt() + op.GetReal());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() + op.GetReal());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for plus operator");

    }
}
// numeric overloaded subtract op from this
Value Value::operator-(const Value& op) const{
    if (this->IsInt() && op.IsInt()){
        return Value(this->GetInt() - op.GetInt());
    }
    else if(this->IsReal() && op.IsInt()){
        return Value(this->GetReal() - op.GetInt());
    }
    else if(this->IsInt() && op.IsReal()){
        return Value(this->GetInt() - op.GetReal());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() - op.GetReal());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for minus operator");
    }
}
// numeric overloaded multiply this by op
Value Value::operator*(const Value& op) const{
    if (this->IsInt() && op.IsInt()){
        return Value(this->GetInt() * op.GetInt());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() * op.GetReal());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for times operator");

    }
}

// numeric overloaded divide this by oper
Value Value::operator/(const Value& op) const{
    if(op.IsReal() && op.GetReal() == 0.0 ){
        return Value();
    }
    if (this->IsInt() && op.IsInt()){
        return Value(this->GetInt() / op.GetInt());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() / op.GetReal());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for divide operator");
    }
}

//numeric MOD: overloaded Remainder this by op
Value Value::operator%(const Value & op) const{
    if (this->IsInt() && op.IsInt()){
        return Value(this->GetInt() % op.GetInt());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for modulus operator");
    }
}
     
//(Relational = (Equal): overloaded equality operator of this with op
Value Value::operator==(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() == op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() == op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() == op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() == op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() == op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//Relational /= (Not equal): overloaded inequality operator of this with op
Value Value::operator!=(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() != op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() != op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() != op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() != op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() != op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//overloaded greater than operator of this with op
Value Value::operator>(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() > op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() > op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() > op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() > op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() > op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//overloaded less than operator of this with op
Value Value::operator<(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() < op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() < op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() < op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() < op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() < op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//Relational <= (less than or equal): overloaded less than or equal operator of this with op
Value Value::operator<=(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() <= op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() <= op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() <= op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() <= op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() <= op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//Relational >= (Greater than or equal): overloaded Greater than or equal operator of this with op
Value Value::operator>=(const Value& op) const{
    if (this->IsString() && op.IsString()){
        return Value(this->GetString() >= op.GetString());
    }
    else if(this->IsReal() && op.IsReal()){
        return Value(this->GetReal() >= op.GetReal());
    }
    else if(this->IsInt() && op.IsInt()){
        return Value(this->GetInt() >= op.GetInt());
    }
    else if(this->IsChar() && op.IsChar()){
        return Value(this->GetChar() >= op.GetChar());
    }
    else if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() >= op.GetBool());
    }
    else{
        return Value();
        //throw runtime_error("RUNTIME ERROR: Invalid types for == operator");
    }
}

//Logical and: overloaded logical Anding operator of this with op
Value Value::operator&&(const Value& op) const{
    if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() && op.GetBool());
    }
    else{
        return Value();
    }
}

//Logical or: overloaded logical Oring operator of this with op
Value Value::operator||(const Value& op) const{
    if(this->IsBool() && op.IsBool()){
        return Value(this->GetBool() || op.GetBool());
    }
    else{
        return Value();
    }
}

//Logical not: overloaded logical Complement operator of this object
Value Value::operator!(void) const{
    if (this->IsBool()){
        return Value(!(this->GetBool()));
    }else{
        return Value();
    }
}

//Concatenation &: Concatenate this with op
Value Value::Concat(const Value & op) const{
    if (this->IsString() && op.IsString()) {
        return Value(this->GetString() + op.GetString());
    }
    else if (this->IsChar() && op.IsString()) {
        return Value(string(1, this->GetChar()) + op.GetString());
    }
    else if (this->IsString() && op.IsChar()) {
        return Value(this->GetString() + op.GetChar());
    }
   
    else if (this->IsChar() && op.IsChar()) {
        return Value(string(1, this->GetChar()) + string(1, op.GetChar()));
    }
    else {
        return Value();
    }
}

//Exponentiation **: raise this to the power of op
Value Value::Exp(const Value & op) const{
    if(this->IsReal() && op.IsReal()){
        return Value(pow(this->GetReal(), op.GetReal()));
    }else{
        return Value();
    }
}

