#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <exception>
#include <string>

class TravelException : public std::exception {
protected:
    std::string message;
public:
    explicit TravelException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class FileLoadException : public TravelException {
public:
    explicit FileLoadException(const std::string& filename) 
        : TravelException("Failed to load file: " + filename) {}
};

class CityNotFoundException : public TravelException {
public:
    explicit CityNotFoundException(const std::string& city) 
        : TravelException("City not found: " + city) {}
};

class NoPathFoundException : public TravelException {
public:
    explicit NoPathFoundException(const std::string& src, const std::string& dest) 
        : TravelException("No path exists between " + src + " and " + dest) {}
};

#endif
